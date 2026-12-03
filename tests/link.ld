/* link.ld — раскладка программы в памяти Spike */
OUTPUT_ARCH(riscv)
ENTRY(_start)                 /* точка входа */

SECTIONS
{
  . = 0x80000000;             /* начало RAM в Spike */
  .text   : { *(.text*) }     /* код */
  . = ALIGN(0x1000);
  .tohost : { *(.tohost) }    /* переменные связи со Spike */
  .data   : { *(.data*) }     /* данные */
  .bss    : { *(.bss*) }      /* нулевые данные */
}