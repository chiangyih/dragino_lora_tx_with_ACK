#include <Arduino.h>
#include <SPI.h>
#include <LoRa.h>

void setup() {
  Serial.begin(9600);
  while (!Serial);

  // Dragino LoRa Shield v1.4 腳位設定
  LoRa.setPins(10, 9, 2); 

  if (!LoRa.begin(915E6)) {
    Serial.println("LoRa Master 啟動失敗");
    while (1);
  }
  
  LoRa.setSyncWord(0x12);
  Serial.println("--- LoRa Master 測試模式啟動 ---");
}

void loop() {
  // 1. 發送請求 (Ping)
  Serial.print(">>> 發送請求: Ping...");
  LoRa.beginPacket();
  LoRa.print("PING_REQ_01");
  LoRa.endPacket();

  // 2. 進入接收模式等待 ACK
  unsigned long startWait = millis();
  bool received = false;

  while (millis() - startWait < 2000) { // 等待 2 秒
    int packetSize = LoRa.parsePacket();
    if (packetSize) {
      String response = "";
      while (LoRa.available()) {
        response += (char)LoRa.read();
      }

      if (response == "Got_ACK_RES_01_OK!") {
        Serial.print(" [成功] 收到回應！");
        Serial.print(" | RSSI: ");
        Serial.println(LoRa.packetRssi());
        received = true;
        break;
      }
    }
  }

  if (!received) {
    Serial.println(" [失敗] 回應超時 (Timeout)");
  }

  // 隨機延遲 3~5 秒進行下一次測試
  delay(3000 + random(0, 2000));
}