/* STRONKIE-OPOLY link script: one base per hunk (see tools/elf2hunk.py) */
ENTRY(start)
SECTIONS
{
  .chipdata 0x02000000 : { *(.data.chip) . = ALIGN(4); }
  .chipbss  0x03000000 (NOLOAD) : { *(.bss.chip) . = ALIGN(4); }
  .text 0x00000000 : {
    *(.text.start)
    *(.text .text.*)
    *(.rodata .rodata.*)
    *(.data .data.*)
    . = ALIGN(4);
  }
  .bss 0x01000000 (NOLOAD) : {
    __bss_start = .;
    *(.bss .bss.*) *(COMMON)
    . = ALIGN(4);
    __bss_end = .;
  }
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.debug*) }
}
