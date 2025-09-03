/* linker.ld */
ENTRY(reset_handler)

MEMORY
{
  RAM (rwx) : ORIGIN = 0x0, LENGTH = 128M
}

SECTIONS
{
  .text :
  {
    KEEP(*(.vectors))
    *(.text*)
  } > RAM

  .rodata :
  {
    *(.rodata*)
  } > RAM
  
  .data :
  {
    *(.data*)
  } > RAM

  .bss :
  {
    *(.bss*)
  } > RAM
}