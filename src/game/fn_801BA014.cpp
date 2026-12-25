extern "C" { extern int gCurMemPool; int MemHeap__IsRegistered(int); }
extern "C" int MemPool_SetCurrent(int arg) {
    int old = gCurMemPool;
    if (!arg || MemHeap__IsRegistered(arg)) gCurMemPool = arg;
    return old;
}
