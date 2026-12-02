#as: -march=rv64imc_xzl0p1 -mno-relax
#source: xzl.s
#objdump: -d --no-show-raw-insn
#name: Zl 48-bit RV64

.*:[ \t]+file format .*


Disassembly of section .text:

0+ <test>:
[ \t]+0:[ \t]+l.li[ \t]+a0,305419896
[ \t]+6:[ \t]+l.addi[ \t]+a1,a0,123456
[ \t]+c:[ \t]+l.andi[ \t]+a2,a1,-123456
[ \t]+12:[ \t]+l.lw[ \t]+a3,123456\(a0\)
[ \t]+18:[ \t]+l.sw[ \t]+a3,-123456\(a0\)
[ \t]+1e:[ \t]+l.beq[ \t]+a0,a1,1048574
[ \t]+24:[ \t]+l.bgeu[ \t]+a0,a1,-1048576
[ \t]+2a:[ \t]+l.bzb[ \t]+a0,8
[ \t]+30:[ \t]+l.beqi[ \t]+a0,-1024,8
[ \t]+36:[ \t]+nop
