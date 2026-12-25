# Adapted from emoose/re4 (src/lib/proview.c, CC0-1.0).
# SN Systems libsn: the link to the host through the SN-TDEV on EXI channel 2.
.include "macros.inc"
.include "libsn/snasm.inc"
.file "proview.s"

# EXI channel 2, offsets from 0xCC000000
.set EXI2_CSR, 0x6828
.set EXI2_MAR, 0x682C
.set EXI2_LENGTH, 0x6830
.set EXI2_CR, 0x6834
.set EXI2_DATA, 0x6838

# Fields of linkinfo
.set BLOCK_SHIFT, 0x0
.set BLOCK_SIZE, 0x4
.set BLOCK_MASK, 0x8
.set WORD_MASK, 0xC

.macro delay count
	li r3, \count
	mtctr r3
.Ldelay\@:
	bdnz .Ldelay\@
.endm

# Until the adapter is ready for the next command
.macro wait_ready
.Lidle\@:
	bl SNRead8
	cmpwi r3, 0x0
	beq .Lidle\@
.Lnotready\@:
	bl SNWiggleSelect
	bl SNRead8
	cmpwi r3, 0xff
	beq .Lnotready\@
	bl SNWiggleSelect
.endm

.text
.balign 4

# r3: receives the address of the pending flag, r4: called when the host sends something
.fn SNInitComm, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x10(r1)
	stw r31, 0x8(r1)
	stw r30, 0xc(r1)
	addi r31, r4, 0x0
	addi r30, r3, 0x0
	bl OSDisableInterrupts
	lwi r0, g_bPending
	lwi r4, g_pPending
	stw r0, 0x0(r4)
	stw r4, 0x0(r30)
	addi r30, r3, 0x0
	lwi r3, g_pfnCallback
	stw r31, 0x0(r3)
	lwi r3, 0x18000		# EXI2_EXI and EXI2_TC
	bl __OSMaskInterrupts
	li r0, 0x0
	lis r3, 0xcc00
	stw r0, EXI2_CSR(r3)
.Lretry:
	bl SNSelect
	wait_ready
	li r3, 0x0
	bl SNWrite8
	li r3, 0x0
	bl SNWrite8
	li r3, 0x4
	bl SNWrite8
	li r3, 0x80
	bl SNWrite8
	li r3, 0x0
	bl SNWrite8
	bl SNWiggleSelect
	wait_ready
	bl SNRead32
	mr r5, r3
	bl SNRead32
	mr r6, r3
	delay 15
	bl SNDeselect
	lwi r4, 0x534e444c	# "SNDL"
	subf r5, r4, r5
	cmpwi r5, 0x0
	bne .Lretry
	lwi r3, linkinfo
	stw r6, BLOCK_SHIFT(r3)
	li r5, 0x1
	slw r5, r5, r6
	stw r5, BLOCK_SIZE(r3)
	li r5, -0x1
	subfic r4, r6, 0x20
	srw r5, r5, r4
	clrrwi r4, r5, 2
	stw r5, BLOCK_MASK(r3)
	stw r4, WORD_MASK(r3)
	mr r3, r30
	bl OSRestoreInterrupts
	lwz r31, 0x8(r1)
	lwz r30, 0xc(r1)
	lwz r0, 0x14(r1)
	addi r1, r1, 0x10
	mtlr r0
	blr
.endfn SNInitComm

.fn SNInitInterrupts, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)
	lwi r3, 0x18000		# EXI2_EXI and EXI2_TC
	bl __OSMaskInterrupts
	li r3, 0x40		# PI_DEBUG
	bl __OSMaskInterrupts
	lwi r4, SNHandler
	li r3, 0x19
	bl __OSSetInterruptHandler
	li r3, 0x40		# PI_DEBUG
	bl __OSUnmaskInterrupts
	lwz r0, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r0
	blr
.endfn SNInitInterrupts

# Returns how many bytes the host has for us.
.fn SNQueryData, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)
	bl SNSelect
	wait_ready
	li r3, 0x1
	bl SNWrite8
	bl SNWiggleSelect
	wait_ready
	bl SNRead32
	mr r5, r3
	delay 15
	bl SNDeselect
	mr r3, r5
	lwz r0, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r0
	blr
.endfn SNQueryData

# r3: buffer, r4: length
.fn SNRead, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x18(r1)
	stw r31, 0x8(r1)
	stw r30, 0xc(r1)
	stw r29, 0x10(r1)
	stw r28, 0x14(r1)
	mr r31, r4
	mr r30, r3
	bl DCInvalidateRange
	bl SNSelect
	wait_ready
	li r3, 0x2
	bl SNWrite8
	lwi r3, linkinfo
	lwz r4, BLOCK_SHIFT(r3)
	srw r28, r31, r4
	cmpwi r28, 0x0
	bne .Lreadblock
	lwz r4, BLOCK_MASK(r3)
	and. r28, r31, r4
	beq .Lreaddone
	b .Lreadtail
.Lreadblock:
	bl SNWiggleSelect
	wait_ready
	lwi r5, linkinfo
	lwz r5, BLOCK_SIZE(r5)
	lis r29, 0xcc00
	stw r30, EXI2_MAR(r29)
	stw r5, EXI2_LENGTH(r29)
	li r3, 0x3
	stw r3, EXI2_CR(r29)
	bl SNSync
	add r30, r30, r5
	subi r28, r28, 0x1
	cmpwi r28, 0x0
	bne .Lreadblock
	lwi r5, linkinfo
	lwz r5, BLOCK_MASK(r5)
	and. r28, r31, r5
	beq .Lreaddone
.Lreadtail:
	bl SNWiggleSelect
	wait_ready
	lwi r5, linkinfo
	lwz r5, WORD_MASK(r5)
	and r29, r31, r5
	andi. r29, r29, 0xffe0
	beq .Lreadwords
	lis r28, 0xcc00
	stw r30, EXI2_MAR(r28)
	stw r29, EXI2_LENGTH(r28)
	li r3, 0x3
	stw r3, EXI2_CR(r28)
	add r30, r30, r29
	andi. r29, r29, 0x1f
	bl SNSync
.Lreadwords:
	andi. r28, r31, 0x1c
	beq .Lreadbytes
	li r29, 0x0
.Lreadword:
	bl SNRead32
	stwx r3, r30, r29
	addi r29, r29, 0x4
	cmpw r29, r28
	blt .Lreadword
	add r30, r30, r29
.Lreadbytes:
	andi. r28, r31, 0x3
	beq .Lreaddone
	li r29, 0x0
.Lreadbyte:
	bl SNRead8
	stbx r3, r30, r29
	addi r29, r29, 0x1
	cmpw r29, r28
	blt .Lreadbyte
.Lreaddone:
	delay 15
	bl SNDeselect
	li r3, 0x0
	lwz r31, 0x8(r1)
	lwz r30, 0xc(r1)
	lwz r29, 0x10(r1)
	lwz r28, 0x14(r1)
	lwz r0, 0x1c(r1)
	addi r1, r1, 0x18
	mtlr r0
	blr
.endfn SNRead

# r3: data, r4: length
.fn SNWrite, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x18(r1)
	stw r31, 0x8(r1)
	stw r30, 0xc(r1)
	stw r29, 0x10(r1)
	stw r28, 0x14(r1)
	mr r31, r4
	mr r30, r3
	bl DCFlushRange
	bl SNSelect
	wait_ready
	li r3, 0x3
	bl SNWrite8
	srwi r3, r31, 8
	bl SNWrite8
	mr r3, r31
	bl SNWrite8
	srwi r28, r31, 9
	cmpwi r28, 0x0
	bne .Lwriteblock
	andi. r28, r31, 0x1ff
	beq .Lwritedone
	b .Lwritetail
.Lwriteblock:
	bl SNWiggleSelect
	wait_ready
	lis r29, 0xcc00
	stw r30, EXI2_MAR(r29)
	li r5, 0x200
	stw r5, EXI2_LENGTH(r29)
	li r3, 0x7
	stw r3, EXI2_CR(r29)
	bl SNSync
	add r30, r30, r5
	subi r28, r28, 0x1
	cmpwi r28, 0x0
	bne .Lwriteblock
	andi. r28, r31, 0x1ff
	beq .Lwritedone
.Lwritetail:
	bl SNWiggleSelect
	wait_ready
	andi. r29, r31, 0x1e0
	beq .Lwritewords
	lis r28, 0xcc00
	stw r30, EXI2_MAR(r28)
	stw r29, EXI2_LENGTH(r28)
	li r3, 0x7
	stw r3, EXI2_CR(r28)
	add r30, r30, r29
	andi. r29, r29, 0x1f
	bl SNSync
.Lwritewords:
	andi. r28, r31, 0x1c
	beq .Lwritebytes
	li r29, 0x0
.Lwriteword:
	lwzx r3, r30, r29
	bl SNWrite32
	addi r29, r29, 0x4
	cmpw r29, r28
	blt .Lwriteword
	add r30, r30, r29
.Lwritebytes:
	andi. r28, r31, 0x3
	beq .Lwritedone
	li r29, 0x0
.Lwritebyte:
	lbzx r3, r30, r29
	bl SNWrite8
	addi r29, r29, 0x1
	cmpw r29, r28
	blt .Lwritebyte
.Lwritedone:
	delay 15
	bl SNDeselect
	li r3, 0x0
	lwz r31, 0x8(r1)
	lwz r30, 0xc(r1)
	lwz r29, 0x10(r1)
	lwz r28, 0x14(r1)
	lwz r0, 0x1c(r1)
	addi r1, r1, 0x18
	mtlr r0
	blr
.endfn SNWrite

.fn SNOpen, global
	blr
.endfn SNOpen

.fn SNClose, global
	blr
.endfn SNClose

.fn SNHandler, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)
	li r0, 0x1000
	lis r5, 0xcc00
	stw r0, 0x3000(r5)	# clear the debugger interrupt
	lwi r5, g_pfnCallback
	lwz r5, 0x0(r5)
	cmpwi r5, 0x0
	beq .Lnocallback
	mtlr r5
	lwi r5, g_bPending
	li r0, 0x1
	stb r0, 0x0(r5)
	blrl
.Lnocallback:
	lwz r0, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r0
	blr
.endfn SNHandler

.fn SNSelect, local
	lis r4, 0xcc00
	lwz r3, EXI2_CSR(r4)
	andi. r3, r3, 0x5
	ori r3, r3, 0xd0
	stw r3, EXI2_CSR(r4)
	blr
.endfn SNSelect

.fn SNDeselect, global
	lis r4, 0xcc00
	lwz r3, EXI2_CSR(r4)
	andi. r3, r3, 0x5
	stw r3, EXI2_CSR(r4)
	blr
.endfn SNDeselect

.fn SNWiggleSelect, global
	lis r4, 0xcc00
	lwz r5, EXI2_CSR(r4)
	andi. r5, r5, 0x5
	stw r5, EXI2_CSR(r4)
	delay 6
	ori r5, r5, 0xd0
	stw r5, EXI2_CSR(r4)
	blr
.endfn SNWiggleSelect

# Waits for the end of the transfer.
.fn SNSync, global
	lis r4, 0xcc00
.Lbusy:
	lwz r3, EXI2_CR(r4)
	clrlwi. r3, r3, 31
	bne .Lbusy
	blr
.endfn SNSync

.fn SNRead8, global
	mflr r4
	stw r4, 0x4(r1)
	stwu r1, -0x8(r1)
	lis r4, 0xcc00
	li r3, 0x0
	stw r3, EXI2_DATA(r4)
	li r3, 0x1
	stw r3, EXI2_CR(r4)
	bl SNSync
	lis r4, 0xcc00
	lwz r3, EXI2_DATA(r4)
	srwi r3, r3, 24
	lwz r4, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r4
	blr
.endfn SNRead8

.fn SNWrite8, global
	mflr r4
	stw r4, 0x4(r1)
	stwu r1, -0x8(r1)
	slwi r3, r3, 24
	lis r4, 0xcc00
	stw r3, EXI2_DATA(r4)
	li r3, 0x5
	stw r3, EXI2_CR(r4)
	bl SNSync
	lwz r4, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r4
	blr
.endfn SNWrite8

.fn SNRead32, global
	mflr r4
	stw r4, 0x4(r1)
	stwu r1, -0x8(r1)
	lis r4, 0xcc00
	li r3, 0x0
	stw r3, EXI2_DATA(r4)
	li r3, 0x31
	stw r3, EXI2_CR(r4)
	bl SNSync
	lis r4, 0xcc00
	lwz r3, EXI2_DATA(r4)
	lwz r4, 0xc(r1)
	addi r1, r1, 0x8
	mtlr r4
	blr
.endfn SNRead32

.fn SNWrite32, global
	mflr r4
	stw r4, 0x4(r1)
	stwu r1, -0x8(r1)
	lis r4, 0xcc00
	stw r3, EXI2_DATA(r4)
	li r3, 0x35
	stw r3, EXI2_CR(r4)
	bl SNSync
	addi r1, r1, 0x8
	lwz r4, 0x4(r1)
	mtlr r4
	blr
.endfn SNWrite32

# FSasync.c moves the blocks of a file with these: _init once, then _next for each block (r3: buffer, r4: length).
.fn SNDVDRead_init, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	bl SNSelect
	wait_ready
	li r3, 0x2
	bl SNWrite8
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn SNDVDRead_init

.fn SNDVDReadAsync_next, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r4
	mr r30, r3
	bl SNWiggleSelect
	wait_ready
	lis r29, 0xcc00
	stw r30, EXI2_MAR(r29)
	stw r31, EXI2_LENGTH(r29)
	li r3, 0x3
	stw r3, EXI2_CR(r29)
	lwz r3, EXI2_CSR(r29)
	ori r3, r3, 0xc
	stw r3, EXI2_CSR(r29)
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn SNDVDReadAsync_next

.fn SNDVDReadSync_next, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r4
	mr r30, r3
	bl SNWiggleSelect
	wait_ready
	lis r29, 0xcc00
	stw r30, EXI2_MAR(r29)
	stw r31, EXI2_LENGTH(r29)
	li r3, 0x3
	stw r3, EXI2_CR(r29)
	bl SNSync
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn SNDVDReadSync_next

.fn SNDVDWrite_init, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r3
	bl SNSelect
	wait_ready
	li r3, 0x3
	bl SNWrite8
	srwi r3, r31, 8
	bl SNWrite8
	mr r3, r31
	bl SNWrite8
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn SNDVDWrite_init

.fn SNDVDWriteAsync_next, local
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r4
	mr r30, r3
	bl SNWiggleSelect
	wait_ready
	lis r29, 0xcc00
	stw r30, EXI2_MAR(r29)
	stw r31, EXI2_LENGTH(r29)
	li r3, 0x7
	stw r3, EXI2_CR(r29)
	lwz r3, EXI2_CSR(r29)
	ori r3, r3, 0xc
	stw r3, EXI2_CSR(r29)
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn SNDVDWriteAsync_next

.fn SNDVDWriteSync_next, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r4
	mr r30, r3
	bl SNWiggleSelect
	wait_ready
	lis r29, 0xcc00
	stw r30, EXI2_MAR(r29)
	stw r31, EXI2_LENGTH(r29)
	li r3, 0x7
	stw r3, EXI2_CR(r29)
	bl SNSync
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn SNDVDWriteSync_next

.fn SNDVDWriteNoDMA_next, global
	mflr r0
	stwu r1, -0x18(r1)
	stw r0, 0x1c(r1)
	stmw r28, 0x8(r1)
	mr r31, r4
	mr r30, r3
	bl SNWiggleSelect
	wait_ready
	andi. r28, r31, 0x1c
	beq .Lheaderbytes
	li r29, 0x0
.Lheaderword:
	lwzx r3, r30, r29
	bl SNWrite32
	addi r29, r29, 0x4
	cmpw r29, r28
	blt .Lheaderword
	add r30, r30, r29
.Lheaderbytes:
	andi. r28, r31, 0x3
	beq .Lheaderdone
	li r29, 0x0
.Lheaderbyte:
	lbzx r3, r30, r29
	bl SNWrite8
	addi r29, r29, 0x1
	cmpw r29, r28
	blt .Lheaderbyte
.Lheaderdone:
	delay 15
	bl SNDeselect
	lwz r0, 0x1c(r1)
	mtlr r0
	lmw r28, 0x8(r1)
	addi r1, r1, 0x18
	blr
.endfn SNDVDWriteNoDMA_next

.data
.balign 32

.obj g_pfnCallback, local
	.4byte 0
.endobj g_pfnCallback

.obj g_pPending, local
	.4byte 0
.endobj g_pPending

.obj g_bPending, local
	.byte 0
.endobj g_bPending
.balign 8

.bss
.balign 32

# How the host splits a transfer into blocks
.obj linkinfo, local
	.skip 0x10
.endobj linkinfo
