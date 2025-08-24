#include <ArduinoBLE.h>

// BLE Service and Characteristic
BLEService pwmService("19b10000-e8f2-537e-4f6c-d104768a1214");
BLEByteCharacteristic pwmCharacteristic("19b10001-e8f2-537e-4f6c-d104768a1214", BLERead | BLEWrite);

// PWM pins: 0,1,2,3,4,5,6,7,8,9,10,11
const int pwmPins[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
const int numPins = 12;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Starting PWM Controller...");

  // Initialize BLE
  Serial.println("Initializing BLE...");
  if (!BLE.begin()) {
    Serial.println("BLE init failed!");
    while (1);
  }
  Serial.println("BLE initialized successfully");

  // Setup BLE
  Serial.println("Setting up BLE service...");
  BLE.setLocalName("xiao-board");
  BLE.setAdvertisedService(pwmService);
  pwmService.addCharacteristic(pwmCharacteristic);
  BLE.addService(pwmService);
  pwmCharacteristic.writeValue(0);
  BLE.advertise();

  Serial.println("PWM Controller Ready");
  Serial.println("Waiting for BLE connection...");
}

void loop() {
  BLEDevice central = BLE.central();
  
  if (central) {
    Serial.print("Connected to: ");
    Serial.println(central.address());

    while (central.connected()) {
      if (pwmCharacteristic.written()) {
        byte value = pwmCharacteristic.value();
        int pinIndex = (value >> 4) & 0x0F;
        int pwmLevel = value & 0x0F;
        int pwmValue = pwmLevel * 17;
        
        Serial.print("Pin ");
        Serial.print(pwmPins[pinIndex]);
        Serial.print(" = ");
        Serial.println(pwmValue);
        
        if (pinIndex < numPins) {
          analogWrite(pwmPins[pinIndex], pwmValue);
        }
      }
    }

    Serial.println("Disconnected");
  }
}
