	l.addi a0,a1,33554432
	l.bbs a0,32,8
	l.beq a0,a1,3
	l.bbs a0,external,8
