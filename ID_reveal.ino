#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN     48
#define NUM_LEDS    1
Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

const int MODEL_NUMBER = 545;  // 0545 -> 545
BLEScan* pBLEScan;
bool deviceFound = false;

class AdvertisedDeviceCallbacks: public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice advertisedDevice) {
    Serial.println("--- Nové BLE zařízení ---");
    Serial.printf("Jméno: %s\n", advertisedDevice.getName().c_str());
    Serial.printf("Adresa: %s\n", advertisedDevice.getAddress().toString().c_str());
    Serial.printf("RSSI: %d dBm\n", advertisedDevice.getRSSI());
    
    // Manufacturer Data - vrací String, konvertuj na hex
    if (advertisedDevice.haveManufacturerData()) {
      String manDataStr = advertisedDevice.getManufacturerData();
      Serial.print("Manufacturer Data (hex): ");
      
      // Konvertuj String na hex výpis
      for (int i = 0; i < manDataStr.length(); i++) {
        Serial.printf("%02X ", (uint8_t)manDataStr.charAt(i));
      }
      Serial.println();
      
      // Hledej model 0545 (0x0545 little endian: 45 05)
      if (manDataStr.length() >= 4) {
        uint8_t byte2 = (uint8_t)manDataStr.charAt(2);
        uint8_t byte3 = (uint8_t)manDataStr.charAt(3);
        uint16_t model = (byte3 << 8) | byte2;
        if (model == MODEL_NUMBER) {
          Serial.println("*** NAJDEНО! Toto je váš Love Spouse vibrátor (model 0545) ***");
          deviceFound = true;
          
          // Zobraz Service UUID (první)
          if (advertisedDevice.haveServiceUUID()) {
            BLEUUID servUUID = advertisedDevice.getServiceUUID();
            Serial.printf("Service UUID: %s\n", servUUID.toString().c_str());
          }
          // Červená LED = nalezeno
          strip.setPixelColor(0, strip.Color(255, 0, 0));
          strip.show();
        }
      }
    }
    
    // Service UUID - jen jeden pomocí getServiceUUID()
    if (advertisedDevice.haveServiceUUID()) {
      BLEUUID servUUID = advertisedDevice.getServiceUUID();
      Serial.printf("Service UUID: %s\n", servUUID.toString().c_str());
    }
    
    Serial.println("------------------------");
  }
};

void setup() {
  Serial.begin(115200);
  Serial.println("Love Spouse BLE Scanner v2 - opraveno pro ESP32 Arduino");
  Serial.println("Spusťte vibrátor + Love Spouse app (model 0545)");
  
  strip.begin();
  strip.show();
  strip.setBrightness(50);
  
  // Modrá LED = scanning
  strip.setPixelColor(0, strip.Color(0, 0, 255));
  strip.show();
  
  BLEDevice::init("");
  pBLEScan = BLEDevice::getScan();
  pBLEScan->setAdvertisedDeviceCallbacks(new AdvertisedDeviceCallbacks());
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99);
  pBLEScan->start(0, false);  // Nekonečný scan
}

void loop() {
  if (deviceFound) {
    // Zelená blikání
    strip.setPixelColor(0, strip.Color(0, 255, 0));
    strip.show();
    delay(500);
    strip.setPixelColor(0, strip.Color(0, 0, 0));
    strip.show();
    delay(500);
  } else {
    // Bílá blikání
    strip.setPixelColor(0, strip.Color(255, 255, 255));
    strip.show();
    delay(100);
    strip.setPixelColor(0, strip.Color(0, 0, 0));
    strip.show();
    delay(100);
  }
  delay(10);
}
