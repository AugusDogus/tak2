# Adapted from emoose/re4 (src/lib/ppcdown.c, CC0-1.0); label names from the CrashWOC and NFSMW symbol tables.
# SN Systems libsn: the debugger stub.
.include "macros.inc"
.include "libsn/snasm.inc"
.file "ppcdown.s"

.set MSR_SE, 0x400
.set MSR_BE, 0x200
.set MI_PROT, 0x4010           # memory interface, offset from 0xCC000000

# OSContext
.set OSCTX_FPR, 0x90
.set OSCTX_FPSCR, 0x190
.set OSCTX_SRR0, 0x198
.set OSCTX_SRR1, 0x19C
.set OSCTX_STATE, 0x1A2
.set OSCTX_PS, 0x1C8

# Low memory where ExHook saves registers
.set EXC_VECTOR, 0xDE8
.set EXC_LR, 0xDEC
.set EXC_SRR1, 0xDF0
.set EXC_SRR0, 0xDF4
.set EXC_R31, 0xDF8

# Offset in ExHook2 of its branch to NOA_ProgramExc
.set NOA_BRANCH, 0x5C

# Names of time base registers when read as special purpose registers
.set TBL_WRITE, 284
.set TBU_WRITE, 285

.macro save_spr name
	mfspr r5, \name
	stw r5, CTX_\name(r31)
.endm

.macro load_spr name
	lwz r5, CTX_\name(r31)
	mtspr \name, r5
.endm

.macro save_gprs
	.irp n, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30
	stw r\n, CTX_GPR + \n * 8(r31)
	.endr
.endm

# Loads or stores all floating point registers
.macro fprs op, base, offset
	.irp n, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
	\op f\n, \offset + \n * 8(\base)
	.endr
.endm

.macro paired op, base, offset
	.irp n, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
	\op f\n, \offset + \n * 8(\base), 0, qr0
	.endr
.endm

.text
.balign 16

# Copies r5 bytes from r4 to r3 and returns 1. An access to a bad address ends up in SNMemCpyFault.
.fn SNMemCpy, local
	li r6, 0x1
	stw r6, WK_COPYING(r31)
	andi. r6, r3, 0x3
	bne .Lbytecpy
	andi. r6, r4, 0x3
	bne .Lbytecpy
	andi. r6, r5, 0x3
	bne .Lbytecpy
	subi r3, r3, 0x4
	subi r4, r4, 0x4
	add r5, r5, r4
.Lmclp:
	lwzu r6, 0x4(r4)
	stwu r6, 0x4(r3)
	cmplw r4, r5
	blt .Lmclp
	li r6, 0x0
	stw r6, WK_COPYING(r31)
	li r3, 0x1
	blr
.Lbytecpy:
	subi r3, r3, 0x1
	subi r4, r4, 0x1
	add r5, r5, r4
.Lbclp:
	lbzu r6, 0x1(r4)
	stbu r6, 0x1(r3)
	cmplw r4, r5
	blt .Lbclp
	li r6, 0x0
	stw r6, WK_COPYING(r31)
	li r3, 0x1
	blr
.endfn SNMemCpy

# DSIentry returns here when SNMemCpy faulted: SNMemCpy returns 0.
.fn SNMemCpyFault, local
	li r6, 0x0
	stw r6, WK_COPYING(r31)
	li r3, 0x0
	blr
.endfn SNMemCpyFault

# Called for an interrupt from the host, with the OSContext of the interrupted program in r4. Continues a running
# file transfer, or makes the program trap into the stub after its next instruction.
.fn DBcallback, local
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x10(r1)
	stw r31, 0x8(r1)
	stw r4, 0xc(r1)
	lwi r6, indebugger
	lwz r5, 0x0(r6)
	cmpwi r5, 0x0
	bne .Ldbret
	lwi r3, g_nRWasyncPhase
	lwz r3, 0x0(r3)
	cmpwi r3, 0x0
	beq .Lnoasync
	bl PCrwAsyncNextPh
	b .Ldbret
.Lnoasync:
	lwi r31, snWork
	lwz r3, WK_LINK(r31)
	cmpwi r3, 0x2
	beq .Lstop
	cmpwi r3, 0x3
	beq .Lstop
	call_comms COMMS_QUERY
	cmpwi r3, 0x0
	beq .Ldbret
.Lstop:
	lwz r4, 0xc(r1)
	lwz r5, OSCTX_SRR1(r4)
	ori r5, r5, MSR_SE
	stw r5, OSCTX_SRR1(r4)
	li r5, 0x1
	stw r5, WK_STOPPED(r31)
	lwz r10, OSCTX_SRR0(r4)
	# Not inside OSDisableInterrupts, which would return with interrupts on
	lwi r7, OSDisableInterrupts
	cmplw r10, r7
	blt .LnotinRAS
	lwi r8, OSDisableInterrupts+0xC
	cmplw r10, r8
	bgt .LnotinRAS
	stw r7, OSCTX_SRR0(r4)
	mr r10, r7
.LnotinRAS:
	# If the next instruction is an mfmsr, excommon has to remove the trace bit from its result
	lwz r7, 0x0(r10)
	rlwinm r9, r7, 0, 11, 5
	lwi r8, 0x7c0000a6	# mfmsr r0
	cmpw r9, r8
	bne .Ldbret
	rlwinm r7, r7, 14, 24, 28
	stw r7, WK_MFMSR_GPR(r31)
	stw r10, WK_MFMSR_ADDR(r31)
.Ldbret:
	lwz r31, 0x8(r1)
	lwz r0, 0x14(r1)
	addi r1, r1, 0x10
	mtlr r0
	blr
.endfn DBcallback

.fn EnableMetroTRKInterrupts, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x10(r1)
	stw r31, 0x8(r1)
	lwi r31, snWork
	li r5, 0x0
	stw r5, WK_STOPPED(r31)
	call_comms COMMS_INIT_INTERRUPTS
	mr r4, r3
	lwi r3, intmodemsg
	bl OSReport
	lwz r3, WK_LINK(r31)
	cmpwi r3, 0x4
	bne .Lnotviewer
	bl SNInitEXI2TCHandler
	bl SNDVDEmuInitDSIHandler
.Lnotviewer:
	lwz r31, 0x8(r1)
	addi r1, r1, 0x10
	lwz r0, 0x4(r1)
	mtlr r0
	blr
.endfn EnableMetroTRKInterrupts

# r3: kind of host link. Installs the link, the exception vectors and the traps behind PC*, returns 1 for an unknown link.
.fn SNDebugInit, global
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x10(r1)
	stw r31, 0x8(r1)
	lwi r31, snWork
	stw r3, WK_LINK(r31)
	li r5, 0x0
	stw r5, WK_IS_TDEV(r31)
	lwi r4, amcjmp
	cmpwi r3, 0x2
	beq .Ljinit
	lwi r4, ddhjmp
	cmpwi r3, 0x3
	beq .Ljinit
	lwi r4, gdevjmp
	cmpwi r3, 0x4
	bne .Lbadtype
	li r5, 0x1
	stw r5, WK_IS_TDEV(r31)
	# WriteUARTN becomes trap 3, InitializeUART returns 0
	lwi r3, WriteUARTN
	li r5, 0x3
	stw r5, 0x0(r3)
	lwi r5, 0x4e800020	# blr
	stw r5, 0x4(r3)
	lwi r3, InitializeUART
	lis r5, 0x3860		# li r3, 0
	stw r5, 0x0(r3)
	lwi r5, 0x4e800020	# blr
	stw r5, 0x4(r3)
	lwi r3, 0x800000f4
	lwz r3, 0x0(r3)
	subi r3, r3, 0x4
	lwz r3, 0x0(r3)
	bl SNDVDEmuInit
	b .Ljinit
.Lbadtype:
	li r3, 0x1
	addi r1, r1, 0x10
	lwz r0, 0x4(r1)
	mtlr r0
	blr
.Ljinit:
	addi r3, r31, COMMS_INIT
	li r5, COMMS_CLOSE + 4 - COMMS_INIT
	bl SNMemCpy
	li r5, 0x0
	stw r5, WK_STOPPED(r31)
	addi r3, r31, WK_PENDING
	stw r5, 0x0(r3)
	lwi r4, DBcallback
	call_comms COMMS_INIT
	call_comms COMMS_OPEN
	lwi r3, 0x41040		# vectors 0x700, 0xD00 and 0x1300
	li r4, 0x1440		# the OS's numbers for them: 6, 10 and 12
	lwi r5, SN_DSI
	lwz r5, 0x0(r5)
	cmpwi r5, 0x0
	beq .Lnodsi
	ori r3, r3, 0x4
	ori r4, r4, 0x4
.Lnodsi:
	lwi r5, SN_ISI
	lwz r5, 0x0(r5)
	cmpwi r5, 0x0
	beq .Lnoisi
	ori r3, r3, 0x8
	ori r4, r4, 0x8
.Lnoisi:
	lwi r5, SN_ALIGNMENT
	lwz r5, 0x0(r5)
	cmpwi r5, 0x0
	beq .Lnoalign
	ori r3, r3, 0x20
	ori r4, r4, 0x20
.Lnoalign:
	bl hookvecs
	li r3, 0x0
	stw r3, WK_688(r31)
	stw r3, WK_68C(r31)
	stw r3, WK_690(r31)
	# Turn the endless loop of PPCHalt into trap 1, if it is the one we know
	lwi r5, PPCHalt
	lwi r3, PPCHaltData
.Lnextlong:
	lwz r4, 0x0(r3)
	cmpwi r4, -0x1
	beq .Lpatchppchalt
	lwz r6, 0x0(r5)
	cmplw r6, r4
	bne .Lppchaltdone
	addi r3, r3, 0x4
	addi r5, r5, 0x4
	b .Lnextlong
.Lpatchppchalt:
	lwi r3, PPCHalt
	li r31, 0x1
	stw r31, 0xc(r3)
.Lppchaltdone:
	bl snInitFileserver
	lwi r3, WriteUARTN
	li r4, 0x100
	bl DCFlushRange
	lwi r3, InitializeUART
	li r4, 0x100
	bl DCFlushRange
	lwi r3, PCinit
	li r4, 0x100
	bl DCFlushRange
	lwi r3, PPCHalt
	li r4, 0x100
	bl DCFlushRange
	lwi r3, WriteUARTN
	li r4, 0x100
	bl ICInvalidateRange
	lwi r3, InitializeUART
	li r4, 0x100
	bl ICInvalidateRange
	lwi r3, PCinit
	li r4, 0x100
	bl ICInvalidateRange
	lwi r3, PPCHalt
	li r4, 0x100
	bl ICInvalidateRange
	lwz r31, 0x8(r1)
	addi r1, r1, 0x10
	lwz r0, 0x4(r1)
	mtlr r0
	blr
.endfn SNDebugInit

.fn SNDebugBoot, global
	lwi r3, snWork
	li r4, 0x1
	stw r4, 0x6d4(r3)
	blr
.endfn SNDebugBoot

# Reads and runs commands from the host until one of them continues the program.
.fn comms, local
	li r3, 0x0
	stw r3, WK_BYTES_LEFT(r31)
.Lwait1:
	call_comms COMMS_QUERY
	cmpwi r3, 0x0
	beq .Lwait1
	stw r3, WK_BYTES_LEFT(r31)
	cmplwi r3, 0x8008
	ble .Lsk1
	lwi r3, 0x8008
.Lsk1:
	mr r4, r3
	stw r4, WK_BYTES_READ(r31)
	addi r3, r31, PKT_CMD
	call_comms COMMS_READ
	cmpwi r3, 0x0
	beq .Lsker
	lwi r3, cmderrstr
	lwz r4, WK_IS_TDEV(r31)
	cmpwi r4, 0x0
	bne .Lreaderrtty
	bl OSReport
	b .Ldun
.Lreaderrtty:
	bl proviewtty
	b .Ldun
.Lsker:
	lwz r3, WK_BYTES_LEFT(r31)
	lwz r4, WK_BYTES_READ(r31)
	subf r3, r4, r3
	stw r3, WK_BYTES_LEFT(r31)
	lbz r3, PKT_CMD(r31)
	cmplwi r3, 0x14
	blt .Lcmdok
	lwi r3, cmderrstr2
	lwz r4, WK_IS_TDEV(r31)
	cmpwi r4, 0x0
	bne .Lbadcmdtty
	bl OSReport
	b .Ldun
.Lbadcmdtty:
	bl proviewtty
	b .Ldun
.Lcmdok:
	lwi r4, bConnected
	li r5, 0x1
	stw r5, 0x0(r4)
	slwi r3, r3, 2
	lwi r4, cmdtab
	lwzx r5, r3, r4
	mtlr r5
	blrl
.Ldun:
	lwz r5, WK_STOPPED(r31)
	cmpwi r5, 0x0
	beq comms
	b cmdGo
.endfn comms

# Commands come here when their answer could not be sent; r30 is their return address.
.fn commserr, local
	lwi r3, commserror
	lwz r4, WK_IS_TDEV(r31)
	cmpwi r4, 0x0
	bne .Lcommserrtty
	bl OSReport
	b .Lcommserrdone
.Lcommserrtty:
	bl proviewtty
.Lcommserrdone:
	mtlr r30
	blr
.endfn commserr

.fn cmdNop, global
	blr
.endfn cmdNop

.fn cmdStop, local
	mflr r30
	addi r3, r31, PKT_CMD
	li r4, 0x8
	call_comms COMMS_WRITE
	lwi r3, exception_notification_packet
	li r4, 0x8
	call_comms COMMS_WRITE
	li r5, 0x0
	stw r5, WK_STOPPED(r31)
	mtlr r30
	blr
.endfn cmdStop

# The address in the packet is an offset into the work area.
.fn cmdRecvRegs, local
	mflr r30
	li r6, PKT_ADDRESS
	lwbrx r3, r6, r31
	addi r4, r31, 0x0
	add r3, r3, r4
	addi r4, r31, PKT_DATA
	li r6, PKT_LENGTH
	lhbrx r5, r6, r31
	bl SNMemCpy
	addi r3, r31, PKT_CMD
	li r4, 0x8
	call_comms COMMS_WRITE
	mtlr r30
	blr
.endfn cmdRecvRegs

.fn cmdSendRegs, local
	mflr r30
	li r6, PKT_ADDRESS
	lwbrx r4, r6, r31
	addi r5, r31, 0x0
	add r4, r4, r5
	addi r3, r31, PKT_DATA
	li r6, PKT_LENGTH
	lhbrx r5, r6, r31
	mr r29, r5
	bl SNMemCpy
	addi r3, r31, PKT_CMD
	mr r4, r29
	addi r4, r4, 0x8
	call_comms COMMS_WRITE
	cmpwi r3, 0x0
	bne commserr
	mtlr r30
	blr
.endfn cmdSendRegs

.fn cmdRecvMem, global
	mflr r30
	li r6, PKT_ADDRESS
	lwbrx r3, r6, r31
	addi r4, r31, PKT_DATA
	li r6, PKT_LENGTH
	lhbrx r5, r6, r31
	lwz r7, CTX_HID2(r31)
	andis. r7, r7, 0x1000
	bne .Lnormalrecv
	lis r7, 0xe000
	cmplw r4, r7
	blt .Lnormalrecv
	ori r7, r7, 0x3fff
	cmplw r4, r7
	bgt .Lnormalrecv
	li r6, PKT_LENGTH
	li r4, 0x0
	sthbrx r4, r6, r31
	addi r3, r31, PKT_CMD
	li r4, 0x8
	b .Lnorecv
.Lnormalrecv:
	mr r28, r3
	mr r29, r5
	bl SNMemCpy
	cmplwi r3, 0x1
	beq .Lreceived
.Lreceived:
	mr r3, r28
	mr r4, r29
	bl DCFlushRange
	mr r3, r28
	mr r4, r29
	bl ICInvalidateRange
	addi r3, r31, PKT_CMD
.Lnorecv:
	li r4, 0x8
	call_comms COMMS_WRITE
	mtlr r30
	blr
.endfn cmdRecvMem

.fn cmdSendMem, global
	mflr r30
	li r6, PKT_LENGTH
	lwi r3, 0x8000
	lhbrx r5, r6, r31
	cmplw r5, r3
	ble .Lnot2big
	mr r5, r3
	stwbrx r5, r6, r31
.Lnot2big:
	mr r29, r5
	addi r3, r31, PKT_DATA
	li r6, PKT_ADDRESS
	lwbrx r4, r6, r31
	lwz r7, CTX_HID2(r31)
	andis. r7, r7, 0x1000
	bne .Lcachelocked
	lis r7, 0xe000
	cmplw r4, r7
	blt .Lnormalcopy
	ori r7, r7, 0x3fff
	cmplw r4, r7
	bgt .Lnormalcopy
	li r6, PKT_LENGTH
	li r4, 0x0
	sthbrx r4, r6, r31
	addi r3, r31, PKT_CMD
	li r4, 0x8
	b .Lnocopy
.Lnormalcopy:
	bl SNMemCpy
	cmplwi r3, 0x1
	beq .Lnoclear
	addi r6, r31, PKT_DATA
	mr r3, r29
	li r5, 0xaa
.Lfillbad:
	subi r3, r3, 0x1
	stbx r5, r3, r6
	cmpwi r3, 0x0
	bgt .Lfillbad
	b .Lnoclear
.Lcachelocked:
	mr r28, r4
	bl SNMemCpy
	lis r7, 0xe000
	cmplw r4, r7
	blt .Lclearcache
	ori r7, r7, 0x3fff
	cmplw r4, r7
	ble .Lnoclear
.Lclearcache:
	mr r3, r28
	mr r4, r29
	bl DCFlushRange
.Lnoclear:
	addi r3, r31, PKT_CMD
	mr r4, r29
	addi r4, r4, 0x8
.Lnocopy:
	call_comms COMMS_WRITE
	cmpwi r3, 0x0
	bne commserr
	mtlr r30
	blr
.endfn cmdSendMem

.fn cmdSendStatus, local
	mflr r30
	lwz r3, WK_STOPPED(r31)
	stw r3, PKT_DATA(r31)
	lwz r5, WK_BOOTED(r31)
	li r6, PKT_ADDRESS
	stwbrx r5, r6, r31
	li r4, 0x4
	li r6, PKT_LENGTH
	sthbrx r4, r6, r31
	addi r3, r31, PKT_CMD
	addi r4, r4, 0x8
	call_comms COMMS_WRITE
	cmpwi r3, 0x0
	bne commserr
	mtlr r30
	blr
.endfn cmdSendStatus

# Sends address, id, name offset and name size of up to 64 loaded modules (OSModuleInfo).
.fn cmdGetModuleList, local
	mflr r30
	li r4, 0x0
	addi r5, r31, PKT_DATA + 4
	lis r6, 0x8000
	lwz r6, 0x30c8(r6)	# __OSModuleInfoList.head
	cmpwi r6, 0x0
	beq .Lalldone
	li r7, 0x0
	li r8, 0x4
	li r9, 0x8
	li r10, 0xc
.Lbuildlist:
	addi r4, r4, 0x1
	stwbrx r6, r7, r5
	lwz r3, 0x0(r6)
	stwbrx r3, r8, r5
	lwz r3, 0x14(r6)
	stwbrx r3, r9, r5
	lwz r3, 0x18(r6)
	stwbrx r3, r10, r5
	addi r5, r5, 0x10
	cmpwi r4, 0x40
	beq .Lalldone
	lwz r6, 0x4(r6)
	cmpwi r6, 0x0
	bne .Lbuildlist
.Lalldone:
	addi r3, r31, PKT_DATA
	li r6, 0x0
	stwbrx r4, r6, r3
	li r6, PKT_LENGTH
	subf r4, r3, r5
	stwbrx r4, r6, r31
	addi r4, r4, 0x8
	addi r3, r31, PKT_CMD
	call_comms COMMS_WRITE
	cmpwi r3, 0x0
	bne commserr
	mtlr r30
	blr
.endfn cmdGetModuleList

# Sends up to 64 threads (OSThread), each with the threads that wait to join it and the mutexes it owns.
.fn cmdGetOSData, local
	mflr r30
	li r4, 0x0
	addi r5, r31, PKT_DATA + 4
	lis r6, 0x8000
	lwz r6, 0xdc(r6)	# __OSActiveThreadQueue.head
	cmpwi r6, 0x0
	beq .Lallthreadsdone
	li r7, 0x0
	li r8, 0x4
	li r9, 0x8
	li r10, 0xc
	li r11, 0x10
	li r12, 0x14
	li r14, 0x18
	li r15, 0x1c
	li r16, 0x20
.Lbuildthreadlist:
	addi r4, r4, 0x1
	stwbrx r6, r7, r5
	lwz r3, 0x2c8(r6)
	stwbrx r3, r8, r5
	lwz r3, 0x2cc(r6)
	stwbrx r3, r9, r5
	lwz r3, 0x2d0(r6)
	stwbrx r3, r10, r5
	lwz r3, 0x2d4(r6)
	stwbrx r3, r11, r5
	lwz r3, 0x2d8(r6)
	stwbrx r3, r12, r5
	lwz r3, 0x2f0(r6)
	stwbrx r3, r14, r5
	li r18, 0x0
	lwz r3, 0x2e8(r6)
	addi r17, r5, 0x24
.Lnextjoin:
	cmpwi r3, 0x0
	beq .Ldonejoin
	stwbrx r3, r18, r17
	addi r18, r18, 0x4
	lwz r3, 0x2e0(r3)
	b .Lnextjoin
.Ldonejoin:
	add r17, r17, r18
	srwi r18, r18, 2
	stwbrx r18, r15, r5
	li r18, 0x0
	lwz r3, 0x2f4(r6)
.Lnextmutex:
	cmpwi r3, 0x0
	beq .Ldonemutex
	stwbrx r3, r18, r17
	addi r18, r18, 0x4
	lwz r3, 0x10(r3)
	b .Lnextmutex
.Ldonemutex:
	add r17, r17, r18
	srwi r18, r18, 2
	stwbrx r18, r16, r5
	mr r5, r17
	cmpwi r4, 0x40
	beq .Lallthreadsdone
	lwz r6, 0x2fc(r6)
	cmpwi r6, 0x0
	bne .Lbuildthreadlist
.Lallthreadsdone:
	addi r3, r31, PKT_DATA
	li r6, 0x0
	stwbrx r4, r6, r3
	li r6, PKT_LENGTH
	subf r4, r3, r5
	sthbrx r4, r6, r31
	addi r4, r4, 0x8
	addi r3, r31, PKT_CMD
	call_comms COMMS_WRITE
	cmpwi r3, 0x0
	bne commserr
	mtlr r30
	blr
.endfn cmdGetOSData

# Resets the console through the processor interface.
.fn cmdReset, global
	lis r5, 0xcc00
	li r3, 0x4cc8
	li r4, 0x3
	stw r4, 0x3024(r5)
	stw r3, 0x3024(r5)
	nop
	b cmdReset
.endfn cmdReset

.fn cmdHostDisconnect, local
	lwi r4, bConnected
	li r5, 0x0
	stw r5, 0x0(r4)
	blr
.endfn cmdHostDisconnect

# Meant for the tuner to extend; this one ignores the packet.
.fn cmdTuner, local
	mflr r30
	lbz r3, PKT_ADDRESS + 3(r31)
	lwi r4, 0x704
	lhbrx r4, r4, r31
	lwz r5, PKT_DATA(r31)
	cmplwi r3, 0xff
	beq tunerprotocol

.sym tunerprotocol, global
	mtlr r30
	blr
.endfn cmdTuner

# Sets the condition flags from the drive's error and transfer complete interrupts.
.fn dvdGetInterrupts, local
	lwi r3, 0xcc006000	# disc interface
	lwz r4, 0x0(r3)
	andi. r4, r4, 0x14
	li r4, 0x0
	blr
.endfn dvdGetInterrupts

.fn dvdWaitInterrupt, local
	lwz r4, 0x0(r3)
	andi. r4, r4, 0x14
	beq dvdWaitInterrupt
	stw r4, 0x0(r3)
	blr
.endfn dvdWaitInterrupt

# Sends the memory size, the console type and the answer of the disc drive to an inquiry.
.fn cmdGetConsoleInfo, local
	mflr r30
	bl dvdGetInterrupts
	bne .Lnoinquiry
	lwi r3, dvdInquiry
	li r4, 0x20
	bl DCInvalidateRange
	lwi r3, 0xcc006000	# disc interface
	li r4, 0x14
	stw r4, 0x0(r3)
	lis r4, 0x1200
	stw r4, 0x8(r3)
	li r4, 0x0
	stw r4, 0xc(r3)
	stw r4, 0x10(r3)
	lwi r4, dvdInquiry
	stw r4, 0x14(r3)
	li r4, 0x20
	stw r4, 0x18(r3)
	li r4, 0x3
	stw r4, 0x1c(r3)
	bl dvdWaitInterrupt
.Lnoinquiry:
	addi r3, r31, PKT_DATA
	stw r4, 0x0(r3)
	lwi r4, 0x80000024
	lwzu r5, 0x4(r4)
	stwu r5, 0x4(r3)
	lwzu r5, 0x4(r4)
	stwu r5, 0x4(r3)
	addi r3, r3, 0x4
	lwi r4, dvdInquiry
	li r5, 0x20
	bl SNMemCpy
	li r4, 0x2c
	li r5, PKT_LENGTH
	sthbrx r4, r5, r31
	addi r3, r31, PKT_CMD
	addi r4, r4, 0x8
	call_comms COMMS_WRITE
	cmpwi r3, 0x0
	bne commserr
	mtlr r30
	blr
.endfn cmdGetConsoleInfo

.fn cmdDVDEmuControl, local
	mflr r30
	lbz r3, PKT_SUB(r31)
	bl SNDVDEmuControl
	sth r3, PKT_DATA(r31)
	clrrwi. r3, r3, 31
	beq .Lkeepdabr
	mfspr r4, DABR
	stw r4, CTX_DABR(r31)
	li r3, 0x0
	mtspr DABR, r3
.Lkeepdabr:
	li r4, 0x2
	li r5, PKT_LENGTH
	sthbrx r4, r5, r31
	addi r3, r31, PKT_CMD
	addi r4, r4, 0x8
	call_comms COMMS_WRITE
	cmpwi r3, 0x0
	bne commserr
	mtlr r30
	blr
.endfn cmdDVDEmuControl

# Turns off all interrupts and the display, then continues at the address in the packet.
.fn cmdJump, local
	li r6, PKT_ADDRESS
	lwbrx r3, r6, r31
	stw r3, CTX_SRR0(r31)
	mfmsr r3
	rlwinm r3, r3, 0, 17, 15
	mtmsr r3
	lis r5, 0xcc00
	li r4, 0x0
	stw r4, 0x3004(r5)	# PI interrupt mask
	li r4, 0x0
	lis r3, 0xcc00
	sth r4, 0x2002(r3)	# VI display configuration
	# fall through
.endfn cmdJump

# Restores the program's registers and continues it.
.fn cmdGo, global
	lwz r4, WK_LINK(r31)
	cmpwi r4, 0x3
	bne .Lnoack
	lis r5, 0xcc00
	li r4, 0x1000
	stw r4, 0x3000(r5)	# clear the debugger interrupt
.Lnoack:
	li r5, 0x0
	stw r5, WK_STOPPED(r31)
	bl restorespr
	bl restorefp
	lwz r5, CTX_CR(r31)
	mtcrf 255, r5
	lwz r5, CTX_LR(r31)
	mtlr r5
	lwz r5, WK_MEMPROT(r31)
	lis r4, 0xcc00
	sth r5, MI_PROT(r4)
	lwi r5, indebugger
	li r4, 0x0
	stw r4, 0x0(r5)
	.irp n, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5
	lwz r\n, CTX_GPR + \n * 8(r31)
	.endr
	lwz r4, CTX_GPR + 4 * 8(r31)
	lwz r2, CTX_GPR + 2 * 8(r31)
	lwz r3, CTX_GPR + 3 * 8(r31)
	lwz r1, CTX_GPR + 1 * 8(r31)
	lwz r0, CTX_GPR + 0 * 8(r31)
	lwz r31, CTX_GPR + 31 * 8(r31)
	rfi
.endfn cmdGo

# Trap 3, from the patched WriteUARTN(r3 text, r4 length). Single characters are collected into packets of 16.
.fn ttywrite, local
	lwz r5, CTX_GPR + 4 * 8(r31)
	cmpwi r5, 0x0
	beq .Lwritten
	lwi r3, SN_BUFFERED_TTY
	lwz r3, 0x0(r3)
	cmpwi r3, 0x0
	beq .Lflushfirst
	cmpwi r5, 0x1
	bne .Lflushfirst
	lwz r3, CTX_GPR + 3 * 8(r31)
	lbz r3, 0x0(r3)
	cmpwi r3, 0xa
	beq .Lflushfirst
	cmpwi r3, 0xd
	beq .Lflushfirst
	lbz r5, WK_TTY_COUNT(r31)
	add r4, r5, r31
	stb r3, WK_TTY_BUFFER(r4)
	addi r5, r5, 0x1
	stb r5, WK_TTY_COUNT(r31)
	cmpwi r5, 0x10
	bne .Lwritten
	addi r4, r31, WK_TTY_BUFFER
	bl proviewttyn
	li r5, 0x0
	stb r5, WK_TTY_COUNT(r31)
	b .Lwritten
.Lflushfirst:
	lbz r5, WK_TTY_COUNT(r31)
	cmpwi r5, 0x0
	beq .Lwritethrough
	addi r4, r31, WK_TTY_BUFFER
	bl proviewttyn
	li r5, 0x0
	stb r5, WK_TTY_COUNT(r31)
.Lwritethrough:
	lwz r4, CTX_GPR + 3 * 8(r31)
	lwz r5, CTX_GPR + 4 * 8(r31)
	bl proviewttyn
.Lwritten:
	lwz r3, CTX_SRR0(r31)
	addi r3, r3, 0x4
	stw r3, CTX_SRR0(r31)
	li r3, 0x0
	stw r3, CTX_GPR + 3 * 8(r31)
	b cmdGo
.endfn ttywrite

# Trap 4.
.fn ttyflush, local
	lbz r5, WK_TTY_COUNT(r31)
	cmpwi r5, 0x0
	beq .Lflushed
	addi r4, r31, WK_TTY_BUFFER
	bl proviewttyn
	li r5, 0x0
	stb r5, WK_TTY_COUNT(r31)
.Lflushed:
	lwz r3, CTX_SRR0(r31)
	addi r3, r3, 0x4
	stw r3, CTX_SRR0(r31)
	b cmdGo
.endfn ttyflush

# Shows the string r3 on the host.
.fn proviewtty, global
	mr r5, r3
	lbz r0, 0x0(r5)
	cmpwi r0, 0x0
	beq .Lgotlen
.Lstrlen:
	lbzu r0, 0x1(r5)
	cmpwi r0, 0x0
	bne .Lstrlen
.Lgotlen:
	subf r5, r3, r5
	mr r4, r3

# The same for r5 characters at r4.
.sym proviewttyn, local
	addi r3, r31, PKT_DATA
	mr r28, r5
	mflr r29
	bl SNMemCpy
	mr r4, r28
	addi r3, r31, PKT_CMD
	li r6, 0xd
	stb r6, 0x0(r3)
	li r6, 0x2
	sthbrx r4, r6, r3
	addi r4, r4, 0x8
	call_comms COMMS_WRITE
	mtlr r29
	blr
.endfn proviewtty

.fn restorespr, local
	load_spr HID2
	load_spr HID1
	load_spr HID0
	load_spr DABR
	load_spr CTR
	load_spr XER
	load_spr SRR0
	load_spr SRR1
	blr
.endfn restorespr

.fn restorefp, local
	mfmsr r5
	ori r5, r5, 0x900
	xori r5, r5, 0x900
	ori r5, r5, 0x2000
	mtmsr r5
	isync
	lfd f0, CTX_FPSCR(r31)
	mtfsf 255, f0
	mfspr r5, HID2
	isync
	extrwi. r5, r5, 1, 2
	beq .Lnoloadfpregs
	li r5, 0x0
	mtspr GQR0, r5
	isync
	paired psq_l, r31, CTX_PS
	.irp reg, GQR0, GQR1, GQR2, GQR3, GQR4, GQR5, GQR6, GQR7
	load_spr \reg
	.endr
.Lnoloadfpregs:
	fprs lfd, r31, CTX_FPR
	lis r5, 0x8000
	lwz r3, 0xd4(r5)	# __OSCurrentContext
	lwz r30, 0xd8(r5)	# __OSFPUContext
	cmpw r3, r30
	beq .Lfprestored
	mflr r29
	bl snSaveFPUContext
	cmpwi r30, 0x0
	beq .Lcorrectosfpregs
	mr r3, r30
	lhz r30, OSCTX_STATE(r3)
	ori r4, r30, 0x1
	sth r4, OSCTX_STATE(r3)
	bl snLoadFPUContext
	sth r30, OSCTX_STATE(r3)
.Lcorrectosfpregs:
	mtlr r29
.Lfprestored:
	blr
.endfn restorefp

.fn stashfp, local
	mfmsr r5
	ori r5, r5, 0x900
	xori r5, r5, 0x900
	ori r5, r5, 0x2000
	mtmsr r5
	isync
	lis r5, 0x8000
	lwz r30, 0xd4(r5)	# __OSCurrentContext
	lwz r3, 0xd8(r5)	# __OSFPUContext: whose registers the FPU holds
	cmpw r3, r30
	beq .Lcorrectfpregs
	mflr r29
	cmpwi r3, 0x0
	beq .Lnoowner
	bl snSaveFPUContext
.Lnoowner:
	mr r3, r30
	lhz r30, OSCTX_STATE(r3)
	ori r4, r30, 0x1
	sth r4, OSCTX_STATE(r3)
	bl snLoadFPUContext
	sth r30, OSCTX_STATE(r3)
	mtlr r29
.Lcorrectfpregs:
	fprs stfd, r31, CTX_FPR
	mfspr r5, HID2
	isync
	extrwi. r5, r5, 1, 2
	beq .Lnosavefpregs
	.irp reg, GQR0, GQR1, GQR2, GQR3, GQR4, GQR5, GQR6, GQR7
	save_spr \reg
	.endr
	li r5, 0x0
	mtspr GQR0, r5
	isync
	paired psq_st, r31, CTX_PS
.Lnosavefpregs:
	mffs f0
	stfd f0, CTX_FPSCR(r31)
	blr
.endfn stashfp

.fn stashspr, local
	save_spr XER
	save_spr CTR
	save_spr HID0
	save_spr HID1
	.irp reg, IBAT0U, IBAT0L, IBAT1U, IBAT1L, IBAT2U, IBAT2L, IBAT3U, IBAT3L
	save_spr \reg
	.endr
	.irp reg, DBAT0U, DBAT0L, DBAT1U, DBAT1L, DBAT2U, DBAT2L, DBAT3U, DBAT3L
	save_spr \reg
	.endr
	.irp n, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15
	mfsr r5, \n
	stw r5, CTX_SR + \n * 8(r31)
	.endr
	save_spr SPRG0
	save_spr SPRG1
	save_spr SPRG2
	save_spr SPRG3
	save_spr DAR
	save_spr DSISR
	save_spr EAR
	save_spr DABR
	save_spr TBL_WRITE
	save_spr TBU_WRITE
	save_spr L2CR
	save_spr DEC
	save_spr IABR
	save_spr PMC1
	save_spr PMC2
	save_spr PMC3
	save_spr PMC4
	save_spr SIA
	save_spr MMCR0
	save_spr MMCR1
	save_spr THRM1
	save_spr THRM2
	save_spr THRM3
	save_spr ICTC
	save_spr SDR1
	save_spr PVR
	save_spr DMA_L
	save_spr DMA_U
	save_spr WPAR
	save_spr HID2
	blr
.endfn stashspr

# hookvecs copies this to the exception vectors. It runs with address translation off, saves r31, srr0, srr1 and lr
# at 0xDE8, and the address of the vector it is in, then continues in excont with translation on.
.fn ExHook, local
	stw r31, EXC_R31(r0)
	mfsrr0 r31
	stw r31, EXC_SRR0(r0)
	mfsrr1 r31
	stw r31, EXC_SRR1(r0)
	mfmsr r31
	ori r31, r31, 0x30
	mtsrr1 r31
	lwi r31, excont
	mtsrr0 r31
	mflr r31
	stw r31, EXC_LR(r0)
	bl .Lnextop
.Lnextop:
	mflr r31
	stw r31, EXC_VECTOR(r0)
	rfi
	.4byte 0, 0, 0, 0
.endfn ExHook

# The same for the program exception at 0x700, which leaves floating point exceptions to the OS unless SN_FPE is set.
.fn ExHook2, local
	stw r31, EXC_R31(r0)
	mfsrr0 r31
	stw r31, EXC_SRR0(r0)
	mfcr r31
	mtsprg 0, r31
	mfxer r31
	mtsprg 1, r31
	mfsrr1 r31
	stw r31, EXC_SRR1(r0)
	extrwi r31, r31, 6, 10
	cmpwi r31, 0x10		# floating point enabled exception
	bne .Lnotfpe
	lwi r31, SN_FPE
	clrlwi r31, r31, 4	# physical address
	lwz r31, 0x0(r31)
	cmpwi r31, 0x0
	bne .Lnotfpe
	mfsprg r31, 0
	mtcrf 255, r31
	mfsprg r31, 1
	mtxer r31
	lwz r31, EXC_R31(r0)
	b NOA_ProgramExc	# hookvecs corrects the distance in the copy
.Lnotfpe:
	mfsprg r31, 0
	mtcrf 255, r31
	mfsprg r31, 1
	mtxer r31
	mfmsr r31
	ori r31, r31, 0x30
	mtsrr1 r31
	lwi r31, excont
	mtsrr0 r31
	mflr r31
	stw r31, EXC_LR(r0)
	bl .Lnextop2
.Lnextop2:
	mflr r31
	stw r31, EXC_VECTOR(r0)
	rfi
	.4byte 0, 0, 0, 0
.endfn ExHook2

.fn excont, local
	lwi r31, snWork
	save_gprs
	lwi r1, snStackTop
	mfcr r5
	stw r5, CTX_CR(r31)
	mfmsr r5
	stw r5, CTX_MSR(r31)
	bl stashspr
	bl stashfp
	mfmsr r9
	xori r0, r9, 0x10	# data translation off
	mtmsr r0
	sync
	lwz r4, EXC_R31(r0)
	lwz r5, EXC_LR(r0)
	lwz r6, EXC_SRR0(r0)
	lwz r7, EXC_SRR1(r0)
	lwz r8, EXC_VECTOR(r0)
	srwi r8, r8, 8		# address of the vector to exception number
	mtmsr r9
	sync
	# fall through
.endfn excont

# r4: r31, r5: lr, r6: srr0, r7: srr1, r8: exception number
.fn excommon, local
	lis r2, _SDA_BASE_ + 0x10000@h	# _SDA2_BASE_ of SN's linker
	ori r2, r2, _SDA_BASE_ + 0x10000@l
	lwi r13, _SDA_BASE_
	stw r4, CTX_GPR + 31 * 8(r31)
	stw r5, CTX_LR(r31)
	stw r6, CTX_SRR0(r31)
	ori r7, r7, MSR_SE | MSR_BE
	xori r7, r7, MSR_SE | MSR_BE
	stw r7, CTX_SRR1(r31)
	stw r8, CTX_EXCEPTION(r31)
	lis r4, 0xcc00
	lhz r5, MI_PROT(r4)
	stw r5, WK_MEMPROT(r31)
	li r5, 0xff
	sth r5, MI_PROT(r4)
	li r4, 0x0
	mtspr DABR, r4
	cmpwi r8, 0xd		# trace
	bne .Lntr
	lwz r4, WK_STEPPING(r31)
	cmpwi r4, 0x0
	beq .Lnotstepping
	li r4, 0x0
	stw r4, WK_STEPPING(r31)
	lwz r4, WK_SAVED_DABR(r31)
	stw r4, CTX_DABR(r31)
	b cmdGo
.Lnotstepping:
	lwz r4, WK_MFMSR_ADDR(r31)
	cmpwi r4, 0x0
	beq .Lexokay
	lwz r4, WK_MFMSR_GPR(r31)
	add r5, r31, r4
	lwz r7, 0x0(r5)
	ori r7, r7, MSR_SE | MSR_BE
	xori r7, r7, MSR_SE | MSR_BE
	stw r7, 0x0(r5)
	li r4, 0x0
	stw r4, WK_MFMSR_ADDR(r31)
	b .Lexokay
.Lntr:
	bl CompleteAsync
	lwz r8, CTX_EXCEPTION(r31)
	cmpwi r8, 0x7		# program
	bne .Lnbp
	lwz r4, CTX_SRR0(r31)
	lwz r3, 0x0(r4)		# the invalid instruction is the number of a trap
	cmpwi r3, 0x5f
	bgt checkexternal
	cmpwi r3, 0x50
	bge checkexternal
	cmpwi r3, 0x1
	bne .Lnotpause
	li r5, 0x1e
	stw r5, CTX_EXCEPTION(r31)
	addi r4, r4, 0x4
	stw r4, CTX_SRR0(r31)
	lwi r3, pausetext
	lwz r4, WK_IS_TDEV(r31)
	cmpwi r4, 0x0
	bne .Lpausetty
	bl OSReport
	b .Lpaused
.Lpausetty:
	bl proviewtty
.Lpaused:
	b checkexternal
.Lnotpause:
	cmpwi r3, 0x4
	beq ttyflush
	cmpwi r3, 0x3
	beq ttywrite
	cmpwi r3, 0x2
	bne .Lcheckfs
	addi r4, r4, 0x4
	stw r4, CTX_SRR0(r31)
	call_comms COMMS_QUERY
	cmpwi r3, 0x0
	beq cmdGo
	li r4, 0x1
	stw r4, WK_STOPPED(r31)
	b .Lexokay
.Lcheckfs:
	cmpwi r3, 0x10
	blt checkexternal
	cmpwi r3, 0x16
	ble .Lisfs
	lwz r4, WK_LINK(r31)
	cmpwi r4, 0x4
	bne checkexternal
	cmpwi r3, 0x1b
	bgt checkexternal
.Lisfs:
	andi. r3, r3, 0xf
	b snFileserver
.Lnbp:
	cmpwi r8, 0x3		# data storage
	bne checkexternal
	lwz r5, CTX_DSISR(r31)
	extrwi. r5, r5, 1, 9	# data breakpoint
	beq checkexternal
	bl checkdabr
	# No watched byte: step over the instruction with the breakpoint off
	cmpwi r3, 0x0
	beq .Lhwbreak
	lwz r3, CTX_SRR1(r31)
	ori r3, r3, MSR_SE
	stw r3, CTX_SRR1(r31)
	lwz r3, CTX_DABR(r31)
	stw r3, WK_SAVED_DABR(r31)
	li r3, 0x0
	stw r3, CTX_DABR(r31)
	li r3, 0x1
	stw r3, WK_STEPPING(r31)
	b cmdGo
.Lhwbreak:
	li r5, 0x1f
	stw r5, CTX_EXCEPTION(r31)

.sym checkexternal, local
	li r4, 0x0
	stw r4, WK_STOPPED(r31)
.Lexokay:
	lwi r5, indebugger
	li r4, 0x1
	stw r4, 0x0(r5)
	lwz r4, WK_STOPPED(r31)
	cmpwi r4, 0x0
	bne comms
	lwi r3, exception_notification_packet
	li r4, 0x8
	call_comms COMMS_WRITE
	b comms
.endfn excommon

# r3: exceptions to hook, one bit per vector from 0x100 on; r4: the mask for OSInit, which leaves these vectors alone.
.fn hookvecs, local
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)
	lis r5, 0x8000
	stw r4, 0x44(r5)	# __DBInterface.exceptionMask
	li r0, 0x1
	stw r0, 0x40(r5)	# __DBInterface.bPresent
	rlwinm. r4, r3, 0, 29, 29
	beq .Lnodsivec
	# nop; b DSIentry
	lwi r6, DSIentry
	lwi r4, 0x80000300
	lis r5, 0x6000
	stw r5, 0x0(r4)
	addi r5, r4, 0x4
	subf r6, r5, r6
	lis r5, 0x4800
	or r6, r6, r5
	stw r6, 0x4(r4)
	rlwinm r3, r3, 0, 30, 28
.Lnodsivec:
	lwi r5, 0x80000100
	li r6, 0x1
.Llpv:
	and. r4, r3, r6
	beq .Lnvec
	lwi r7, ExHook-4
	subi r8, r5, 0x4
	addi r9, r7, 0x54	# up to the zeros after it
.Llpwr:
	lwzu r4, 0x4(r7)
	stwu r4, 0x4(r8)
	cmplw r7, r9
	blt .Llpwr
.Lnvec:
	addi r5, r5, 0x100
	slwi. r6, r6, 1
	bne .Llpv
	# Program exception
	lwi r7, ExHook2-4
	lwi r8, 0x800006fc
	addi r9, r7, 0xb0
.Llpprog:
	lwzu r4, 0x4(r7)
	stwu r4, 0x4(r8)
	cmplw r7, r9
	blt .Llpprog
	# Make the OS's handler for external interrupts (exception 4) one for program exceptions (6)
	lwi r7, 0x800004fc
	lwi r8, NOA_ProgramExc-4
	addi r9, r7, 0x104
.Llpnoa:
	lwzu r4, 0x4(r7)
	stwu r4, 0x4(r8)
	cmplw r7, r9
	blt .Llpnoa
	lwi r3, 0x38600004	# li r3, 4
	lwi r4, NOA_ProgramExc-4
	addi r5, r4, 0x104
.Lfindindex:
	lwzu r6, 0x4(r4)
	cmplw r3, r6
	beq .Lgotindex
	cmplw r4, r5
	blt .Lfindindex
	lwi r3, patcherr
	lwz r4, WK_IS_TDEV(r31)
	cmpwi r4, 0x0
	bne .Lcantpatchtty
	bl OSReport
	b PPCHalt
.Lcantpatchtty:
	bl proviewtty
	b PPCHalt
.Lgotindex:
	subi r4, r4, 0x4
	lwi r6, 0x38600006	# li r3, 6
	stwu r6, 0x4(r4)
	lwi r3, 0x80000700
	lwz r4, NOA_BRANCH(r3)
	lwi r5, ExHook2
	subf r5, r3, r5
	add r4, r4, r5
	stw r4, NOA_BRANCH(r3)
	lwi r3, 0x80000100
	li r4, 0x2000
	bl DCFlushRange
	lwi r3, 0x80000100
	li r4, 0x2000
	bl ICInvalidateRange
	li r3, 0x0
	li r4, 0x2000
	bl ICInvalidateRange
	addi r1, r1, 0x8
	lwz r0, 0x4(r1)
	mtlr r0
	blr
.endfn hookvecs

.fn ISIentry, global
	mtsprg 1, r31
	li r31, 0x4
	mtsprg 2, r31
	lwi r31, snWork
	b gotexnum
.endfn ISIentry

# Jumped to from 0x300, where address translation is off until the rfi, and from sndvd.c.
.fn DSIentry, global
	mtsprg 1, r31
	mfsrr0 r31
	mtsprg 0, r31
	lwi r31, DSIentry2
	mtsrr0 r31
	rfi
.endfn DSIentry

.fn DSIentry2, local
	mfcr r31
	mtsprg 3, r31
	lwi r31, snWork
	lwz r31, WK_COPYING(r31)
	cmplwi r31, 0x0
	beq .Lrealdsi
	mfsprg r31, 3
	mtcrf 255, r31
	lwi r31, SNMemCpyFault
	mtsrr0 r31
	mfsprg r31, 1
	rfi
.Lrealdsi:
	mfsprg r31, 3
	mtcrf 255, r31
	mfsprg r31, 0
	mtsrr0 r31
	li r31, 0x3
	mtsprg 2, r31
	lwi r31, snWork
.endfn DSIentry2

# Common to ISIentry and DSIentry: sprg1 has r31, sprg2 the exception number.
.fn gotexnum, local
	save_gprs
	lwi r1, snStackTop
	mflr r28
	mfcr r5
	stw r5, CTX_CR(r31)
	mfmsr r5
	stw r5, CTX_MSR(r31)
	bl stashspr
	bl stashfp
	mfsprg r4, 1
	mr r5, r28
	mfsrr0 r6
	mfsrr1 r7
	mfsprg r8, 2
	b excommon
.endfn gotexnum

.fn snIsSNTDEV, global
	lwi r3, snWork
	lwz r3, WK_IS_TDEV(r3)
	blr
.endfn snIsSNTDEV

# Copy of __OSLoadFPUContext, with the context in r3.
.fn snLoadFPUContext, local
	mr r4, r3
	lhz r5, OSCTX_STATE(r4)
	clrlwi. r5, r5, 31
	beq .Lnotsaved
	lfd f0, OSCTX_FPSCR(r4)
	mtfsf 255, f0
	mfspr r5, HID2
	extrwi. r5, r5, 1, 2
	beq .Lloadfprs
	paired psq_l, r4, OSCTX_PS
.Lloadfprs:
	fprs lfd, r4, OSCTX_FPR
.Lnotsaved:
	blr
.endfn snLoadFPUContext

# Copy of __OSSaveFPUContext, with the context in r3.
.fn snSaveFPUContext, local
	mr r5, r3
	lhz r3, OSCTX_STATE(r5)
	ori r3, r3, 0x1
	sth r3, OSCTX_STATE(r5)
	fprs stfd, r5, OSCTX_FPR
	mffs f0
	stfd f0, OSCTX_FPSCR(r5)
	lfd f0, OSCTX_FPR(r5)
	mfspr r3, HID2
	extrwi. r3, r3, 1, 2
	beq .Lsavednops
	paired psq_st, r5, OSCTX_PS
.Lsavednops:
	blr
.endfn snSaveFPUContext

# r10: quantized type, r4: instruction. Returns in r12 the mask of the bytes that a psq load or store touches.
.fn quantmask, local
	li r12, 0xff
	li r0, 0xf0
	cmpwi r10, 0x0
	beq .Lgotsizes
	li r12, 0xf0
	li r0, 0xc0
	andi. r10, r10, 0x1
	bne .Lgotsizes
	li r12, 0xc0
	li r0, 0x80
.Lgotsizes:
	extrwi. r10, r4, 1, 16
	beq .Lpair
	mr r12, r0
.Lpair:
	blr
.endfn quantmask

# DABR watches 8 bytes. Returns 1 if the instruction that hit it touches only bytes we do not watch.
.fn checkdabr, local
	mflr r30
	lbz r3, CTX_DABR_MASK(r31)
	cmpwi r3, 0x0
	beq .Lhit
	xori r3, r3, 0xff
	lwz r4, CTX_SRR0(r31)
	lwz r4, 0x0(r4)
	srwi r5, r4, 26		# opcode
	extrwi r6, r4, 10, 21	# extended opcode
	lwz r11, CTX_DAR(r31)
	lwz r8, CTX_DABR(r31)
	clrrwi r8, r8, 3
	subf r7, r8, r11
	extrwi. r9, r4, 5, 11
	bne .LuseRA
	li r9, 0x0
	b .LgotRA
.LuseRA:
	slwi r9, r9, 3
	lwzx r9, r9, r31
.LgotRA:
	extrwi r10, r4, 5, 16
	slwi r10, r10, 3
	lwzx r10, r10, r31
	cmpwi r5, 0x4
	beq .Lop4
	cmpwi r5, 0x1f
	beq .Lop31
	extsh r8, r4
	add r8, r8, r9
	cmpwi r5, 0x22
	beq .Lbyte
	cmpwi r5, 0x23
	beq .Lbyte
	cmpwi r5, 0x26
	beq .Lbyte
	cmpwi r5, 0x27
	beq .Lbyte
	cmpwi r5, 0x2a
	beq .Lhalf
	cmpwi r5, 0x2b
	beq .Lhalf
	cmpwi r5, 0x28
	beq .Lhalf
	cmpwi r5, 0x29
	beq .Lhalf
	cmpwi r5, 0x2c
	beq .Lhalf
	cmpwi r5, 0x2d
	beq .Lhalf
	cmpwi r5, 0x20
	beq .Lword
	cmpwi r5, 0x21
	beq .Lword
	cmpwi r5, 0x24
	beq .Lword
	cmpwi r5, 0x25
	beq .Lword
	cmpwi r5, 0x30
	beq .Lword
	cmpwi r5, 0x31
	beq .Lword
	cmpwi r5, 0x34
	beq .Lword
	cmpwi r5, 0x35
	beq .Lword
	cmpwi r5, 0x32
	beq .Ldouble
	cmpwi r5, 0x33
	beq .Ldouble
	cmpwi r5, 0x36
	beq .Ldouble
	cmpwi r5, 0x37
	beq .Ldouble
	cmpwi r5, 0x2e
	beq .Lmultiple
	cmpwi r5, 0x2f
	beq .Lmultiple
	slwi r8, r4, 20
	srawi r8, r8, 20
	add r8, r8, r9
	extrwi r9, r4, 3, 17
	slwi r9, r9, 3
	addi r9, r9, CTX_GQR0
	lwzx r9, r9, r31
	extrwi r10, r9, 3, 13
	bl quantmask
	cmpwi r5, 0x38
	beq .Ltestmask
	cmpwi r5, 0x39
	beq .Ltestmask
	clrlwi r11, r9, 29
	bl quantmask
	cmpwi r5, 0x3c
	beq .Ltestmask
	cmpwi r5, 0x3d
	beq .Ltestmask
	b .Lhit
.Lop4:
	add r8, r9, r10
	extrwi r9, r4, 3, 17
	slwi r9, r9, 3
	addi r9, r9, CTX_GQR0
	lwzx r9, r9, r31
	extrwi r10, r9, 3, 13
	bl quantmask
	cmpwi r6, 0x6
	beq .Ltestmask
	cmpwi r6, 0x26
	beq .Ltestmask
	clrlwi r11, r9, 29
	bl quantmask
	cmpwi r6, 0x7
	beq .Ltestmask
	cmpwi r6, 0x27
	beq .Ltestmask
	b .Lhit
.Lop31:
	add r8, r9, r10
	cmpwi r6, 0x77
	beq .Lbyte
	cmpwi r6, 0x57
	beq .Lbyte
	cmpwi r6, 0xf7
	beq .Lbyte
	cmpwi r6, 0xd7
	beq .Lbyte
	cmpwi r6, 0x177
	beq .Lhalf
	cmpwi r6, 0x157
	beq .Lhalf
	cmpwi r6, 0x137
	beq .Lhalf
	cmpwi r6, 0x117
	beq .Lhalf
	cmpwi r6, 0x1b7
	beq .Lhalf
	cmpwi r6, 0x197
	beq .Lhalf
	cmpwi r6, 0x316
	beq .Lhalf
	cmpwi r6, 0x396
	beq .Lhalf
	cmpwi r6, 0x37
	beq .Lword
	cmpwi r6, 0x17
	beq .Lword
	cmpwi r6, 0xb7
	beq .Lword
	cmpwi r6, 0x97
	beq .Lword
	cmpwi r6, 0x216
	beq .Lword
	cmpwi r6, 0x296
	beq .Lword
	cmpwi r6, 0x237
	beq .Lword
	cmpwi r6, 0x217
	beq .Lword
	cmpwi r6, 0x2b7
	beq .Lword
	cmpwi r6, 0x297
	beq .Lword
	cmpwi r6, 0x3d7
	beq .Lword
	cmpwi r6, 0x14
	beq .Lword
	cmpwi r6, 0x96
	beq .Lword
	cmpwi r6, 0x277
	beq .Ldouble
	cmpwi r6, 0x257
	beq .Ldouble
	cmpwi r6, 0x2f7
	beq .Ldouble
	cmpwi r6, 0x2d7
	beq .Ldouble
	cmpwi r6, 0x215
	beq .Llswx
	cmpwi r6, 0x295
	beq .Llswx
	mr r8, r9
	cmpwi r6, 0x255
	beq .Llswi
	cmpwi r6, 0x2d5
	beq .Llswi
	b .Lhit
.Llswi:
	extrwi. r4, r4, 5, 16
	bne .Lstring
	li r4, 0x20
	b .Lstring
.Llswx:
	lwz r4, CTX_XER(r31)
	clrlwi r5, r4, 25
.Lstring:
	subf. r5, r8, r11
	beq .Lstringmask
	subf r4, r5, r4
	mr r8, r11
.Lstringmask:
	li r12, 0xff
	cmpwi r4, 0x8
	bge .Ltestmask
	li r5, 0x8
	subf r4, r4, r5
	slw r12, r12, r4
	andi. r12, r12, 0xff
	b .Ltestmask
.Lmultiple:
	subf. r5, r8, r11
	beq .Ldouble
	mr r8, r11
	extrwi r6, r4, 5, 6
	li r4, 0x20
	subf r4, r6, r4
	slwi r4, r4, 2
	subf r4, r5, r4
	cmpwi r4, 0x4
	beq .Lword
	b .Ldouble
.Lbyte:
	li r12, 0x80
	b .Ltestmask
.Lhalf:
	li r12, 0xc0
	b .Ltestmask
.Lword:
	li r12, 0xf0
	b .Ltestmask
.Ldouble:
	li r12, 0xff
.Ltestmask:
	subf r8, r8, r11
	slw r4, r12, r8
	srw r4, r4, r7
	and. r3, r3, r4
	bne .Lhit
	li r3, 0x1
	mtlr r30
	blr
.Lhit:
	li r3, 0x0
	mtlr r30
	blr
.endfn checkdabr

.data
.balign 8

.obj indebugger, local
	.4byte 1
.endobj indebugger
	.4byte 0

# Which exceptions the stub handles; a game can define its own values. sndvd.c clears SN_DSI.
.obj SN_ISI, global
	.4byte 1
.endobj SN_ISI

.obj SN_DSI, global
	.4byte 1
.endobj SN_DSI

.obj SN_ALIGNMENT, global
	.4byte 1
.endobj SN_ALIGNMENT

.obj SN_BUFFERED_TTY, global
	.4byte 1
.endobj SN_BUFFERED_TTY

.obj SN_FPE, global
	.4byte 0
.endobj SN_FPE

.obj bConnected, global
	.4byte 0
.endobj bConnected

# The host links, in the order of COMMS_INIT to COMMS_CLOSE
.obj amcjmp, local
	.4byte EXI2_Init
	.4byte EXI2_EnableInterrupts
	.4byte EXI2_Poll
	.4byte EXI2_ReadN
	.4byte EXI2_WriteN
	.4byte EXI2_Reserve
	.4byte EXI2_Unreserve
.endobj amcjmp

.obj ddhjmp, local
	.4byte DBInitComm
	.4byte DBInitInterrupts
	.4byte DBQueryData
	.4byte DBRead
	.4byte DBWrite
	.4byte DBOpen
	.4byte DBClose
.endobj ddhjmp

.obj gdevjmp, local
	.4byte SNInitComm
	.4byte SNInitInterrupts
	.4byte SNQueryData
	.4byte SNRead
	.4byte SNWrite
	.4byte SNOpen
	.4byte SNClose
.endobj gdevjmp

# What PPCHalt has to look like
.obj PPCHaltData, local
	.4byte 0x7C0004AC              # sync
	.4byte 0x60000000              # nop
	.4byte 0x38600000              # li r3, 0
	.4byte 0x60000000              # nop
	.4byte 0x4BFFFFF4              # b to the first nop
	.4byte 0xFFFFFFFF
.endobj PPCHaltData
	.4byte 0

.obj cmdtab, local
	.4byte cmdNop
	.4byte cmdRecvRegs
	.4byte cmdSendRegs
	.4byte cmdRecvMem
	.4byte cmdSendMem
	.4byte cmdGo
	.4byte cmdStop
	.4byte cmdNop
	.4byte cmdSendStatus
	.4byte cmdNop
	.4byte cmdNop
	.4byte cmdGetModuleList
	.4byte cmdGetOSData
	.4byte cmdNop
	.4byte cmdJump
	.4byte cmdReset
	.4byte cmdHostDisconnect
	.4byte cmdTuner
	.4byte cmdGetConsoleInfo
	.4byte cmdDVDEmuControl
.endobj cmdtab

.obj exception_notification_packet, local
	.byte 7, 0, 0, 0, 0, 0, 0, 0
.endobj exception_notification_packet

.obj intmodemsg, local
	.string "\nInt mode enabled\n"
.endobj intmodemsg
	.byte 0

.obj cmderrstr, local
	.string "*** CMD READ ERROR ***\n"
.endobj cmderrstr
	.byte 0

.obj cmderrstr2, local
	.string "*** BAD COMMAND ***\n"
.endobj cmderrstr2
	.byte 0

.obj waitstr, local
	.string "WAIT...\n"
.endobj waitstr
	.byte 0

.obj pausetext, local
	.string "snPause() : Stopped.\n"
.endobj pausetext
	.byte 0

.obj patcherr, local
	.string "Fatal error: Can't patch exc vector\n"
.endobj patcherr
	.byte 0

.obj commserror, local
	.string "Comms Error\n"
.endobj commserror
	.byte 0

.bss
.balign 32

.obj snStack, local
	.skip 0x1000
.endobj snStack

.obj snStackTop, local
	.skip 0x20
.endobj snStackTop

.obj snWork, local
	.skip WORK_SIZE
.endobj snWork

# hookvecs builds a handler for floating point exceptions here
.obj NOA_ProgramExc, local
	.skip 0x118
.endobj NOA_ProgramExc

.balign 32
.obj dvdInquiry, local
	.skip 0x20
.endobj dvdInquiry
