MEMORY
{
 text : origin = $ORIGIN
}

SECTIONS
{
 GROUP:
 {
 .init ALIGN(0x4):{}
 .text ALIGN(0x4):{}
 .BINARY ALIGN(0x4):{}
 .rodata ALIGN(0x40):{}
 .data ALIGN(0x4):{}
 .bss ALIGN(0x4):{}
 .sdata ALIGN(0x20):{}
 .sbss ALIGN(0x4):{}
 .sdata2 ALIGN(0x20):{}
 } > text

 _stack_end = _f_sbss + SIZEOF(.sbss);
 lbl_8040644C = _stack_end;
 _sdata2_end = _f_sdata2 + SIZEOF(.sdata2);
 _stack_addr = (_sdata2_end + $STACKSIZE + 0x7) & ~0x7;
 _db_stack_addr = (_stack_addr + 0x2000);
 _db_stack_end = _stack_addr;
 __ArenaLo = (_db_stack_addr + 0x1f) & ~0x1f;
 __ArenaHi = $ARENAHI;
}

FORCEACTIVE
{
 $FORCEACTIVE
}
