#as: -march=rv64ifdc_xamept0p4
#objdump: -d --no-show-raw-insn
#name: Explicitly typed AME reductions, scalar moves and constants

.*: +file format .*

Disassembly of section .text:

0+ <.text>:
[ \t]+0:[ \t]+mredmax.row[ \t]+m14x2.fp32,acc0.fp32
[ \t]+8:[ \t]+mredmin.col[ \t]+acc6.fp32,acc6.fp32
[ \t]+10:[ \t]+mredmax.row[ \t]+m31\[7\].int2,m0\[6\].int2
[ \t]+18:[ \t]+mredmin.col[ \t]+m28x4.uint64,m0x4.uint64
[ \t]+20:[ \t]+mcvt[ \t]+m0.uint16,m31.uint16
[ \t]+28:[ \t]+mcvt[ \t]+acc7.uint32,m30x2.uint32
[ \t]+30:[ \t]+mcvt[ \t]+m28x2.uint32,acc7.uint32
[ \t]+38:[ \t]+mcvt[ \t]+acc7.uint32,acc0.uint32
[ \t]+40:[ \t]+mfill.e16[ \t]+m8,t0
[ \t]+44:[ \t]+mid.row.e32[ \t]+m28x4
[ \t]+48:[ \t]+mid.col.e64[ \t]+m31
[ \t]+4c:[ \t]+mmv.m.x.e32[ \t]+m4,a1,t1
[ \t]+50:[ \t]+mmv.x.m.e32[ \t]+a0,m4,zero
