// The stack switch of the tasks, in assembly.

// void Task__SwitchContext(TaskContext* to, TaskContext* from)
// Saves f14 to f31, r14 to r31, lr and cr in a frame of 0xE8 bytes on the current stack, puts the stack pointer in
// from->frame (0x04), then takes the stack pointer from to->frame and restores the same registers from there.
// Bug: r14 is stored over the lower half of f31, which therefore comes back changed.
// void Task__LoadContext(TaskContext* to)
// The second half: loads a context without saving the present one, for Task__Exit.
asm(".section \".text\"\n\
\t.align 2\n\
\t.globl Task__SwitchContext\n\
\t.type Task__SwitchContext,@function\n\
Task__SwitchContext:\n\
	subi 1, 1, 0xe8\n\
	stfd 14, 0x10(1)\n\
	stfd 15, 0x18(1)\n\
	stfd 16, 0x20(1)\n\
	stfd 17, 0x28(1)\n\
	stfd 18, 0x30(1)\n\
	stfd 19, 0x38(1)\n\
	stfd 20, 0x40(1)\n\
	stfd 21, 0x48(1)\n\
	stfd 22, 0x50(1)\n\
	stfd 23, 0x58(1)\n\
	stfd 24, 0x60(1)\n\
	stfd 25, 0x68(1)\n\
	stfd 26, 0x70(1)\n\
	stfd 27, 0x78(1)\n\
	stfd 28, 0x80(1)\n\
	stfd 29, 0x88(1)\n\
	stfd 30, 0x90(1)\n\
	stfd 31, 0x98(1)\n\
	stw 14, 0x9c(1)\n\
	stw 15, 0xa0(1)\n\
	stw 16, 0xa4(1)\n\
	stw 17, 0xa8(1)\n\
	stw 18, 0xac(1)\n\
	stw 19, 0xb0(1)\n\
	stw 20, 0xb4(1)\n\
	stw 21, 0xb8(1)\n\
	stw 22, 0xbc(1)\n\
	stw 23, 0xc0(1)\n\
	stw 24, 0xc4(1)\n\
	stw 25, 0xc8(1)\n\
	stw 26, 0xcc(1)\n\
	stw 27, 0xd0(1)\n\
	stw 28, 0xd4(1)\n\
	stw 29, 0xd8(1)\n\
	stw 30, 0xdc(1)\n\
	stw 31, 0xe0(1)\n\
	mflr 0\n\
	stw 0, 0x4(1)\n\
	mfcr 0\n\
	stw 0, 0x8(1)\n\
	stw 1, 0x4(4)\n\
\t.globl Task__LoadContext\n\
Task__LoadContext:\n\
	lwz 1, 0x4(3)\n\
	lfd 14, 0x10(1)\n\
	lfd 15, 0x18(1)\n\
	lfd 16, 0x20(1)\n\
	lfd 17, 0x28(1)\n\
	lfd 18, 0x30(1)\n\
	lfd 19, 0x38(1)\n\
	lfd 20, 0x40(1)\n\
	lfd 21, 0x48(1)\n\
	lfd 22, 0x50(1)\n\
	lfd 23, 0x58(1)\n\
	lfd 24, 0x60(1)\n\
	lfd 25, 0x68(1)\n\
	lfd 26, 0x70(1)\n\
	lfd 27, 0x78(1)\n\
	lfd 28, 0x80(1)\n\
	lfd 29, 0x88(1)\n\
	lfd 30, 0x90(1)\n\
	lfd 31, 0x98(1)\n\
	lwz 14, 0x9c(1)\n\
	lwz 15, 0xa0(1)\n\
	lwz 16, 0xa4(1)\n\
	lwz 17, 0xa8(1)\n\
	lwz 18, 0xac(1)\n\
	lwz 19, 0xb0(1)\n\
	lwz 20, 0xb4(1)\n\
	lwz 21, 0xb8(1)\n\
	lwz 22, 0xbc(1)\n\
	lwz 23, 0xc0(1)\n\
	lwz 24, 0xc4(1)\n\
	lwz 25, 0xc8(1)\n\
	lwz 26, 0xcc(1)\n\
	lwz 27, 0xd0(1)\n\
	lwz 28, 0xd4(1)\n\
	lwz 29, 0xd8(1)\n\
	lwz 30, 0xdc(1)\n\
	lwz 31, 0xe0(1)\n\
	lwz 0, 0x4(1)\n\
	mtlr 0\n\
	lwz 0, 0x8(1)\n\
	mtcrf 255, 0\n\
	addi 1, 1, 0xe8\n\
	blr\n\
\t.size Task__SwitchContext,.-Task__SwitchContext\n\
\t.previous\n");
