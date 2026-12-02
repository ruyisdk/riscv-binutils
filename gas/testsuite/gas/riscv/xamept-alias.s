	.text
	mls.st.e32 m4x2,(a7)
	mls.tst.e32 m6x2,(s4)
	mls.st.p6 sc1a,(a0)
	mls.tst.e2 m28x4,(a1)
	mls.1r sc1a,(a4)
	mss.1r sc1b,(a4)
	mls.pst.e8 sc0a,(a1),a2
	mls.st.e8 sc1ax2,(a1),x0
	madd sc0a.int8,sc0b.int8,sc1b.int8
	.set sc0a_delta, 1
	madd m0.int8,m1.int8,sc0a_delta
