#include <Arduino.h>
#include <SPI.h>
#include <LoRa.h>

void setup() {
  Serial.begin(9600);
  while (!Serial);

  LoRa.setPins(10, 9, 2); 

  if (!LoRa.begin(915E6)) {
    Serial.println("LoRa Slave 啟動失敗");
    while (1);
  }
  
  LoRa.setSyncWord(0x12);
  Serial.println("--- LoRa Slave 自動回覆模式已啟動 ---");
}

void loop() {
  // 持續監聽封包
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String incoming = "";
    while (LoRa.available()) {
      incoming += (char)LoRa.read();
    }

    Serial.print("收到訊號: " + incoming);
    Serial.print(" | RSSI: ");
    Serial.println(LoRa.packetRssi());

    // 如果內容是請求字串，則回覆
    if (incoming == "PING_REQ_01") {
      delay(100); // 稍微延遲 100ms 讓 Master 切換到接收模式
      
      Serial.println("<<< 正在傳回 ACK...");
      LoRa.beginPacket();
      LoRa.print("Got_ACK_RES_01_OK!");
      LoRa.endPacket();
    }
  }
}