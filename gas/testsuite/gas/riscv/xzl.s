	.text
	.option norvc
test:
	l.li a0,305419896
	l.addi a1,a0,123456
	l.andi a2,a1,-123456
	l.lw a3,123456(a0)
	l.sw a3,-123456(a0)
	l.beq a0,a1,1048574
	l.bgeu a0,a1,-1048576
	l.bzb a0,8
	l.beqi a0,-1024,8
	.option rvc
	c.nop
