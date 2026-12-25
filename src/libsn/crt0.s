# Adapted from nfsmw (dbalatoni13/nfsmw, src/LibSN/crt0.s, CC0-1.0) and emoose/re4 (src/lib/__start.c, crt0.c, CC0-1.0).
# SN Systems libsn: the entry point.
.include "macros.inc"
.include "libsn/snasm.inc"
.file "crt0.s"

.section .init, "ax"
.balign 4

.fn __start, global
	lwi r1, _stack_addr
	lis r2, _SDA_BASE_ + 0x10000@h	# _SDA2_BASE_ of SN's linker
	ori r2, r2, _SDA_BASE_ + 0x10000@l
	lwi r13, _SDA_BASE_
	bl __init_gqrs
	bl __init_fprs
	bl __init_hardware
	li r0, -0x1
	stwu r1, -0x8(r1)
	stw r0, 0x4(r1)
	stw r0, 0x0(r1)
	lwi r3, _f_bss
	li r4, 0x0
	lwi r5, _e_bss
	subf r5, r3, r5
	bl memset
	lwi r3, _f_sbss
	li r4, 0x0
	lwi r5, _e_sbss
	subf r5, r3, r5
	bl memset
	li r4, 0x0
	lis r5, 0x8000
	stw r4, 0x44(r5)	# __DBInterface.exceptionMask
	li r29, 0x0
	lwi r6, 0x800000f4	# debug information of the disc (bi2.bin)
	lwz r6, 0x0(r6)
	cmpwi r6, 0x0
	beq .Lnodebugger
	lwz r3, 0xc(r6)		# debug flag: the kind of host link
	cmplwi r3, 0x2
	blt .Lnodebugger
	bl SNDebugInit
	li r29, 0x1
.Lnodebugger:
	bl __get_args
	mr r30, r3
	mr r31, r4
	bl DBInit
	bl OSInit
	lis r4, 0x8000
	lhz r3, 0x30e6(r4)	# device code
	andi. r4, r3, 0x8000
	beq .Lcheckpads
	andi. r3, r3, 0x7fff
	cmplwi r3, 0x1
	bne .Lnopadcheck
.Lcheckpads:
	bl __check_pad3
.Lnopadcheck:
	bl __premain
	mr r3, r30
	mr r4, r31
	bl __premain
	bl __init_user
	cmpwi r29, 0x0
	beq .Lrunmain
	lwi r3, versionmsg
	lwi r4, __SN_Libsn_version
	lwz r4, 0x0(r4)
	bl OSReport
	lwi r3, waitmsg
	bl OSReport
	# Turn interrupts off, then trace the first instruction of what follows: the debugger stops there
	mfmsr r5
	ori r4, r5, 0x8000
	xori r4, r4, 0x8000
	mtmsr r4
	sync
	ori r5, r5, 0x200
	mtsrr1 r5
	lwi r4, .Lrunmain
	mtsrr0 r4
	rfi
.Lrunmain:
	mr r3, r30
	mr r4, r31
	bl main
	b exit
.endfn __start

# Returns argc and argv from bi2.bin, with the pointers relocated, and keeps them out of the arena.
.fn __get_args, local
	lwi r6, 0x800000f4
	lwz r5, 0x0(r6)
	cmpwi r5, 0x0
	bne .Lhavebi2
.Lnoargs:
	li r3, 0x0
	li r4, 0x0
	blr
.Lhavebi2:
	lwz r6, 0x8(r5)		# offset of the arguments
	cmpwi r6, 0x0
	beq .Lnoargs
	add r6, r5, r6
	lwz r3, 0x0(r6)
	cmpwi r3, 0x0
	beq .Lnoargs
	addi r4, r6, 0x4
	mtctr r3
.Lrelocarg:
	addi r6, r6, 0x4
	lwz r7, 0x0(r6)
	add r7, r7, r5
	stw r7, 0x0(r6)
	bdnz .Lrelocarg
	lwi r5, 0x80000034	# __OSArenaHi
	clrrwi r7, r4, 5
	stw r7, 0x0(r5)
	blr
.endfn __get_args

# Dolphin SDK (__start.c): all these buttons held on pad 3 reset the console.
.fn __check_pad3, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)
	lis r3, 0x8000
	lhz r0, 0x30e4(r3)	# buttons of pad 3
	andi. r0, r0, 0xeef
	cmpwi r0, 0xeef
	bne .Lnoreset
	li r3, 0x0
	li r4, 0x0
	li r5, 0x0
	bl OSResetSystem
.Lnoreset:
	lwz r0, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r0
	blr
.endfn __check_pad3

.fn __init_gqrs, local
	li r3, 0x0
	mtspr GQR0, r3
	mtspr GQR1, r3
	mtspr GQR2, r3
	mtspr GQR3, r3
	mtspr GQR4, r3
	mtspr GQR5, r3
	mtspr GQR6, r3
	mtspr GQR7, r3
	blr
.endfn __init_gqrs

# Only 4 bytes: the double includes the first word of the next constant.
.obj __zero, local
	.4byte 0x00000000
.endobj __zero

.obj __zeropair, local
	.4byte 0x00000000
	.4byte 0x00000000
.endobj __zeropair

.fn __init_fprs, local
	mfmsr r3
	ori r3, r3, 0x2000
	mtmsr r3
	mfspr r3, HID2
	extrwi. r3, r3, 1, 2
	beq .Lnopaired
	lwi r3, __zeropair
	psq_l f0, 0x0(r3), 0, qr0
	.irp n, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
	ps_mr f\n, f0
	.endr
.Lnopaired:
	lwi r3, __zero
	lfd f0, 0x0(r3)
	.irp n, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
	fmr f\n, f0
	.endr
	mtfsf 255, f0
	blr
.endfn __init_fprs

# Hook for the program: called before and after the arguments are at hand.
.fn __premain, global
	blr
.endfn __premain

.data
.balign 8

.obj waitmsg, local
	.string "Waiting for SN Debugger...\n"
.endobj waitmsg
.balign 32, 0

.obj versionmsg, local
	.string "<< libsn version %d >>\n"
.endobj versionmsg
	.4byte 0, 0

# The linker can tell the versions apart by the name
.obj __SN_Libsn_version_59, global
	.4byte 0
.endobj __SN_Libsn_version_59

.obj __SN_Libsn_version, global
	.4byte 59
.endobj __SN_Libsn_version

# Keeps tealeaf.s in the program
.obj LinkFiddle, local
	.4byte __mod2i
	.4byte 0
.endobj LinkFiddle
