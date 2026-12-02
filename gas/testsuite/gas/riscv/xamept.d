#as: -march=rv64ifdc_xamept0p4_xamepti16i64mm0p4
#source: xamept.s
#objdump: -d --no-show-raw-insn
#name: Explicitly typed AME RV64

.*:[ \t]+file format .*


Disassembly of section .text:

0+ <test>:
[ \t]+0:[ \t]+csrr[ \t]+a0,amenlenb
[ \t]+4:[ \t]+mls.st.e8[ \t]+m0,\(a0\),a1
[ \t]+8:[ \t]+mls.tst.e8[ \t]+m1,\(a2\),a3
[ \t]+c:[ \t]+mzero[ \t]+acc0
[ \t]+10:[ \t]+mmacc[ \t]+acc0.int32,m0.int8,m1.int8
[ \t]+14:[ \t]+msa.st.e32[ \t]+acc0,\(a4\),a5
[ \t]+18:[ \t]+mcvt[ \t]+m4\[1\].e4m3,acc1.fp32,rne
[ \t]+20:[ \t]+mls.1r[ \t]+m31,\(a0\)
[ \t]+24:[ \t]+mss.1r[ \t]+m31,\(a0\)
[ \t]+28:[ \t]+mla.1r[ \t]+acc7,\(a0\)
[ \t]+2c:[ \t]+msa.1r[ \t]+acc7,\(a0\)
[ \t]+30:[ \t]+mdiscard[ \t]*
[ \t]+34:[ \t]+mls.pst.e8[ \t]+m0,\(a0\),a1
[ \t]+3c:[ \t]+mls.ptst.e8[ \t]+m1,\(a0\),a1
[ \t]+44:[ \t]+msa.pst.e32[ \t]+acc0,\(a0\),a1
[ \t]+4c:[ \t]+mss.ptst.e64[ \t]+m28x4,\(a0\),a1
[ \t]+54:[ \t]+mla.pst.e64[ \t]+acc6,\(a0\),a1
