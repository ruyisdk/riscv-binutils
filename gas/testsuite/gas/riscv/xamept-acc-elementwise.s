       .text
       madd acc0.fp32,acc1.fp32,m2.bf16
       madd.row acc0.fp32,acc0.fp32,m12x2.fp32
       mmul.col acc2.fp32,acc4.fp32,m28x2.fp32
       mmax acc0.fp32,acc0.fp32,x0
       msmul.row acc1.int32,acc1.int32,m14x2.int32,rmm
       mmul2exp acc1.int32,acc1.int32,-7,rnu
       madd acc6.int32,acc7.int32,m31[1].uint8
       madd.col acc6.fp32,acc7.fp32,m31[1].e4m3
       mmul2exp.col acc6.int32,acc7.int32,m30x2.int32,rdn,sat,mod
       mmul acc6.fp32,acc4.fp32,acc2.fp32
