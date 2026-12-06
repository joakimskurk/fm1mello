/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* Felucca memory map.
 * Code + constants execute in place from XIP (app.bin offset 0 = 0x02000120).
 * 0x01C00000..0x01C07F00 holds .ram_text (code that must run while the flash
 * is busy: the flash driver), .c1_text (the second core's waiting loop, fm1_cpu1.h; SkurkyMello: as
 * SLOOP 2.8.3) and .ram_audio (SkurkyMello 0.5-f146: the audio path's hot functions, tools/build.py RAM_AUDIO);
 * 0x01C07F00.. stays for crt0's STATUS words (RAM-run debug).
 * RAM  : .data/.bss (96 KiB)
 * POOL : big zero-initialised buffers (FX lines, canvases), section .pool
 * STACKS with 256-byte guard bands; NOINIT survives resets and UBOOT entry.
 * 0x01C7FD50.. is reserved: boot_info, boot-state mailbox, vector table. */
MEMORY
{
    XIP    (rx)  : ORIGIN = 0x02000120, LENGTH = 0x8DFBC
    RAMTEXT (rwx): ORIGIN = 0x01C00000, LENGTH = 0x7F00
    RAM    (rwx) : ORIGIN = 0x01C08000, LENGTH = 96K
    POOL   (rw)  : ORIGIN = 0x01C20000, LENGTH = 0x54000
    NOINIT (rw)  : ORIGIN = 0x01C7C000, LENGTH = 0x3D50
}
SECTIONS
{
    /* first in flash, as near RAM as it gets: the functions .ram_audio calls directly (a call between RAM and flash
     * reaches only flash's first KB; tools/build.py RAM_AUDIO) */
    .text : { KEEP(*(.text.crt0))
              *(.text.memcpy) *(.text.memset) *(.text.mul64) *(.text.mac64) *(.text.mul64_shr) *(.text.mulu64)
              *(.text.mulu64_shr) *(.text.main_biquad_step) *(.text.tone_lp24) *(.text.tone_shape) *(.text.osc_sample)
              *(.text.soft_drive) *(.text.delay_read) *(.text.delay_taps) *(.text.delay_fit) *(.text.reverb_return)
              *(.text.queue_pop_due) *(.text.parts_job_next) *(.text.mello_delay_div_ms) *(.text.tone_curve_begin)
              *(.text.semi_ratio_q16) *(.text.ramp_to)
              *(.text*) *(.rodata*) . = ALIGN(4); _etext = .; } > XIP
    .ram_text : { _rt_start = .; KEEP(*(.ram_text*)) . = ALIGN(4); } > RAMTEXT AT > XIP
    _rt_load = LOADADDR(.ram_text);
    .c1_text : { _c1_start = .; KEEP(*(.c1_text*)) . = ALIGN(4); _c1_end = .; } > RAMTEXT AT > XIP
    _c1_load = LOADADDR(.c1_text);
    .ram_audio : { _ra_start = .; *(.ramt.*) . = ALIGN(4); _ra_end = .; } > RAMTEXT AT > XIP
    _ra_load = LOADADDR(.ram_audio);
    _rt_end = _ra_end;                  /* the guard's RAM code window covers all three (fm1_cpu1.h) */
    .data : { . = ALIGN(4); _data_start = .; *(.data*) *(.sdata*) . = ALIGN(4); _data_end = .; } > RAM AT > XIP
    _data_load = LOADADDR(.data);
    .bss (NOLOAD) : { _bss_start = .; *(.bss*) *(.sbss*) *(COMMON) . = ALIGN(4); _bss_end = .; } > RAM
    .pool (NOLOAD) : { _pool_start = .; *(.pool*) . = ALIGN(4); _pool_end = .; } > POOL
    /* (SLOOP 2.8.3) .noinit.c1bar (fm1_cpu1.h, one core until power-off) after the others: none of them moves */
    .noinit (NOLOAD) : { *(.noinit) *(.noinit.*) } > NOINIT
    _guard0 = 0x01C74000; _ustack_lo = 0x01C74100; _ustack_top = 0x01C7A000;
    _guard1 = 0x01C7A000; _sstack_lo = 0x01C7A100; _sstack_top = 0x01C7C000;
    /DISCARD/ : { *(.comment) *(.note*) }
}
