#as: -march=rv64ifdc_xamept0p4
#objdump: -d --no-show-raw-insn
#name: Explicitly typed AME matrix elementwise operations

.*: +file format .*

Disassembly of section .text:

0+ <.text>:
[ \t]+0:[ \t]+madd[ \t]+m31.int8,m1.int8,-64,rnu
[ \t]+8:[ \t]+mfma[ \t]+m1.fp32,m3.fp32,a0,dyn
[ \t]+10:[ \t]+mmul2exp[ \t]+m2.bf16,m2.bf16,-7,rne
[ \t]+18:[ \t]+mmul2exp[ \t]+m2.int16,m2.int16,m3.int16,rdn,mod
[ \t]+20:[ \t]+mmax[ \t]+m3.fp32,m1.fp32,zero,rne
[ \t]+28:[ \t]+mcmplt[ \t]+m4.uint32,m5.fp32,m6.fp32,rne
[ \t]+30:[ \t]+mneg[ \t]+m1.fp64,m31.fp64,rne
[ \t]+38:[ \t]+madd[ \t]+m0.e2m1,m1.e2m1,m2.e2m1,dyn,sat
[ \t]+40:[ \t]+msmul[ \t]+m2.int8,m3.int8,m4.int8,rmm,sat
[ \t]+48:[ \t]+mbsel[ \t]+m1.uint32,m2.uint32,m3.uint32,rnu
