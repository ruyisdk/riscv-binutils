	.text
	.option norvc
test:
	l.li64 a0,2596069104
	l.li a1,1099511627776
	l.ld a2,123456(a0)
	l.sd a2,-123456(a0)
	l.jal ra,1099511627776
	l.bfeqi a0,60,4,-1,8
	l.brng a0,-16,16,8
	l.btbl a0,1,31,8,4
	.option rvc
	c.nop
