	.text
	.option norvc
test:
	csrr a0,amenlenb
	mls.st.e8 m0,(a0),a1
	mls.tst.e8 m1,(a2),a3
	mzero acc0
	mmacc acc0.int32,m0.int8,m1.int8
	msa.st.e32 acc0,(a4),a5
	mcvt m4[1].e4m3,acc1.fp32,rne
	mls.1r m31,(a0)
	mss.1r m31,(a0)
	mla.1r acc7,(a0)
	msa.1r acc7,(a0)
	mdiscard
	mls.pst.e8 m0,(a0),a1
	mls.ptst.e8 m1,(a0),a1
	msa.pst.e32 acc0,(a0),a1
	mss.ptst.e64 m28x4,(a0),a1
	mla.pst.e64 acc6,(a0),a1
