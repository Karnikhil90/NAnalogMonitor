#include "NAnalogMonitor.h"

// Constructor
NAnalogMonitor::NAnalogMonitor(int p, float r1, float vref, int stable, int tol)
  : pin(p), R1(r1), Vref(vref), stableCount(stable), tolerance(tol),
    stableReads(0), adcValue(0), voltage(0), R2(0)
{
}

// Read ADC with median + average filter
int NAnalogMonitor::readStableADC() {
  const int samples = 15;
  int buf[samples];

  for (int i = 0; i < samples; i++) {
    buf[i] = analogRead(pin);
    delayMicroseconds(400);
  }

  // Sort
  for (int i = 0; i < samples - 1; i++)
    for (int j = i + 1; j < samples; j++)
      if (buf[j] < buf[i]) {
        int t = buf[i]; buf[i] = buf[j]; buf[j] = t;
      }

  long sum = 0;
  for (int i = 5; i < 10; i++) sum += buf[i];
  return sum / 5;
}

// Main read function: updates ADC, voltage, R2
void NAnalogMonitor::read() {
  adcValue = readStableADC();
  voltage = (adcValue / 1023.0) * Vref;
  if (voltage >= Vref - 0.01) {
    R2 = 0;
  } else {
    R2 = (voltage * R1) / (Vref - voltage);
  }
}

// Getters
int NAnalogMonitor::getADC() { return adcValue; }
float NAnalogMonitor::getVoltage() { return voltage; }
float NAnalogMonitor::getOhm() { return R2; }
