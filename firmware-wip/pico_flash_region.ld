/* WIP for Pico SDK 2.3.1: application region only; not for flashing. */
/* 16 MiB physical flash assumed. Last 0x2000 bytes are reserved. */
/* XIP 0x10FFE000..0x10FFFFFF: two 4 KiB save sectors. */
/* Verify override precedence, map, UF2 and actual flash before use. */
FLASH(rx) : ORIGIN = 0x10000000, LENGTH = 0x00FFE000