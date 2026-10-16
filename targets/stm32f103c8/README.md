# STM32F103C8T6（Blue Pill）

## 硬體

- Probe：Black Pill F411CE `339236813132`，`v2.0.0-dirty`（`blackpill-f411ce-nrf54l10-experimental`）。
- 晶片：DBGMCU_IDCODE `0x20036410`（DEV_ID 0x410 medium density，REV 0x2003），CPUID
  `0x411FC231`（Cortex-M3 r1p1），ROM table JEP106 `0x20`（ST）。FLASH_SIZE 寄存器為 64 KiB；
  Black Magic 的 F1 driver 映射 `0x08000000-0x08020000`（128 KiB）。RDP 沒開，WRPR 全部
  `0xFFFFFFFF`。
- SWD：PB8→SWCLK、PB9→SWDIO、GND；**PA5→R（NRST）**。
- UART（CP210x，目前 COM35）：

  | CP210x | Blue Pill |
  |---|---|
  | RX | PA9（target TX） |
  | TX | PA10（target RX） |

- BOOT0 = 0。target 用自己的 USB 供電。

## 測試韌體 `firmware/hello-printf`

Bare-metal，不依賴 HAL／SDK，只需要 Arm GNU Toolchain（已驗證 14.2.Rel1）。

- HSI 8 MHz（不依賴板上的晶振），SysTick 1 ms，idle 時進入 `WFI`。
- USART1 PA9/PA10，115200 8N1；printf 透過 newlib-nano 的 `_write` 輸出（`\n` → `\r\n`）。
- PC13 LED 每秒切換一次。
- 輸出 `BPF-STM32F103C8-HELLO-0001 tick N`；`bpf_tick_count` 可用 SWD 讀取。
- 從 `0x08000000` 開始（沒有 bootloader），約 4.8 KB。

```sh
sh /c/Project/BlackPillFlash-Test/targets/stm32f103c8/firmware/hello-printf/build.sh
# ELF: build/hello-printf.elf
```

link 時出現的 `_close`/`_read` … `is not implemented` 是 nosys stub 的警告，這些函式沒有被用到。

## 燒錄與讀 log

**不要用 `-ConnectUnderReset`**：在這支探針上，F1 的 connect-under-reset 會 `SWD parity error`、scan
失敗（3/3），而且 0.4.0 的 `flash` 在這種情況下仍然 exit 0（MFR-0016、MFR-0017）。一般流程即使
target 在 WFI 也能 attach。

```powershell
cd C:\Project\FirmwareFramework\tools\blackmagic-probe
.\run.cmd probe
.\run.cmd backup -OutputDirectory <dir> -StartAddress 0x08000000 -Length 131072 -ChunkSize 16384
.\run.cmd flash -Firmware <hello-printf.elf>
.\run.cmd reset            # NRST 有接，會真的 reset（UART 可看到開機 banner）
```

`flash` 結束後，請自己確認輸出中每個 section 都是 `matched.`，沒有 `MIS-MATCHED`、`Load failed`、
`SWD scan failed`、`Attaching ... failed`，不能只看 exit code（MFR-0016）。

讀 log：`uart-reader` COM35 115200。target reset 的瞬間，CP210x driver 會在 host 端重送最後一個
USB 封包幾千次（MFR-0018），reset 附近的重複行不是 target 送的。

## 已知問題

| 問題 | 狀態 | Request |
|---|---|---|
| flash 失敗仍 exit 0 | GDB 的 `SWD scan failed`／`Attaching … failed`／`Load failed`／`MIS-MATCHED` 都沒被判定為失敗 | MFR-0016 |
| F1 connect-under-reset scan 失敗 | `SWD parity error` 3/3；一般 scan 3/3 正常 | MFR-0017 |
| `probe -ConnectUnderReset` 讓 target 停住 | NRST 有接時，scan 後沒有 detach／release，target 停住直到下一次 `reset` | MFR-0017 |
| reset 時 UART 出現大量重複行 | CP210x driver 11.4.0.393 重送封包；約 1 秒 13,351 行，超過 115200 baud 的上限 | MFR-0018 |
