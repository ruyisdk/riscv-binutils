#as: -march=rv64im_xamepte0p4
#objdump: -d --no-show-raw-insn
#name: Explicitly typed AME embedded queries and accumulator parts

.*: +file format .*

Disassembly of section .text:

0+ <.text>:
[ \t]+0:[ \t]+csrr[ \t]+a0,amerows
[ \t]+4:[ \t]+csrr[ \t]+a1,amenlenb
[ \t]+8:[ \t]+mmacc[ \t]+acc3.int32,m0.int8,m1.int8
[ \t]+c:[ \t]+mcvt[ \t]+m4\[0\].int8,acc0\[7\].int32,sat
[ \t]+14:[ \t]+msa.pst.e32[ \t]+acc3,\(a0\),a1
