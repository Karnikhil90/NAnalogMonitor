/*
  ---------------------------------------------------------------------------
  NAnalogMonitor - Button Detection Example
  ---------------------------------------------------------------------------
  This example demonstrates how to use the NAnalogMonitor library to read
  a voltage-divider-based multi-button input on a single analog pin (A0).

  Each button produces a unique ADC value based on its resistor network.
  The sketch maps these ADC ranges to button numbers, uses a simple
  stability counter for debouncing, and then prints detailed readings:
    • Button number
    • Raw ADC value
    • Calculated voltage
    • Calculated resistance (ohm)

  Hardware Connection:
  
      5V --- R1 ---+--- R2 (button-resistor ladder) --- GND
                   |
                   +---- A0 (to Arduino ADC pin)

  The point between R1 and the button ladder is measured by A0.
  Pressing different buttons changes the effective R2 → producing
  unique ADC values which this sketch detects.

  Author: Nikhil Karmakar
  Library: NAnalogMonitor
  Date: 28-11-2025
  ---------------------------------------------------------------------------
*/

#include <Arduino.h>
#include "NAnalogMonitor.h"

/*
Constructor: NAnalogMonitor(pin, R1, Vref, stableReads, tolerance)
Default values used here:
  A0       → ADC pin
  220.0Ω   → R1 (known resistor in divider)
  5.0V     → Vref (Arduino UNO operating voltage)
  5        → required stable readings
  5        → tolerance for ADC stability

  NOTE:

These defaults are correct for Arduino UNO (5V ADC).
On ESP32 or 3.3V boards, you must change Vref to 3.3
and choose a valid ADC pin (e.g., 32, 33, 34, 35, 36, 39).
Example ESP32 constructor:
  NAnalogMonitor monitor(34, 220.0, 3.3, 5, 5);

Create object on A0 (Arduino UNO default setup)

*/
NAnalogMonitor monitor(A0);

void setup() {
  Serial.begin(115200);
}


int mapButton(int adc) {
  if (adc >= 926 && adc <= 936) return 1;
  if (adc >= 974 && adc <= 984) return 2;
  if (adc >= 995 && adc <= 1002) return 3;
  if (adc >= 1005 && adc <= 1010) return 4;
  if (adc >= 1012 && adc <= 1016) return 5;
  if (adc >= 1017 && adc <= 1021) return 6;
  return 0;
}

void loop() {
  static int lastButton = 0;
  static int stableReads = 0;
  const int stableCount = 5; // number of stable reads to confirm button

  monitor.read();  // update values

  int button = mapButton(monitor.getADC());

  if (button == lastButton) {
    stableReads++;
  } else {
    stableReads = 0;
    lastButton = button;
  }

  if (stableReads >= stableCount && button != 0) {
    Serial.print("Button ");
    Serial.print(button);
    Serial.print(" pressed | ADC: ");
    Serial.print(monitor.getADC());
    Serial.print(" | V: ");
    Serial.print(monitor.getVoltage(), 3);
    Serial.print(" | R: ");
    Serial.println(monitor.getOhm(), 1);
    stableReads = 0; // reset
  }

  delay(10);  // ~10ms loop
}
