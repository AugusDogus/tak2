# Adapted from emoose/re4 (src/lib/ppcdown.c, CC0-1.0); label names from the CrashWOC and NFSMW symbol tables.
# Shared by the hand-written parts of SN's libsn: helper macros and the layout of the debugger stub's work area.

.macro lwi reg, value
	lis \reg, \value@h
	ori \reg, \reg, \value@l
.endm

# The debugger stub's work area (snWork), which the stub keeps in r31.
# It starts with the registers of the stopped program, one per 8 bytes.
.set CTX_GPR, 0x000
.set CTX_FPR, 0x100
.set CTX_FPSCR, 0x200
.set CTX_GQR0, 0x208
.set CTX_GQR1, 0x210
.set CTX_GQR2, 0x218
.set CTX_GQR3, 0x220
.set CTX_GQR4, 0x228
.set CTX_GQR5, 0x230
.set CTX_GQR6, 0x238
.set CTX_GQR7, 0x240
.set CTX_PS, 0x248
.set CTX_XER, 0x348
.set CTX_CTR, 0x350
.set CTX_LR, 0x358
.set CTX_CR, 0x360
.set CTX_MSR, 0x368
.set CTX_SRR0, 0x370
.set CTX_SRR1, 0x378
.set CTX_HID0, 0x380
.set CTX_HID1, 0x388
.set CTX_HID2, 0x390
.set CTX_IBAT0U, 0x398
.set CTX_IBAT0L, 0x3A0
.set CTX_IBAT1U, 0x3A8
.set CTX_IBAT1L, 0x3B0
.set CTX_IBAT2U, 0x3B8
.set CTX_IBAT2L, 0x3C0
.set CTX_IBAT3U, 0x3C8
.set CTX_IBAT3L, 0x3D0
.set CTX_DBAT0U, 0x3D8
.set CTX_DBAT0L, 0x3E0
.set CTX_DBAT1U, 0x3E8
.set CTX_DBAT1L, 0x3F0
.set CTX_DBAT2U, 0x3F8
.set CTX_DBAT2L, 0x400
.set CTX_DBAT3U, 0x408
.set CTX_DBAT3L, 0x410
.set CTX_SPRG0, 0x418
.set CTX_SPRG1, 0x420
.set CTX_SPRG2, 0x428
.set CTX_SPRG3, 0x430
.set CTX_DAR, 0x438
.set CTX_DSISR, 0x440
.set CTX_EAR, 0x448
.set CTX_DABR, 0x450
.set CTX_TBL_WRITE, 0x458
.set CTX_TBU_WRITE, 0x460
.set CTX_L2CR, 0x468
.set CTX_DEC, 0x470
.set CTX_IABR, 0x478
.set CTX_PMC1, 0x480
.set CTX_PMC2, 0x488
.set CTX_PMC3, 0x490
.set CTX_PMC4, 0x498
.set CTX_SIA, 0x4A0
.set CTX_MMCR0, 0x4A8
.set CTX_MMCR1, 0x4B0
.set CTX_THRM1, 0x4B8
.set CTX_THRM2, 0x4C0
.set CTX_THRM3, 0x4C8
.set CTX_ICTC, 0x4D0
.set CTX_SDR1, 0x4D8
.set CTX_PVR, 0x4E0
.set CTX_DABR_MASK, 0x4E4      # bytes of the DABR double word that are not watched, one bit each
.set CTX_DMA_U, 0x4E8
.set CTX_DMA_L, 0x4F0
.set CTX_WPAR, 0x4F8
.set CTX_SR, 0x500
.set CTX_EXCEPTION, 0x580      # exception number; 0x1E snPause(), 0x1F data breakpoint

.set WK_688, 0x688             # cleared, never read
.set WK_68C, 0x68C
.set WK_690, 0x690

# Functions of the host link: a copy of amcjmp, ddhjmp or gdevjmp
.set COMMS_INIT, 0x694
.set COMMS_INIT_INTERRUPTS, 0x698
.set COMMS_QUERY, 0x69C
.set COMMS_READ, 0x6A0
.set COMMS_WRITE, 0x6A4
.set COMMS_OPEN, 0x6A8
.set COMMS_CLOSE, 0x6AC

.set WK_PENDING, 0x6B0         # receives the address of the link's "data pending" flag
.set WK_BYTES_LEFT, 0x6B4
.set WK_BYTES_READ, 0x6B8
.set WK_STOPPED, 0x6BC         # the host stopped the program
.set WK_MFMSR_ADDR, 0x6C0      # set when the program was stopped on an mfmsr
.set WK_MFMSR_GPR, 0x6C4       # CTX_GPR offset of its destination register
.set WK_MEMPROT, 0x6C8         # saved memory protection register
.set WK_LINK, 0x6CC            # 2 amcjmp, 3 ddhjmp, 4 gdevjmp
.set WK_IS_TDEV, 0x6D0
.set WK_BOOTED, 0x6D4          # set by SNDebugBoot
.set WK_TTY_COUNT, 0x6D8
.set WK_TTY_BUFFER, 0x6D9      # 16 bytes
.set WK_COPYING, 0x6EC         # SNMemCpy is running
.set WK_STEPPING, 0x6F0        # stepping over an access that is outside the watched bytes
.set WK_SAVED_DABR, 0x6F4

# Packet exchanged with the host; its fields are little endian
.set PKT_CMD, 0x700
.set PKT_SUB, 0x701
.set PKT_LENGTH, 0x702
.set PKT_ADDRESS, 0x704
.set PKT_DATA, 0x708           # 0x8000 bytes
.set WORK_SIZE, 0x8708

.macro call_comms function
	lwz r0, \function(r31)
	mtlr r0
	blrl
.endm
