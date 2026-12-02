#as: -march=rv64im_xameptfp64mm0p4_xameptfp32fp64mm0p4_xamepti16i64mm0p4_xameptxnofp8fp32mm0p4_xameptxnofp4fp32mm0p4
#objdump: -d --no-show-raw-insn
#name: Explicitly typed AME optional wide and block-scaled multiplication

.*: +file format .*

Disassembly of section .text:

0+ <.text>:
[ \t]+0:[ \t]+mmacc[ \t]+acc0.fp64,m4x4.fp64,m8x4.fp64,dyn
[ \t]+8:[ \t]+mmacc[ \t]+acc2.fp64,m4x2.fp32,m8x2.tf32,dyn
[ \t]+10:[ \t]+mmacc[ \t]+acc4.int64,m0.int16,m1.uint16
[ \t]+18:[ \t]+mmaccs[ \t]+acc0.fp32,m4.e4m3,m8.e5m2,sc0a\[0\],sc0b\[1\],dyn
[ \t]+20:[ \t]+mmaccs[ \t]+acc0.fp32,m4.e2m1,m8.e2m1,sc1a\[2\],sc1b\[3\],dyn
[ \t]+28:[ \t]+mmaccs.b16[ \t]+acc0.fp32,m4.e3m2,m8.e2m3,sc0a\[1\],sc0b\[2\],dyn
[ \t]+30:[ \t]+mmaccs.b16[ \t]+acc0.fp32,m4.e2m1,m8.e2m1,sc1a\[0\],sc1b\[3\],dyn
[ \t]+38:[ \t]+mla.st.e64[ \t]+acc6,\(a0\),a1
