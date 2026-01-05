# Dragino LoRa Tx with ACK 測試

本專案示範如何在 Arduino UNO 搭配 Dragino LoRa Shield v1.4 上，透過 LoRa 網路模擬點對點的發送請求並等待 ACK 確認。主機 (Master) 定期發送 `PING_REQ_01`，從機 (Slave) 監聽後回傳 `Got_ACK_RES_01_OK!`，以便觀察 RSSI 與通訊穩定性。

## 硬體組態與接線
1. Arduino UNO 主機開發板。
2. Dragino LoRa Shield v1.4，插在 UNO 上方，並使用 SPI 腳位進行通訊。
3. SPI 腳位對應：SCK (13)、MOSI (11)、MISO (12)、NSS (10)、RST (9)、DR0/DI0 (2) 等與 LoRa 庫的 `LoRa.setPins(10, 9, 2);` 保持一致。
4. 若使用兩塊板子測試，Master 與 Slave 各需一組完整硬體，並設定相同頻段 (915 MHz) 及 SyncWord (0x12)。
5. 確保電源穩定，Serial Monitor 為 9600 baud，開啟主機與從機的序列監控以觀察互動。

## 軟體流程說明
1. Master 每次迴圈首先以 `LoRa.print("PING_REQ_01")` 發出請求，結束後進入 2 秒的接收視窗監聽 ACK。
2. 若在等待期間收到 `Got_ACK_RES_01_OK!`，會印出成功訊息與當下 RSSI；若超過時限則顯示 Timeout。
3. 每次請求之間會 random 延遲 3~5 秒，避免連續發送造成頻道擁擠。
4. Slave 則於 `loop()` 中持續呼叫 `LoRa.parsePacket()`，若收到資料且內容為 `PING_REQ_01`，會延遲 100 ms 後以 `LoRa.print("Got_ACK_RES_01_OK!")` 回傳以模擬 ACK。
5. Slave 也會在序列監控上輸出收到訊號與 RSSI，方便同步對照 Master 的 log。

## PlatformIO 環境
1. 建構平台：Atmel AVR，板子選用 `uno`。
2. 相依函式庫：`sandeepmistry/LoRa@^0.8.0`。
3. 設定檔案位於 `platformio.ini`，可直接在 PlatformIO IDE 中開啟專案後選擇 build 與 upload 分別部署 Master 與 Slave。

## 建構與執行步驟
1. 以 PlatformIO 開啟專案或在命令列切換到專案目錄。
2. 使用 `pio run` 進行編譯；若要上傳，可改用 `pio run --target upload`。
3. 為了測試 ACK 回應，需在兩塊機板各開一組 serial monitor，讀取 `main.cpp` 與 `client_ACK.cpp` 內的序列輸出。
4. 透過 `LoRa.packetRssi()` 取得 RSSI，可觀察不同距離、天線方式對通訊品質的影響。

## 可延伸的方向
- 導入重試機制：Master 在 timeout 後保留前一次序號，若多次失敗可記錄於 EEPROM 或 JSON log。
- 加入加密/CRC 判斷：透過自訂標頭、短 CRC，避免錯誤封包造成錯誤 ACK。
- 將此範例擴充為多點通訊：Slave 端可根據不同 ID 再回傳資料，Master 可輪詢多個終端。

請參考 `src/main.cpp` 及 `src/client_ACK.cpp` 了解 Master 與 Slave 的程式邏輯，並依實際硬體環境調整頻段與 SyncWord。若有需要，也可以將兩段程式拆成不同的 PlatformIO 環境，便於分別燒寫與除錯。