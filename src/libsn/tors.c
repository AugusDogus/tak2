// Written for this project (GPL-3.0) from the retail data, after emoose/re4 (src/lib/tors.c, CC0-1.0).
// The lists of constructors and destructors for Nintendo's __init_cpp and __fini_cpp (dolphin/os/__ppc_eabi_init.c, _ctors and
// _dtors). They are empty: programs built with SN's tools use __main and __CTOR_LIST__. Retail has 16 zero bytes here; only the
// start of the first list is known from code.
typedef void (*func_ptr)(void);

func_ptr _ctors_data[2] __attribute__((aligned(8))) = {0, 0};
func_ptr _dtors_data[2] = {0, 0};
