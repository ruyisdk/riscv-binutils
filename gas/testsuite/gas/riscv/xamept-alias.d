#as: -march=rv64imfdc_xamept0p4
#objdump: -d
#name: Explicitly typed AME zero LD and scale register aliases

.*: +file format .*

Disassembly of section .text:

0+ <.text>:
[ \t]+0:[ \t]+0c08c277[ \t]+mls.st.e32[ \t]+m4x2,\(a7\),zero
[ \t]+4:[ \t]+1c0a4377[ \t]+mls.tst.e32[ \t]+m6x2,\(s4\),zero
[ \t]+8:[ \t]+0005315f 00000c17[ \t]+mls.st.p6[ \t]+m2,\(a0\),zero
[ \t]+10:[ \t]+0405be5f 00000117[ \t]+mls.tst.e2[ \t]+m28x4,\(a1\),zero
[ \t]+18:[ \t]+60474177[ \t]+mls.1r[ \t]+m2,\(a4\)
[ \t]+1c:[ \t]+605741f7[ \t]+mss.1r[ \t]+m3,\(a4\)
[ \t]+20:[ \t]+10c5b05f 00000417[ \t]+mls.pst.e8[ \t]+m0,\(a1\),a2
[ \t]+28:[ \t]+0205c177[ \t]+mls.st.e8[ \t]+m2x2,\(a1\),zero
[ \t]+2c:[ \t]+0030c05f 00840217[ \t]+madd[ \t]+m0.int8,m1.int8,m3.int8,rnu
[ \t]+34:[ \t]+0010c05f 08840217[ \t]+madd[ \t]+m0.int8,m1.int8,1,rnu
