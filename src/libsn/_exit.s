# Written for this project (GPL-3.0) from the retail code. The file name is a guess.
# SN Systems libsn: the end of the program, a trap (invalid instruction 0) into the debugger.
.include "macros.inc"
.file "_exit.s"

.text
.balign 4

.fn _exit, global
	.4byte 0
	blr
.endfn _exit
