# Adapted from emoose/re4 (src/lib/tealeaf.c, CC0-1.0).
# SN Systems libsn: runtime functions that code compiled by CodeWarrior expects.
.include "macros.inc"
.file "tealeaf.s"

.text
.balign 4

.fn __cvt_fp2unsigned, global
	stwu r1, -0x10(r1)
	lis r9, two31@ha
	addi r9, r9, two31@l
	lfd f0, 0x0(r9)
	fcmpu cr0, f1, f0
	cror un, eq, gt
	bso .Lbig
	fctiwz f0, f1
	stfd f0, 0x8(r1)
	lwz r3, 0xc(r1)
	b .Lconverted
.Lbig:
	fsub f0, f1, f0
	fctiwz f13, f0
	stfd f13, 0x8(r1)
	lwz r3, 0xc(r1)
	xoris r3, r3, 0x8000
.Lconverted:
	addi r1, r1, 0x10
	blr
.endfn __cvt_fp2unsigned

# CodeWarrior's names for the 64-bit helpers of libgcc
.fn __shr2u, global
	b __lshrdi3
.endfn __shr2u

.fn __div2i, global
	b __divdi3
.endfn __div2i

.fn __shl2i, global
	b __ashldi3
.endfn __shl2i

.fn __mod2i, global
	b __moddi3
.endfn __mod2i

.fn __shr2i, global
	b __ashrdi3
.endfn __shr2i

.fn __div2u, global
	b __udivdi3
.endfn __div2u

.fn __mod2u, global
	b __umoddi3
.endfn __mod2u

# CodeWarrior's va_arg. r3: va_list, r4: type (0 by reference, 1 word, 2 double word, 3 double, 4 vector)
.fn __va_arg, global
	clrlwi r0, r4, 24
	lbz r6, 0x0(r3)
	cmplwi r0, 0x4
	addi r7, r3, 0x0
	extsb r6, r6
	li r5, 0x8
	li r8, 0x4
	li r9, 0x1
	li r10, 0x0
	li r11, 0x0
	li r12, 0x4
	bne .Lnotquad
	lwz r4, 0x4(r3)
	addi r0, r4, 0xf
	clrrwi r4, r0, 4
	addi r0, r4, 0x10
	stw r0, 0x4(r3)
	mr r3, r4
	blr
.Lnotquad:
	cmplwi r0, 0x3
	bne .Lnotreal
	lbz r6, 0x1(r3)
	addi r7, r3, 0x1
	li r8, 0x8
	extsb r6, r6
	li r11, 0x20
	li r12, 0x8
.Lnotreal:
	clrlwi r0, r4, 24
	cmplwi r0, 0x2
	bne .Lnotdoubleword
	clrlwi. r0, r6, 31
	li r8, 0x8
	li r5, 0x7
	beq .Laligned
	li r10, 0x1
.Laligned:
	li r9, 0x2
.Lnotdoubleword:
	cmpw r6, r5
	bge .Lonstack
	add r6, r6, r10
	lwz r5, 0x8(r3)
	mullw r3, r6, r12
	add r0, r6, r9
	add r6, r11, r3
	stb r0, 0x0(r7)
	add r6, r5, r6
	b .Lgotaddress
.Lonstack:
	li r0, 0x8
	stb r0, 0x0(r7)
	subi r0, r8, 0x1
	nor r6, r0, r0
	lwz r0, 0x4(r3)
	add r5, r8, r0
	subi r0, r5, 0x1
	and r6, r6, r0
	add r0, r6, r8
	stw r0, 0x4(r3)
.Lgotaddress:
	clrlwi. r0, r4, 24
	bne .Lbyvalue
	lwz r6, 0x0(r6)
.Lbyvalue:
	mr r3, r6
	blr
.endfn __va_arg

.rodata
.balign 8

.obj two31, local
	.double 2147483648
.endobj two31
