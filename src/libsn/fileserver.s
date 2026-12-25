# Adapted from emoose/re4 (src/lib/fileserver.c, CC0-1.0); label names from the CrashWOC and NFSMW symbol tables.
# SN Systems libsn: files on the host. The PC* functions trap into the debugger stub, which passes them on.
.include "macros.inc"
.include "libsn/snasm.inc"
.file "fileserver.s"

.text
.balign 16

# r3: which PC* function trapped (0 PCinit). Sends the request and serves the host until it answers.
.fn snFileserver, global
	cmpwi r3, 0x7
	bge .Lasync
	slwi r7, r3, 2
	lwi r6, commandtable
	lwz r3, CTX_GPR + 3 * 8(r31)
	lwz r4, CTX_GPR + 4 * 8(r31)
	lwz r5, CTX_GPR + 5 * 8(r31)
	lwzx r6, r7, r6
	lwi r7, fscommand
	stb r6, 0x8(r7)
	li r8, 0x10
	li r6, 0x2
	sthbrx r8, r6, r7
	stw r3, 0xc(r7)
	stw r4, 0x10(r7)
	stw r5, 0x14(r7)
	mr r3, r7
	li r4, 0x18
	call_comms COMMS_WRITE
	li r4, 0x0
	lwi r3, fsstop
	stw r4, 0x0(r3)

.sym fscomms, local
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
	lwi r3, fscmderrstr
.Lprinterr:
	lwz r4, WK_IS_TDEV(r31)
	cmpwi r4, 0x0
	bne .Lprinttty
	bl OSReport
	b fscomms
.Lprinttty:
	bl proviewtty
	b fscomms
.Lsker:
	lbz r3, PKT_CMD(r31)
	cmplwi r3, 0x14
	blt .Lcmdok
	lwi r3, fscmderrstr2
	b .Lprinterr
.Lcmdok:
	slwi r3, r3, 2
	lwi r4, fscmdtab
	lwzx r5, r3, r4
	mtlr r5
	blrl
	b fscomms

# The host's answer is the function's result.
.sym cmdFS_ACK, local
	li r4, 0x0
	sth r4, PKT_LENGTH(r31)
	addi r3, r31, PKT_CMD
	li r4, 0x8
	call_comms COMMS_WRITE
	lwz r3, PKT_DATA(r31)

.sym FS_Continue, local
	stw r3, CTX_GPR + 3 * 8(r31)
	lwz r3, CTX_SRR0(r31)
	addi r3, r3, 0x4
	stw r3, CTX_SRR0(r31)
	lwi r3, fsstop
	lwz r3, 0x0(r3)
	cmpwi r3, 0x0
	beq cmdGo
	lwz r3, CTX_SRR1(r31)
	ori r3, r3, 0x400
	stw r3, CTX_SRR1(r31)
	b cmdGo

.sym cmdFS_STOP, local
	li r4, 0x1
	lwi r3, fsstop
	stw r4, 0x0(r3)
	b fscomms

.sym cmdFS_HostDisconnect, local
	li r4, 0x1
	lwi r3, fsstop
	stw r4, 0x0(r3)
	lwi r3, 0xffffffff
	b FS_Continue
.Lasync:
	mr r30, r3
	lwz r3, CTX_GPR + 3 * 8(r31)
	lwz r4, CTX_GPR + 4 * 8(r31)
	lwz r5, CTX_GPR + 5 * 8(r31)
	lwz r6, CTX_GPR + 6 * 8(r31)
	li r7, -0x1
	li r8, 0x0
	cmpwi r30, 0x7
	beq .Lsync
	cmpwi r30, 0xa
	beq .Lreadasync
	cmpwi r30, 0xb
	beq .Lwriteasync
	li r8, 0x1
	cmpwi r30, 0x8
	bne .Lwriteasync
.Lreadasync:
	bl PCreadAsyncInit
	b .Lresult
.Lwriteasync:
	bl PCwriteAsyncInit
	b .Lresult
.Lsync:
	bl CompleteAsync
.Lresult:
	stw r3, CTX_GPR + 3 * 8(r31)
	lwz r3, CTX_SRR0(r31)
	addi r3, r3, 0x4
	stw r3, CTX_SRR0(r31)
	b cmdGo
.endfn snFileserver

# Makes the PC* functions trap: an invalid instruction with the function's number replaces their first one.
.fn snInitFileserver, global
	li r3, 0x10
	lwi r4, PCinit
	stw r3, 0x0(r4)
	li r3, 0x11
	lwi r4, PCcreat
	stw r3, 0x0(r4)
	li r3, 0x12
	lwi r4, PCopen
	stw r3, 0x0(r4)
	li r3, 0x13
	lwi r4, PCclose
	stw r3, 0x0(r4)
	li r3, 0x14
	lwi r4, PCread
	stw r3, 0x0(r4)
	li r3, 0x15
	lwi r4, PCwrite
	stw r3, 0x0(r4)
	li r3, 0x16
	lwi r4, PClseek
	stw r3, 0x0(r4)
	li r3, 0x17
	lwi r4, PCsync
	stw r3, 0x0(r4)
	li r3, 0x18
	lwi r4, PCreadAsync
	stw r3, 0x0(r4)
	li r3, 0x19
	lwi r4, PCwriteAsync
	stw r3, 0x0(r4)
	li r3, 0x1a
	lwi r4, PCreadAsync2
	stw r3, 0x0(r4)
	li r3, 0x1b
	lwi r4, PCwriteAsync2
	stw r3, 0x0(r4)
	blr
.endfn snInitFileserver

.fn snFSNotAvailable, local
	mflr r0
	stw r0, 0x4(r1)
	stwu r1, -0x8(r1)
	lwi r3, FSNotAvailable
	bl OSReport
	li r3, -0x1
	addi r1, r1, 0x8
	lwz r0, 0x4(r1)
	mtlr r0
	blr
.endfn snFSNotAvailable

.fn PCinit, global
	b snFSNotAvailable
	blr
.endfn PCinit

.fn PCcreat, global
	b snFSNotAvailable
	blr
.endfn PCcreat

.fn PCopen, global
	b snFSNotAvailable
	blr
.endfn PCopen

.fn PCclose, global
	b snFSNotAvailable
	blr
.endfn PCclose

.fn PCread, global
	b snFSNotAvailable
	blr
.endfn PCread

.fn PCwrite, global
	b snFSNotAvailable
	blr
.endfn PCwrite

.fn PClseek, global
	b snFSNotAvailable
	blr
.endfn PClseek

.fn PCsync, global
	b snFSNotAvailable
	blr
.endfn PCsync

.fn PCreadAsync, global
	b snFSNotAvailable
	blr
.endfn PCreadAsync

.fn PCwriteAsync, global
	b snFSNotAvailable
	blr
.endfn PCwriteAsync

.fn PCreadAsync2, global
	b snFSNotAvailable
	blr
.endfn PCreadAsync2

.fn PCwriteAsync2, global
	b snFSNotAvailable
	blr
.endfn PCwriteAsync2

.data
.balign 32

# Command for each of PCinit to PClseek
.obj commandtable, local
	.4byte 1, 2, 3, 4, 5, 6, 7
.endobj commandtable

# Commands of the host during a file operation
.obj fscmdtab, local
	.4byte cmdNop
	.4byte cmdNop
	.4byte cmdNop
	.4byte cmdRecvMem
	.4byte cmdSendMem
	.4byte cmdNop
	.4byte cmdFS_STOP
	.4byte cmdNop
	.4byte cmdNop
	.4byte cmdNop
	.4byte cmdFS_ACK
	.4byte cmdNop
	.4byte cmdNop
	.4byte cmdNop
	.4byte cmdNop
	.4byte cmdReset
	.4byte cmdFS_HostDisconnect
	.4byte cmdNop
	.4byte cmdNop
	.4byte cmdNop
.endobj fscmdtab

.balign 32
# Command 9, length, address, then the function and three arguments
.obj fscommand, local
	.byte 9, 0
	.2byte 0
	.4byte 0
	.4byte 0
	.4byte 0, 0, 0
.endobj fscommand

# The host stopped the program during the operation
.obj fsstop, local
	.4byte 0
.endobj fsstop

.obj fscmderrstr, local
	.string "*** FS CMD READ ERROR ***\n"
.endobj fscmderrstr
	.byte 0

.obj fscmderrstr2, local
	.string "*** FS BAD COMMAND ***\n"
.endobj fscmderrstr2
	.byte 0

.obj FSNotAvailable, local
	.string "File server function not available in non debug mode\n"
.endobj FSNotAvailable
