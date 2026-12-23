/* SPDX-License-Identifier: BSD-3-Clause
   Copyright (C) 2026 The authors of the HLS project

   A program that is loaded into one memory.  To choose, for example:
   -Wl,--defsym=__memory_size=0x10000,--defsym=__stack_size=0x1000 */

ENTRY(_start)

/* Only here does DEFINED see what the command line defines after this file. */
MEMORY
{
  memory (rwx) : ORIGIN = DEFINED(__memory_start) ? __memory_start : 0x80000000,
                 LENGTH = DEFINED(__memory_size) ? __memory_size : 0x800000
  /* For its length alone. */
  stack (rw) : ORIGIN = 0, LENGTH = DEFINED(__stack_size) ? __stack_size : 0x10000
}

PHDRS
{
  text PT_LOAD FLAGS(5);
  data PT_LOAD FLAGS(6);
  tls PT_TLS FLAGS(4);
}

SECTIONS
{
  . = ORIGIN(memory);
  .text : {
    KEEP (*(.text.init.enter))
    KEEP (*(.init .init.*))
    *(.text.unlikely .text.unlikely.*)
    *(.text.startup .text.startup.*)
    *(.text .text.* .gnu.linkonce.t.*)
    KEEP (*(.fini .fini.*))
    PROVIDE (etext = .);
  } :text
  .rodata : { *(.rodata .rodata.* .gnu.linkonce.r.* .srodata .srodata.*) }
  .eh_frame_hdr : { *(.eh_frame_hdr .eh_frame_entry .eh_frame_entry.*) }
  .eh_frame : { KEEP (*(.eh_frame .eh_frame.*)) }
  .gcc_except_table : { *(.gcc_except_table .gcc_except_table.*) }

  .preinit_array : {
    PROVIDE_HIDDEN (__preinit_array_start = .);
    KEEP (*(.preinit_array))
    PROVIDE_HIDDEN (__preinit_array_end = .);
  } :data
  .init_array : {
    PROVIDE_HIDDEN (__init_array_start = .);
    KEEP (*(SORT_BY_INIT_PRIORITY(.init_array.*) SORT_BY_INIT_PRIORITY(.ctors.*)))
    KEEP (*(.init_array .ctors))
    PROVIDE_HIDDEN (__init_array_end = .);
  }
  .fini_array : {
    PROVIDE_HIDDEN (__fini_array_start = .);
    KEEP (*(SORT_BY_INIT_PRIORITY(.fini_array.*) SORT_BY_INIT_PRIORITY(.dtors.*)))
    KEEP (*(.fini_array .dtors))
    PROVIDE_HIDDEN (__fini_array_end = .);
  }

  .data : {
    *(.data.rel.ro .data.rel.ro.*)
    *(.data .data.* .gnu.linkonce.d.*)
    *(.sdata .sdata.* .gnu.linkonce.s.*)
  }

  /* The thread-local variables of the first thread, where it uses them.  A system
     with more threads copies .tdata for each before it starts any. */
  .tdata : { *(.tdata .tdata.* .gnu.linkonce.td.*) } :data :tls
  .tbss : { *(.tbss .tbss.* .gnu.linkonce.tb.*) *(.tcommon) } :data :tls
  __tls_base = SIZEOF(.tdata) ? ADDR(.tdata) : ADDR(.tbss);
  PROVIDE (__tdata_size = SIZEOF(.tdata));
  PROVIDE (__tls_size = ADDR(.tbss) + SIZEOF(.tbss) - __tls_base);

  .bss (NOLOAD) : {
    __bss_start = .;
    /* .tbss takes no space of its own. */
    . = . + (ADDR(.tbss) + SIZEOF(.tbss) > . ? ADDR(.tbss) + SIZEOF(.tbss) - . : 0);
    *(.sbss .sbss.* .gnu.linkonce.sb.* .scommon)
    *(.bss .bss.* .gnu.linkonce.b.*)
    *(COMMON)
    . = ALIGN(16);
  } :data
  _end = .;
  PROVIDE (end = .);

  PROVIDE (__stack = ORIGIN(memory) + LENGTH(memory));
  PROVIDE (__heap_end = ORIGIN(memory) + LENGTH(memory) - LENGTH(stack));
  ASSERT (_end <= __heap_end, "the program and its stack do not fit into __memory_size")

  .comment 0 : { *(.comment) } :NONE
  .debug_aranges 0 : { *(.debug_aranges) }
  .debug_info 0 : { *(.debug_info .gnu.linkonce.wi.*) }
  .debug_abbrev 0 : { *(.debug_abbrev) }
  .debug_line 0 : { *(.debug_line .debug_line.*) }
  .debug_line_str 0 : { *(.debug_line_str) }
  .debug_frame 0 : { *(.debug_frame) }
  .debug_str 0 : { *(.debug_str) }
  .debug_str_offsets 0 : { *(.debug_str_offsets) }
  .debug_loclists 0 : { *(.debug_loclists) }
  .debug_rnglists 0 : { *(.debug_rnglists) }
  .debug_addr 0 : { *(.debug_addr) }
  .debug_macro 0 : { *(.debug_macro) }
  /DISCARD/ : { *(.note.GNU-stack) }
}
