// Written for this project (GPL-3.0) from the retail code.
// SN libsn: malloc and free of a program with its own memory manager. A call to them stops the program.

extern void OSPanic(const char *file, int line, const char *msg, ...);

// The hooks for a memory manager, from SN's <malloc.h>. No code of the game uses them.
void *(*_register_malloc)(unsigned int size) = 0;
void (*_register_free)(void *block) = 0;

#define LIBRARY_ERROR(name) \
	"\n*** Library error ***\nAn external call has been made to '" name "'\n" \
	"Calling function address: 0x%X\nPlease See the ProDG manual\n"

void *malloc(unsigned int size)
{
	char *caller;

	asm volatile("mflr %0" : "=r"(caller));
	OSPanic(0, 0, LIBRARY_ERROR("malloc"), caller - 4);
}

void free(void *block)
{
	char *caller;

	asm volatile("mflr %0" : "=r"(caller));
	OSPanic(0, 0, LIBRARY_ERROR("free"), caller - 4);
}

/* realloc and calloc are not in retail, but their messages are */
const char realloc_error[] = LIBRARY_ERROR("realloc");
const char calloc_error[] = LIBRARY_ERROR("calloc");
