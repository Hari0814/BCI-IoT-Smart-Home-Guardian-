#include <Arduino.h>
#include <arduinoFFT.h>  //  Use ArduinoFFT instead of CMSIS-DSP

#define SAMPLE_RATE 512.0f
#define FFT_SIZE 256
#define BAUD_RATE 115200
#define INPUT_PIN 4
#define RELAY_PIN 5
#define LED_PIN 2          //  Optional LED for visualization
#define BETA_THRESHOLD 2.0 //  Adjust this as needed (based on your signal)
#define EPS 1e-6
#define SMOOTHING_FACTOR 0.3

// EEG frequency bands (Hz)
#define DELTA_LOW 0.5
#define DELTA_HIGH 4.0
#define THETA_LOW 4.0
#define THETA_HIGH 8.0
#define ALPHA_LOW 8.0
#define ALPHA_HIGH 13.0
#define BETA_LOW 13.0
#define BETA_HIGH 30.0
#define GAMMA_LOW 30.0
#define GAMMA_HIGH 45.0

typedef struct {
  float delta, theta, alpha, beta, gamma, total;
} BandpowerResults;

typedef struct {
  float delta, theta, alpha, beta, gamma, total;
} SmoothedBandpower;

bool ledState = true; //  LED/Relay start ON
float inputBuffer[FFT_SIZE];
float vImag[FFT_SIZE];
float powerSpectrum[FFT_SIZE / 2];

ArduinoFFT<float> FFT(inputBuffer, vImag, FFT_SIZE, SAMPLE_RATE);
SmoothedBandpower smoothedPowers;

float Notch(float input) {
  float output = input;
  static float z1 = 0, z2 = 0;
  float x = output - (-1.56858163f * z1) - (0.96424138f * z2);
  output = 0.96508099f * x + (-1.56202714f * z1) + (0.96508099f * z2);
  z2 = z1;
  z1 = x;

  static float z3 = 0, z4 = 0;
  float x2 = output - (-1.61100358f * z3) - (0.96592171f * z4);
  output = 1.0f * x2 + (-1.61854514f * z3) + (1.0f * z4);
  z4 = z3;
  z3 = x2;
  return output;
}

float EEGFilter(float input) {
  float output = input;
  static float z1 = 0, z2 = 0;
  float x = output - -1.22465158f * z1 - 0.45044543f * z2;
  output = 0.05644846f * x + 0.11289692f * z1 + 0.05644846f * z2;
  z2 = z1;
  z1 = x;
  return output;
}

void smoothBandpower(BandpowerResults *raw, SmoothedBandpower *smoothed) {
  smoothed->delta = SMOOTHING_FACTOR * raw->delta + (1 - SMOOTHING_FACTOR) * smoothed->delta;
  smoothed->theta = SMOOTHING_FACTOR * raw->theta + (1 - SMOOTHING_FACTOR) * smoothed->theta;
  smoothed->alpha = SMOOTHING_FACTOR * raw->alpha + (1 - SMOOTHING_FACTOR) * smoothed->alpha;
  smoothed->beta  = SMOOTHING_FACTOR * raw->beta  + (1 - SMOOTHING_FACTOR) * smoothed->beta;
  smoothed->gamma = SMOOTHING_FACTOR * raw->gamma + (1 - SMOOTHING_FACTOR) * smoothed->gamma;
  smoothed->total = SMOOTHING_FACTOR * raw->total + (1 - SMOOTHING_FACTOR) * smoothed->total;
}

BandpowerResults calculateBandpower(float *powerSpectrum, float binResolution, uint16_t halfSize) {
  BandpowerResults results = {0};
  for (uint16_t i = 1; i < halfSize; i++) {
    float freq = i * binResolution;
    float power = powerSpectrum[i];
    results.total += power;

    if (freq >= DELTA_LOW && freq < DELTA_HIGH) results.delta += power;
    else if (freq >= THETA_LOW && freq < THETA_HIGH) results.theta += power;
    else if (freq >= ALPHA_LOW && freq < ALPHA_HIGH) results.alpha += power;
    else if (freq >= BETA_LOW && freq < BETA_HIGH) results.beta += power;
    else if (freq >= GAMMA_LOW && freq < GAMMA_HIGH) results.gamma += power;
  }
  return results;
}

void processFFT() {
  FFT.windowing(FFT_WIN_TYP_HAMMING, FFT_FORWARD);
  FFT.compute(FFT_FORWARD);
  FFT.complexToMagnitude();

  uint16_t halfSize = FFT_SIZE / 2;
  for (uint16_t i = 0; i < halfSize; i++) powerSpectrum[i] = inputBuffer[i];

  float binResolution = SAMPLE_RATE / FFT_SIZE;
  BandpowerResults rawBandpower = calculateBandpower(powerSpectrum, binResolution, halfSize);
  smoothBandpower(&rawBandpower, &smoothedPowers);

  bool betaAbove = ((smoothedPowers.beta / (smoothedPowers.total + EPS)) * 100) > BETA_THRESHOLD;

  // Stability logic: requires continuous signal for 3 sec
  static unsigned long lastChangeTime = 0;
  const unsigned long HOLD_TIME = 3000; // 3 seconds stable condition

  if (betaAbove && ledState) {
    if (millis() - lastChangeTime >= HOLD_TIME) {
      ledState = false;
      digitalWrite(RELAY_PIN, LOW);
      digitalWrite(LED_PIN, LOW);
      Serial.println(" Beta high for 3s → LED OFF / Relay OFF");
      lastChangeTime = millis();
    }
  } 
  else if (!betaAbove && !ledState) {
    if (millis() - lastChangeTime >= HOLD_TIME) {
      ledState = true;
      digitalWrite(RELAY_PIN, HIGH);
      digitalWrite(LED_PIN, HIGH);
      Serial.println(" Beta low for 3s → LED ON / Relay ON");
      lastChangeTime = millis();
    }
  } 
  else {
    lastChangeTime = millis();
  }

  Serial.print((smoothedPowers.delta / (smoothedPowers.total + EPS)) * 100); Serial.print(',');
  Serial.print((smoothedPowers.theta / (smoothedPowers.total + EPS)) * 100); Serial.print(',');
  Serial.print((smoothedPowers.alpha / (smoothedPowers.total + EPS)) * 100); Serial.print(',');
  Serial.print((smoothedPowers.beta / (smoothedPowers.total + EPS)) * 100); Serial.print(',');
  Serial.print((smoothedPowers.gamma / (smoothedPowers.total + EPS)) * 100); Serial.println();
}

void setup() {
  Serial.begin(BAUD_RATE);
  Serial.println("ESP32-C6 BioAmp EXG Relay Toggle System");
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  ledState = true;
  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(LED_PIN, HIGH);
}

void loop() {
  static unsigned long lastMicros = 0;
  unsigned long currentMicros = micros();
  unsigned long interval = currentMicros - lastMicros;
  lastMicros = currentMicros;

  static long timer = 0;
  timer -= interval;
  if (timer < 0) {
    timer += 1000000 / SAMPLE_RATE;

    int rawSample = analogRead(INPUT_PIN);
    float filteredSample = EEGFilter(Notch(rawSample));

    static uint16_t sampleIndex = 0;
    if (sampleIndex < FFT_SIZE) {
      inputBuffer[sampleIndex] = filteredSample;
      vImag[sampleIndex++] = 0;
    }

    if (sampleIndex >= FFT_SIZE) {
      processFFT();
      sampleIndex = 0;
    }
  }
}