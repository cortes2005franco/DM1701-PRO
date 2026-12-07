/* DM1701_FW: project boundary at the end of sector 9. */
__app_limit = 720K;
INCLUDE STM32F405VGTX_FLASH.ld
/* Independently checked against the R20260131 DM1701 loader. */
ASSERT(ORIGIN(FLASH) == 0x0800C000, "DM1701: wrong application origin")
ASSERT(ORIGIN(FLASH) + LENGTH(FLASH) == 0x080C0000, "DM1701: wrong flash boundary")
ASSERT(ADDR(.codec_bin_section_1) + 1024 <= 0x0807537C, "DM1701: less than 1 KiB before codec")
ASSERT(ADDR(.codec_bin_section_1) + SIZEOF(.codec_bin_section_1) == 0x0807537C + 0x48BB0, "DM1701: incorrect codec reservation")
