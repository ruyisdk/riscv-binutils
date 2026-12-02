#as: -march=rv64imc_xzl0p1 -mno-relax
#source: xzl-64.s
#objdump: -d --no-show-raw-insn
#name: Zl mixed 48/64-bit RV64

.*:[ \t]+file format .*


Disassembly of section .text:

0+ <test>:
[ \t]+0:[ \t]+l.li64[ \t]+a0,2596069104
[ \t]+8:[ \t]+l.li64[ \t]+a1,1099511627776
[ \t]+10:[ \t]+l.ld[ \t]+a2,123456\(a0\)
[ \t]+16:[ \t]+l.sd[ \t]+a2,-123456\(a0\)
[ \t]+1c:[ \t]+l.jal64[ \t]+ra,1099511627776
[ \t]+24:[ \t]+l.bfeqi[ \t]+a0,60,4,-1,8
[ \t]+2c:[ \t]+l.brng[ \t]+a0,-16,16,8
[ \t]+34:[ \t]+l.btbl[ \t]+a0,1,31,8,4
[ \t]+3c:[ \t]+nop
