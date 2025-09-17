#include <Arduino.h>
#include <ESP32Servo.h>
#include <NimBLEDevice.h>

#include "esp_timer.h"

#include "bledefs.h"
#include "macros.h"
#include "main.h"
#include "pindefs.h"

// Servos
Servo servo1; // MG90
Servo servo2; // MG90
Servo servo3; // MG995
Servo servo4; // MG995

// Bluetooth
NimBLEServer *pServer;
NimBLEService *pService;
NimBLECharacteristic *pCharacteristic;
NimBLEAdvertising *pAdvertising;

void setup() {
  // -- Serial Communication --
  Serial.begin(921600);
  Serial.println(); // Move to new line
  serialLog("Serial Communication Started");


  // -- Setup Bluetooth --
  // Initialize
  NimBLEDevice::init(BLE_DEVICE_NAME);

  // Create Server, Service and Characteristic
  pServer = NimBLEDevice::createServer();
  pService = pServer->createService(BLE_SERVICE_UUID);
  pCharacteristic = pService->createCharacteristic(BLE_CHARACTERISTIC_UUID);

  // Initialize Characteristic
  pCharacteristic->setValue("BLE Characteristic Value");

  // Start Service
  pService->start();
  serialLog("BLE Service Started");

  // Start Advertising
  pAdvertising = NimBLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(BLE_SERVICE_UUID);
  pAdvertising->setName(BLE_ADVERTISING_NAME);
  pAdvertising->start();
  serialLog("BLE Advertising Started");


  // -- Setup Servos --
  // Allocate Timers (1 per 4 servos)
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  // Set Servo Periods
  servo1.setPeriodHertz(50);
  servo2.setPeriodHertz(50);
  servo3.setPeriodHertz(50);
  servo4.setPeriodHertz(50);

  // Attach Servos
  servo1.attach(SERVO_1_PIN, SERVO_MG90_MIN, SERVO_MG90_MAX);
  servo2.attach(SERVO_2_PIN, SERVO_MG90_MIN, SERVO_MG90_MAX);
  servo3.attach(SERVO_3_PIN, SERVO_MG995_MIN, SERVO_MG995_MAX);
  servo4.attach(SERVO_4_PIN, SERVO_MG995_MIN, SERVO_MG995_MAX);
  serialLog("Servos Attached");

  // Reset Servos To Default Positions
  zeroServos();
  serialLog("Servo Positions Reset");


  // -- Setup Complete --
  serialLog("Setup complete");
}

void loop() {
  waveServo(servo1, 10, 50);
  waveServo(servo2, 10, 50);
  waveServo(servo3, 10, 50);
  waveServo(servo4, 10, 50);

  if (Serial.available()) {
    int c = Serial.read();
    if (c == 'z') {
      zeroServos();
    }
  }
}

void serialLog(const char *message) {
  Serial.printf(
    "%010lld :: %s\n",
    esp_timer_get_time(),
    message
  );
}

void zeroServos() {
  delay(100);
  servo1.writeMicroseconds(SERVO_MG90_MIN);
  delay(100);
  servo2.writeMicroseconds(SERVO_MG90_MIN);
  delay(100);
  servo3.writeMicroseconds(SERVO_MG995_MIN);
  delay(100);
  servo4.writeMicroseconds(SERVO_MG995_MIN);
  delay(100);
}

void waveServo(Servo servo, int degIncrement, uint32_t msDelay) {
  for (int i = 0; i <= 180; i += degIncrement) {
    servo.write(i);
    delay(msDelay);
  }
  for (int i = 180; i >= 0; i -= degIncrement) {
    servo.write(i);
    delay(msDelay);
  }
}

// #include <NimBLEDevice.h>

// // UUIDs (can be randomly generated online)
// #define SERVICE_UUID           "12345678-1234-1234-1234-1234567890ab"
// #define CHARACTERISTIC_UUID    "abcd1234-5678-90ab-cdef-1234567890ab"

// NimBLECharacteristic* pCharacteristic;

// // Callback class to handle client writes
// class MyCallbacks : public NimBLECharacteristicCallbacks {
//     void onWrite(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfoujf) override {
//         std::string value = pCharacteristic->getValue();

//         if (value.length() > 0) {
//             Serial.print("📩 Received message from client: ");
//             Serial.println(value.c_str());

//             // Example: respond based on message
//             if (value == "LED_ON") {
//                 Serial.println("Turning LED ON!");
//                 pCharacteristic->setValue("LED is ON");
//             }
//             else if (value == "LED_OFF") {
//                 Serial.println("Turning LED OFF!");
//                 pCharacteristic->setValue("LED is OFF");
//             }
//             else {
//                 Serial.println("Unknown command, echoing back...");
//                 pCharacteristic->setValue(("Echo: " + value).c_str());
//             }
//         }
//     }
// };

// void setup() {
//     Serial.begin(921600);

//     // 1. Initialize BLE
//     NimBLEDevice::init("ESP32-BLE-Server");

//     // 2. Create a BLE server
//     NimBLEServer* pServer = NimBLEDevice::createServer();

//     // 3. Create a service
//     NimBLEService* pService = pServer->createService(SERVICE_UUID);

//     // 4. Create a characteristic (read & write)
//     pCharacteristic = pService->createCharacteristic(
//         CHARACTERISTIC_UUID,
//         NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::WRITE
//     );

//     // 5. Attach callbacks for write events
//     pCharacteristic->setCallbacks(new MyCallbacks());

//     // 6. Set initial value
//     pCharacteristic->setValue("Send 'LED_ON' or 'LED_OFF'");

//     // 7. Start the service
//     pService->start();

//     // 8. Start advertising
//     NimBLEAdvertising* pAdvertising = NimBLEDevice::getAdvertising();
//     pAdvertising->addServiceUUID(SERVICE_UUID);
//     pAdvertising->setName("TESTING ESP32");
//     pAdvertising->start();

//     Serial.println("✅ BLE server started! Waiting for client messages...");
// }

// void loop() {
//     // Nothing here — everything is handled by callbacks
// }
