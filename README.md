# BlackPillFlash Tester
- 我把 BlackPill (STM32F411CEU6) 變成 BlackMagic 燒 錄器
- 新增支援 nRF54L10
- 這個專案是用來測試 BlackPillFlash, 能否支援各種 SWD  燒錄 
- 燒錄工具流程由 C:\Project\FirmwareFramework 提供, 有問題須回饋以修正
- 目前先測試 nRF54L10

## 與 blackmagic-probe-firmware 的關係

- 本專案位於 `C:\Project\blackmagic-probe\BlackPillFlash-Test`（2026-11-10 自 `C:\Project\BlackPillFlash-Test` 移入）。
- 探針韌體由 `..\blackmagic-probe-firmware` 建置並發布到 FirmwareFramework；本專案只使用，不修改探針韌體或燒錄工具。

## 規則

- 燒錄一律使用 FirmwareFramework `tools/blackmagic-probe`；工具有問題時不在本專案
  自行 fork，而是向 FirmwareFramework 提出 MFR request，並在測試紀錄標示 workaround。
- 除非另外指定，只寫入 application 區；不寫 UICR、OTP、option bytes、保護設定。
- 任何寫入前先完整備份 target 的 application flash/RRAM。
- 每個 target 的測試韌體只需能開機並 printf，另提供一個可由 SWD 讀取的全域計數器，
  在沒接 UART 時也能證明映像正在執行。

## FirmwareFramework 註冊

- Project ID：`blackpillflash_test`
- 登記位置：`C:\Project\FirmwareFramework\projects\blackpillflash_test\`
- Pinned：FirmwareFramework main `a38be08`（`blackmagic-probe` 0.3.2）

## 目錄

```text
scripts/ncs-env.sh                 Git Bash 進入 NCS v3.3.4 toolchain 環境
targets/<target>/README.md         該 target 的 build、燒錄步驟與已知問題
targets/<target>/firmware/<name>/  測試韌體 source
test-log/YYYYMMDD-<target>.md      實機測試紀錄
backups/<target>/<id>/             寫入前的 target 備份（本機保存，不散佈）
```

新增 target（STM32、APM、GD、Sonix…）時，依同樣結構新增 `targets/<target>/`。Cortex-M 的
bare-metal 範本可參考 `targets/stm32f103c8/firmware/hello-printf`（只需要 Arm GNU Toolchain）。

## Target 狀態

| Target | 測試韌體 | Scan | Backup | Flash + verify | 執行確認 | 紀錄 |
|---|---|---|---|---|---|---|
| nRF54L10 | `hello-printf` 0003 | ✅ | ⚠️ 封包錯誤需重讀 | ✅ | ✅ UART COM35（TX P1.10 / RX P1.09） | [20261016](test-log/20261016-nrf54l10.md) |
| STM32F103C8（Blue Pill） | `hello-printf` 0001 | ✅ | ✅ 0 retries | ✅（不可用 `-ConnectUnderReset`） | ✅ UART COM35（PA9 / PA10） | [20261016](test-log/20261016-stm32f103c8.md) |
