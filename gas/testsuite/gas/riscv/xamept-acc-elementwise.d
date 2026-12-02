#as: -march=rv64ifdc_xamept0p4
#objdump: -d --no-show-raw-insn
#name: Explicitly typed AME accumulator elementwise operations

.*: +file format .*

Disassembly of section .text:

0+ <.text>:
[ \t]+0:[ \t]+madd[ \t]+acc0.fp32,acc1.fp32,m2.bf16,dyn
[ \t]+8:[ \t]+madd.row[ \t]+acc0.fp32,acc0.fp32,m12x2.fp32,dyn
[ \t]+10:[ \t]+mmul.col[ \t]+acc2.fp32,acc4.fp32,m28x2.fp32,dyn
[ \t]+18:[ \t]+mmax[ \t]+acc0.fp32,acc0.fp32,zero,rne
[ \t]+20:[ \t]+msmul.row[ \t]+acc1.int32,acc1.int32,m14x2.int32,rmm,sat
[ \t]+28:[ \t]+mmul2exp[ \t]+acc1.int32,acc1.int32,-7,rnu
[ \t]+30:[ \t]+madd[ \t]+acc6.int32,acc7.int32,m31\[1\].uint8,rnu
[ \t]+38:[ \t]+madd.col[ \t]+acc6.fp32,acc7.fp32,m31\[1\].e4m3,dyn
[ \t]+40:[ \t]+mmul2exp.col[ \t]+acc6.int32,acc7.int32,m30x2.int32,rdn,sat,mod
[ \t]+48:[ \t]+mmul[ \t]+acc6.fp32,acc4.fp32,acc2.fp32,dyn
