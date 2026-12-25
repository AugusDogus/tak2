// Written for this project (GPL-3.0) from the retail code. Names from dbalatoni13/nfsmw (CC0)
#ifndef _DOLPHIN_VMBASE_VMBASE_H_
#define _DOLPHIN_VMBASE_VMBASE_H_

#include <dolphin.h>

typedef void (*VMBASESwapPageCallback)(u32 virtualAddr);

void VMBASEInit(VMBASESwapPageCallback callback);
void VMBASESetPageTableEntry(u32 virtualAddr, u32 physicalAddr, u32 pageInMRAM);
void VMBASEClearPageTableEntry(u32 virtualAddr, u32 pageInMRAM);
BOOL VMBASEIsPageValid(u32 virtualAddr);
BOOL VMBASEIsPageReferenced(u32 virtualAddr);
BOOL VMBASEIsPageDirty(u32 virtualAddr);
void VMBASESetPageReferenced(u32 virtualAddr, BOOL referenced);
u32 VMBASEGetVirtualAddrFromPageInMRAM(u32 pageInMRAM);
BOOL VMBASEIsPageLocked(u32 pageInMRAM);
void VMBASESetPageLocked(u32 pageInMRAM, BOOL locked);

#endif
