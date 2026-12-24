/*
 * ram2_section.ld - places the .ram2 section (LVGL draw buffer, lvgl_port.c)
 * in SRAM2.
 *
 * Kept separate because CubeMX rewrites STM32L476RGTx_FLASH.ld on every code
 * generation. CMakeLists.txt links this file after the main script, which
 * defines the RAM2 region.
 *
 * NOLOAD: the buffer needs no initial contents, so nothing is stored in flash.
 */
SECTIONS
{
  .ram2 (NOLOAD) :
  {
    . = ALIGN(4);
    *(.ram2)
    *(.ram2*)
    . = ALIGN(4);
  } >RAM2
}
