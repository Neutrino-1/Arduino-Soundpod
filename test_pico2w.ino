/*
 * PICO-Soundpod Test Sketch
 * Tests basic functionality for Raspberry Pi Pico 2 W compatibility
 * 
 * This simple test verifies:
 * - GPIO pin definitions
 * - LittleFS storage functions  
 * - I2C display initialization
 * - Button input handling
 */

#include <Arduino.h>
#include <Wire.h>
#ifdef ARDUINO_RASPBERRY_PI_PICO_2_W
  #include <LittleFS.h>
#endif

// GPIO pin definitions for Raspberry Pi Pico 2 W
const uint8_t leftButtonPin = 15;      // GPIO15
const uint8_t selectionButtonPin = 14; // GPIO14  
const uint8_t rightButtonPin = 13;     // GPIO13

// Test storage functions
void writeTestSettings(uint8_t address, uint8_t value) {
#ifdef ARDUINO_RASPBERRY_PI_PICO_2_W
  if (!LittleFS.begin()) {
    Serial.println("LittleFS init failed!");
    return;
  }
  File file = LittleFS.open("/test.dat", "w");
  if (file) {
    file.seek(address);
    file.write(value);
    file.close();
    Serial.print("Wrote value "); Serial.print(value); 
    Serial.print(" to address "); Serial.println(address);
  }
#else
  Serial.println("Non-Pico 2W platform - test skipped");
#endif
}

uint8_t readTestSettings(uint8_t address) {
#ifdef ARDUINO_RASPBERRY_PI_PICO_2_W
  File file = LittleFS.open("/test.dat", "r");
  if (file) {
    file.seek(address);
    uint8_t value = file.read();
    file.close();
    Serial.print("Read value "); Serial.print(value); 
    Serial.print(" from address "); Serial.println(address);
    return value;
  }
#endif
  return 0;
}

void setup() {
  Serial.begin(9600);
  delay(2000);
  
  Serial.println("=== PICO-Soundpod Compatibility Test ===");
  
#ifdef ARDUINO_RASPBERRY_PI_PICO_2_W
  Serial.println("Platform: Raspberry Pi Pico 2 W detected");
#else
  Serial.println("Platform: Legacy Arduino board");
#endif

  // Test GPIO pins
  pinMode(leftButtonPin, INPUT_PULLUP);
  pinMode(selectionButtonPin, INPUT_PULLUP);  
  pinMode(rightButtonPin, INPUT_PULLUP);
  
  Serial.print("Button pins configured: ");
  Serial.print(leftButtonPin); Serial.print(", ");
  Serial.print(selectionButtonPin); Serial.print(", ");
  Serial.println(rightButtonPin);
  
  // Test I2C  
  Wire.begin();
  Serial.println("I2C initialized");
  
  // Test storage
  Serial.println("Testing storage functions...");
  writeTestSettings(0, 25);  // Test write
  uint8_t readValue = readTestSettings(0);  // Test read
  
  if (readValue == 25) {
    Serial.println("✓ Storage test PASSED");
  } else {
    Serial.println("✗ Storage test FAILED");
  }
  
  Serial.println("=== Test completed ===");
}

void loop() {
  // Test button inputs
  if (digitalRead(leftButtonPin) == LOW) {
    Serial.println("Left button pressed");
    delay(200);
  }
  if (digitalRead(selectionButtonPin) == LOW) {
    Serial.println("Selection button pressed");
    delay(200);
  }
  if (digitalRead(rightButtonPin) == LOW) {
    Serial.println("Right button pressed");
    delay(200);
  }
  
  delay(50);
}