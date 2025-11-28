/*
  NAnalogMonitor.h
  ---------------------------------------------------------------------------
  Simple analog monitoring library for Arduino & ESP32 (with notes).

  This library provides:
    - Stable ADC reading with tolerance filtering
    - Voltage calculation using a reference voltage
    - Resistance (R2) calculation in a voltage-divider arrangement

  Example wiring (button ladder or resistor divider):

      5V --- R1 ---+--- R2 --- GND
                   |
                   A0 / ADCx

  ---------------------------------------------------------------------------

MIT License

Copyright (c) @2025 Nikhil Karmakar

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

  ---------------------------------------------------------------------------
*/

#ifndef NANALOGMONITOR_H
#define NANALOGMONITOR_H

#include <Arduino.h>

class NAnalogMonitor {
  private:
    int pin;          // ADC pin used for reading (A0 / ADCx)
    float R1;         // Known resistor value in divider (Ohms)
    float Vref;       // Reference voltage (5V on Arduino, 3.3V on ESP32)
    int stableCount;  // Number of matching consecutive reads required
    int tolerance;    // Allowed change between stable readings

    int stableReads;  // Internal counter of stability
    int adcValue;     // Last stable ADC value
    float voltage;    // Calculated voltage from ADC
    float R2;         // Calculated unknown resistor value

    // Internal function to ensure stable ADC readings
    int readStableADC();

  public:
      /*
      ---------------------------------------------------------------------------
          ESP32 USERS — IMPORTANT ADC NOTES
      ---------------------------------------------------------------------------
      • ESP32 ADC pins are ADC1_x and ADC2_x.
      • Recommended pins: ADC1 group → GPIO 32, 33, 34, 35, 36, 39
          (Most stable & do NOT conflict with WiFi)
      • Avoid ADC2 pins if using WiFi (they become unreliable).

      • ESP32 ADC is 12-bit (0–4095) by default.
        If needed, call:
            analogReadResolution(12);

      • ESP32 uses approx 3.3V as Vref, so for constructor use:
            NAnalogMonitor monitor(ADC_PIN, R1_value, 3.3);

      ---------------------------------------------------------------------------
      Constructor usage:
          NAnalogMonitor(int p, float r1 = 220.0, float vref = 5.0,
                          int stable = 5, int tol = 5);

      p       → ADC pin  
      r1      → known resistor R1 (in ohms)  
      vref    → reference voltage (5.0 for Arduino, 3.3 for ESP32)  
      stable  → number of stable ADC repeats required  
      tol     → tolerance difference allowed between stable reads  

      Example for ESP32:
          NAnalogMonitor monitor(34, 220.0, 3.3, 6, 4);

      */
    NAnalogMonitor(int p, float r1 = 220.0, float vref = 5.0, int stable = 5, int tol = 5);
    
    // Call once per loop to update ADC, voltage, and ohms
    void read(); 

    // Data access functions
    int getADC();        // Get stable ADC value
    float getVoltage();  // Get calculated voltage
    float getOhm();      // Get calculated R2 resistance
};

#endif
