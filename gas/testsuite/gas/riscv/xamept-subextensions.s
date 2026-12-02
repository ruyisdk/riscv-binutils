	.text
	mmacc acc0.fp64,m4x4.fp64,m8x4.fp64
	mmacc acc2.fp64,m4x2.fp32,m8x2.tf32
	mmacc acc4.int64,m0.int16,m1.uint16
	mmaccs acc0.fp32,m4.e4m3,m8.e5m2,sc0a[0],sc0b[1]
	mmaccs acc0.fp32,m4.e2m1,m8.e2m1,sc1a[2],sc1b[3]
	mmaccs.b16 acc0.fp32,m4.e3m2,m8.e2m3,sc0a[1],sc0b[2]
	mmaccs.b16 acc0.fp32,m4.e2m1,m8.e2m1,sc1a[0],sc1b[3]
	mla.st.e64 acc6,(a0),a1
