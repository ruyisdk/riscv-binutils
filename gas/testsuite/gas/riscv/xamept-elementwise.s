       .text
       madd m31.int8,m1.int8,-64
       mfma m1.fp32,m3.fp32,a0
       mmul2exp m2.bf16,m2.bf16,-7,rne
       mmul2exp m2.int16,m2.int16,m3.int16,rdn,mod
       mmax m3.fp32,m1.fp32,x0
       mcmplt m4.uint32,m5.fp32,m6.fp32
       mneg m1.fp64,m31.fp64
       madd m0.e2m1,m1.e2m1,m2.e2m1
       msmul m2.int8,m3.int8,m4.int8,rmm
       mbsel m1.uint32,m2.uint32,m3.uint32
