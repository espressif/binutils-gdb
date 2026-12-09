ENTRY (f1)
SECTIONS
{
  .text 0x1000 : {
    *(.literal.f1 .text.f1)
    *(.literal.f2 .text.f2)
    *(.text.fill)
    *(.literal.f3 .text.f3)
  }
}
