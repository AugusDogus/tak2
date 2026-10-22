// gm_rec.h - records the direct guest calls a host override makes (through the generated stubs) so the verifier can compare them with the calls
// the original machine code makes. Arguments are what the callee receives in r3.. / f1.. .
#pragma once
#include <vector>
#include <cstdint>
struct GmCallRec { uint32_t target; int ni, nf; uint32_t ints[8]; double fl[8]; };
void gm_rec_begin(std::vector<GmCallRec>* v);   // null stops recording
void gm_last_reset();                        // forget the result of the last direct guest call made by a host override
uint32_t gm_last_r3(bool* any);              // r3 returned by the last such call (any = a call was made)
