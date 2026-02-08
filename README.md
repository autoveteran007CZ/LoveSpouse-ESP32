# LoveSpouse-ESP32
Love Spouse controller with ESP32

Do not use Android because "advertising" messages what are used is limited on Android. At ESP32 you have time resolution between 20..30ms.But due packet loss use at least 2 or 3 packets (60ms).

Use EXACT this versions of lib and board

NimBLE-Arduino v1.4.2

esp32 core v2.0.17

If it does not work with your device look what code sent from Love Spouse App.

Devel was problematic because mix of libs and their versions. Use exact mentioned version for transmitter. 

Probably detector and simulated device have latest libs but they are unstable.

Made with help from AI, now basic functions, need serial monitor connected.
