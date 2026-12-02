	.text
	csrr a0,amerows
	csrr a1,amenlenb
	mmacc acc3.int32,m0.int8,m1.int8
	mcvt m4[0].int8,acc0[7].int32,sat
	msa.pst.e32 acc3,(a0),a1
