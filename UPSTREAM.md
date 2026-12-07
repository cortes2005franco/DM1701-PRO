Firmware source: https://github.com/dondch/OpenGD77-AES256
Pinned commit: 8628857e7f1374310ab385d72e86c647b2d565ac
Official source: https://www.opengd77.com/downloads/releases/MDUV380_DM1701/R20260131/sources_and_tools/OpenGD77_MDUV380_DM1701_20260130.zip

The patch in docs/upstream runs from the unpacked official source tree to the pinned fork, before local changes. SHA256SUMS records the downloaded ZIP and the patch. The former portable project is archived under experiments/portable and is outside the firmware source search and workflow discovery paths.

DM1701_FW and MDUV380_10W_PLUS_FW both reference STM32F405VGTX_FLASH.ld in the official .cproject. The official loader uses offset 0x6937C and length 0x48BB0, mapping to 0x0807537C with application origin 0x0800C000. The DM diagnostic target limits the application to sectors 3–9 (720 KiB) and reserves at least 8 KiB before the codec as an engineering margin. The upstream 10 W flash length is 1024 KiB minus 48 KiB. SRAM and CCM are measured with AES linked. This diagnostic workflow publishes logs and the linker map; hardware testing is pending.
