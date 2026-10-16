# nRF54L10

## 硬體

- Probe：Black Pill F411CE，Serial `339236813132`，firmware
  `v2.0.0-dirty`（FirmwareFramework `blackpill-f411ce-nrf54l10-experimental`）。
- SWD 接線：PB8/SWCLK、PB9/SWDIO、GND。**板上的 nRESET 沒有接出來**，PA5/NRST 沒有連到 target。
  所以 `monitor reset` 無效（MFR-0014）；`-ConnectUnderReset` 仍然有效，它是讓睡眠中的
  target 能 attach，不是靠 NRST。
- UART 接線（2026-10-16 以 SWD 腳位探測確認，線上沒有標示）：

  | CP210x USB-UART（目前 COM35） | nRF54L10 |
  |---|---|
  | TX | P1.09（target RX） |
  | RX | P1.10（target TX） |

  Black Pill 的 UART（COM20）沒有接到 target。
- Memory map（SWD 回報）：RRAM `0x00000000-0x000FD000`、UICR `0x00FFD000-0x00FFE000`、
  RAM `0x20000000-0x20030000`。

## 測試韌體 `firmware/hello-printf`

- NCS v3.3.4，board `nrf54l15dk/nrf54l10/cpuapp`（無 MCUboot，ELF 從 `0x0` 開始）。
- Console：uart20，以 `board-uart.overlay` 改成 TX P1.10、RX P1.09，115200 8N1。
  DK 預設的 P1.04/P1.05 在這塊板子上沒有接 UART。
- 使用 LFRC（`CONFIG_CLOCK_CONTROL_NRF_K32SRC_RC=y`）。預設的 LFXO 在本板會卡在
  `nrfx_grtc_syscounter_start`，到不了 `main()`。
- `FW_TAG` 每次需要區分映像時加一；`bpf_tick_count` 每秒 +1，可用 SWD 讀取。
- 輸出：`BPF-NRF54L10-HELLO-0003 tick N`，每秒一行。

Build（Git Bash）：

```sh
source /c/Project/BlackPillFlash-Test/scripts/ncs-env.sh
cd /c/Project/BlackPillFlash-Test/targets/nrf54l10/firmware/hello-printf
west build -b nrf54l15dk/nrf54l10/cpuapp -d build
# ELF: build/hello-printf/zephyr/zephyr.elf
```

## 燒錄與讀 log

`blackmagic-probe` 0.4.0（FirmwareFramework `79ea639`）起可直接使用正式流程。target
在睡眠時必須加 `-ConnectUnderReset`。`flash` 之後 target 會從 entry point 重新執行
（GDB `load` 設定了 PC），不是經過 hardware reset：

```powershell
cd C:\Project\FirmwareFramework\tools\blackmagic-probe
.\run.cmd select -SerialNumber 339236813132
.\run.cmd probe -ConnectUnderReset
.\run.cmd backup -ConnectUnderReset -OutputDirectory <dir> -StartAddress 0 -Length 1036288 -ChunkSize 16384
.\run.cmd flash -ConnectUnderReset -Firmware <zephyr.elf>

cd ..\uart-reader
.\run.cmd read -Port COM35 -BaudRate 115200 -DurationSeconds 5
```

需要單獨 reset 時，`run.cmd reset` 目前無效（exit 0 但 target 沒有 reset，MFR-0014）。
改用 SYSRESETREQ（Git Bash）：

```sh
arm-none-eabi-gdb --batch --quiet -nx -ex 'target extended-remote \\\\.\\COM19' \
  -ex "monitor connect_rst enable" -ex "monitor swdp_scan" -ex "attach 1" \
  -ex "set mem inaccessible-by-default off" -ex "monitor connect_rst disable" \
  -ex "set *(unsigned int*)0xE000ED0C = 0x05FA0004" -ex detach -ex quit < /dev/null
```

## 已知問題

| 問題 | 狀態 | Request |
|---|---|---|
| PS 5.1 下 GDB stderr 讓工具中止 | 0.4.0 已修正，`probe`/`flash` 實測 exit 0；第一行 stderr 仍以 `NativeCommandError` 格式顯示（只影響輸出顯示） | MFR-0011 |
| RRAM 讀取封包錯誤，chunk 缺漏 | 0.4.0 `-BackupRetries` 實測三次完整備份一致（每次重試 4～12 次）；探針端根因仍在 | MFR-0012 |
| 睡眠中的 target 無法一般 attach | 0.4.0 `-ConnectUnderReset` 實測 flash/backup PASS；探針韌體根因未查 | MFR-0013 |
| `reset` 回報成功但沒有 reset | nRESET 沒有接出來，`monitor reset` 無效；改用 SYSRESETREQ | MFR-0014 |
| GDB 在 scan 後卡住 | 4 次完整備份中發生 1 次，工具沒有逾時；外層加 `timeout` | MFR-0015 |
