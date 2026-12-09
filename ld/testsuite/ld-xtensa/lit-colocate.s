# Literal colocation across wild statements.  The literal of f2 moves
# up next to the literal of f1.  The literal of f3 stays in place,
# because moving it before .text.fill would put it out of l32r range.

	.section .literal.f1, "ax"
	.global lit1
	.align 4
lit1:
	.word 0x11111111

	.section .text.f1, "ax"
	.global f1
	.align 4
f1:
	l32r a2, lit1
	ret

	.section .literal.f2, "ax"
	.global lit2
	.align 4
lit2:
	.word 0x22222222

	.section .text.f2, "ax"
	.global f2
	.align 4
f2:
	l32r a2, lit2
	ret

	.section .text.fill, "ax"
	.global fill
	.align 4
fill:
	.space 300000

	.section .literal.f3, "ax"
	.global lit3
	.align 4
lit3:
	.word 0x33333333

	.section .text.f3, "ax"
	.global f3
	.align 4
f3:
	l32r a2, lit3
	ret
