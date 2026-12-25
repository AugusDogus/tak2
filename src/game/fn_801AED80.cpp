extern "C" int MemoryCard__GetBlocksForPayload(void*, int);
extern "C" int fn_801AED80(void* a, int b, int c) { return MemoryCard__GetBlocksForPayload(a, c) + 1; }
