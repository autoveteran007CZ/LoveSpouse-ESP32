#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN     48
#define NUM_LEDS    1
Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

BLEScan* pBLEScan;
int lastIntensity = 0;

class MyAdvertisedDeviceCallbacks: public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice advertisedDevice) {
    // PŘESNĚ jako v logu: service AE8F
    if (advertisedDevice.haveServiceUUID() && 
        advertisedDevice.getServiceUUID().equals(BLEUUID("0000ae8f-0000-1000-8000-00805f9b34fb"))) {
      
      if (advertisedDevice.haveManufacturerData()) {
        // std::string -> Arduino String
        std::string manDataStd = advertisedDevice.getManufacturerData();
        String manData = String(manDataStd.c_str(), manDataStd.length());
        
        Serial.printf("Zachyceno len=%d: ", manData.length());
        // OPRAVA min(): int(manData.length())
        int len = min(13, (int)manData.length());
        for (int i = 0; i < len; i++) {
          Serial.printf("%02X ", (uint8_t)manData.charAt(i));
        }
        Serial.println();
        
        if (manData.length() >= 13) {
          uint8_t bytes[13];
          for (int i = 0; i < 13; i++) {
            bytes[i] = (uint8_t)manData.charAt(i);
          }
          
          // PŘESNÁ HLAVIČKA Z VÁŠEHO LOGU
          if (bytes[0] == 0xFF && bytes[1] == 0x00 && bytes[2] == 0x6D && 
              bytes[3] == 0xB6 && bytes[4] == 0x43 && bytes[5] == 0xCE && 
              bytes[6] == 0x97 && bytes[7] == 0xFE && bytes[8] == 0x42 && bytes[9] == 0x7C) {
            
            uint8_t byte11 = bytes[11];  // E4 nebo E5
            uint8_t byte12 = bytes[12];  // 9C nebo 15
            
            int intensity;
            if (byte11 == 0xE4 && byte12 == 0x9C) {
              intensity = 0;     // OFF: E4 9C 6C
            } else if (byte11 == 0xE5 && byte12 == 0x15) {
              intensity = 255;   // ON: E5 15 7D
            } else {
              intensity = map(byte12, 0x00, 0xFF, 0, 255);
            }
            
            if (abs(intensity - lastIntensity) > 10) {
              Serial.printf(">>> APP SLIDER: byte11=%02X byte12=%02X -> INTENZITA %d/255\n", 
                           byte11, byte12, intensity);
              
              // OVLÁDÁNÍ
              uint8_t r = map(intensity, 0, 255, 0, 255);
              strip.setPixelColor(0, strip.Color(r, 0, 0));
              strip.show();
              
              // MOTOR: #define MOTOR_PIN 2; analogWrite(MOTOR_PIN, intensity);
              
              lastIntensity = intensity;
            }
          }
        }
      }
    }
  }
};

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 CLIENT v8 - PŘESNĚ: FF 00 6D B6...E4 9C 6C / E5 15 7D");
  Serial.println("Love Spouse 0545 slider -> ESP32 LED");
  
  strip.begin();
  strip.show();
  strip.setBrightness(100);
  strip.setPixelColor(0, strip.Color(0, 0, 255));
  strip.show();
  
  BLEDevice::init("Scanner");
  pBLEScan = BLEDevice::getScan();
  pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
  pBLEScan->setActiveScan(true);
  pBLEScan->setInterval(50);
  pBLEScan->setWindow(49);
  pBLEScan->start(0);
}

void loop() {
  delay(10);
}
