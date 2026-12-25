#include "port/types.h"
// ppcdiff-plain: off random trials loop for a random count (self+0x5f0) and use tiny pools; steered runs use valid ones
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=0,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=0,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=0,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=0,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x40000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=0,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=0,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=0,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=1,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x40000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=0,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=1,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=0,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=4,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x40000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=0,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=4,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=1,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=0,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=1,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=0,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x40000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=1,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=0,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=1,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=1,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x40000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=1,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=1,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=1,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=4,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x40000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=1,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=4,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=3,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=0,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=3,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=0,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x40000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=3,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=0,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=3,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=1,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x40000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=3,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=1,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x3f000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=3,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=4,0x92820034=0x92850000,0x92850023=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x88=0x92820000;fn_8021D378:a4+0x84=0x40000000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x80405754=0x92200000,0x92200000=0x92400000,0x9220000c=0,0x92200014=0x100000,0x92200010=0xffffffff,0x92200030=0x92210000,0x9221000c=0,0x92210010=0xffffffff,0x92800028=0,0x9280001c=0x92810000,0x92810028=0,0x9281001c=0x92820000,0x92800018=0x92830000,0x92500000=0x92600000,0x92600034=0x3f800000,0x92600038=0x40000000,0x9260003c=0x3f000000,0x926003c0=0x92680000,0x92680004=0x92690000,0x92690008=0,0x9269000c=0x4444,0x925005f0=3,0x925027e0=0x92650000,0x92500128=0x92660000,0x9266005c=0x3f800000,0x92650000=0x3f800000,0x92650004=0,0x92650008=0,0x9265000c=0x3f800000,0x92650010=0x40000000,0x92650014=0x3f000000,0x92820014=4,0x92820034=0x92850000,0x92850023=0
#include "math/vec.h"
#include "game/vtab.h"
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
struct Pool;
struct Mark;
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
    Chunk() {}
    virtual ~Chunk();
};
extern "C" Chunk* fn_80181434(Chunk*, Pool*);   // constructor of the marker node
struct Pool {
    GP(char) base;
    S32 f4;
    S32 size;
    S32 top;
    S32 last;
    S32 limit;
    char pad[0x30 - 0x18];
    GP(Mark) marks;
    void* Alloc(unsigned n)
    {
        if ((unsigned)(top + n) >= (unsigned)limit) return 0;
        Chunk* p = (Chunk*)(base + top);
        p->prev = last;
        last = top;
        top = last + n;
        p->self = top;
        p->end = top;
        return p;
    }
    void Free(Chunk* n)
    {
        if (n->end == top) {
            last = n->prev;
            if (last == -1) {
                top = 0;
            } else {
                Chunk* p = (Chunk*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((Chunk*)(base + n->self))->prev = n->prev;
            if (n->prev != -1) ((Chunk*)(base + n->prev))->self = n->self;
        }
    }
    void Rewind();
};
struct Mark {
    GP(Chunk) node;
    GP(Mark) prev;
    GP(Mark) next;
    S32 top;
    S32 last;
    void Clear()
    {
        node = 0;
        prev = 0;
        next = 0;
        top = 0;
        last = -1;
    }
    Mark() { Clear(); }
    void Release()
    {
        if (node) {
            Pool* p = node->pool;
            if (this == p->marks) p->marks = prev;
            prev->next = next;
            if (next) next->prev = prev;
            node->~Chunk();
            p->Free(node);
            Clear();
        }
    }
    void Set(Pool* p)
    {
        Release();
        int off = p->top;
        Chunk* n = (Chunk*)p->Alloc(sizeof(Chunk));
        if (n) {
            fn_80181434(n, p);
            node = n;
            prev = p->marks;
            next = 0;
            top = p->top;
            last = off;
            p->marks->next = this;
            p->marks = this;
        }
    }
};
inline void Pool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
// Collision query classes: CStageEntity <- CQuery <- CQuerySeg (segment). Vtable pointers are plain members here.
struct Obj;
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; } };
struct Prim;
struct Ray;
static inline Vec3f& SelfV(Vec3f& v) { return v; }
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 lbl_803C5CAC;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405C28, lbl_80405BD8;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char lbl_80381640[], lbl_8037FC10[], lbl_80384B20[], lbl_80344E68[], lbl_80344E50[];
extern GP(Pool) lbl_80405754;                 // shape pool
extern F32 lbl_80405900, lbl_80405908;
}
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Obj) f28;
    GP(void) f2c;
    GP(char) vt;
    StageEntity(const Id16& i) {
        vt = lbl_80381640;
        id = i;
        f10 = lbl_80405BBC;
        f14 = lbl_80405BEC;
        f18 = lbl_80405BBC;
        f1c = lbl_80405BBC;
        f20 = lbl_80405BBC;
        f24 = 1;
        f28 = 0;
        f2c = 0;
    }
};
struct Filter {
    GP(char) vt;
    GP(Ray) ray;
    Filter() { vt = lbl_80344E68; ray = 0; }
    void SetRay(Ray* r) { ray = r; }
};
struct Targets : Chunk {
    char p14[4];
    S32 count; S32 f1c; GP(GP(Obj)) ids;
};
extern "C" Targets* fn_8021E898(Pool*, ...);     // array of the objects in the list, up to the first 0
struct Query;
struct QueryVt : StageEntity {
    QueryVt(const Id16& i) : StageEntity(i) { vt = lbl_8037FC10; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(Targets) targets;
    S32 owns;
    Mark mark;
    Query(const Id16& i) : QueryVt(i) {
        f10 |= lbl_80405BC8;
        targets = 0;
        owns = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
    }
    void SetTargets() {
        if (targets == 0) {
            f24 = 0;
            f28 = 0;
            return;
        }
        int n = targets->count;
        if (n > 1) {
            f24 = 1;
        } else {
            f24 = 0;
            if (n == 1) f28 = targets->ids[0];
            else f28 = 0;
        }
    }
    void FreeTargets() {
        if (owns) {
            mark.Release();
            if (targets) {
                Targets* t = targets;
                if (t->pool) {
                    t->~Targets();
                    t->pool->Free(t);
                } else
                    delete t;
            }
        }
    }
    void SetTarget(Obj* o) {
        FreeTargets();
        if (f34) {
            f28 = o;
            f24 = 0;
        }
        if (!o) {
            targets = 0;
            owns = 0;
        } else {
            targets = fn_8021E898(lbl_80405754, o, 0);
            Pool* p = lbl_80405754;
            owns = 1;
            mark.Set(p);
        }
    }
};
struct Bits {
    U32 v;
    Bits() {}
    void Set(U32 x, U32 mask) { v = (v & ~mask) | (x & mask); }
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
struct Ray {
    S32 type;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(Prim) prim;
    S32 f30;
    Vec3f hit;
    Ray() {
        type = 1;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        t1 = 1.0f;
        U32 f = 0;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, lbl_80406FC0, lbl_80406FD8);
        flags.v = f;
        f30 = 0;
    }
    void Init(U32 c, float a, float b) {
        t0 = a;
        t1 = b;
        flags.v = (flags.v & ~lbl_80406FD4) | (lbl_80406FBC & lbl_80406FD4);
        flags.v = (flags.v & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
        flags.v = (flags.v & ~lbl_80406FD8) | (c & lbl_80406FD8);
    }
    int IsSolid() const
    {
        U32 k = flags.v & lbl_80406FD8;
        return k == lbl_80406FC4 || k == lbl_80406FC8;
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
struct LineQueryVt : Query {
    LineQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B20; }
};
// Vertical line query.
struct LineQuery : LineQueryVt {
    Ray ray;
    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void SetBottom(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, 1.0f, 0.0f); }
    void UpFrom(const Vec3f& p) { SetBottom(p.y); SetXZ(p.x, p.z); }
    void Down(const Vec3f& p) { SetTop(p.y); SetXZ(p.x, p.z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    LineQuery(const Id16& i = lbl_803C5CAC) : LineQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
        ray.Init(lbl_80406FC4, 0.0f, lbl_80405908);
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
    void Destroy(int) asm("fn_80004020");         // destructor
    LineQuery* Self() { return this; }
    Ray& GetRay() { return ray; }
};
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
    Result(Pool* p) { pool = p; vt = lbl_80344E50; hits = 0; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result(p); }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free((Chunk*)n);
    } else
        Dtor(n, 3);
}



struct Index24 { U8 b[3]; int Get() const { return b[0] | (b[1] << 8) | (b[2] << 16); } };
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f operator-(const Vec3f& v) { return Neg(v); }
struct Tri {
    char p0[4];
    U16 mat;
    U8 surf;
    char p7;
    Vec3f normal;
    char p14[0x1f - 0x14];
    U8 table;
    Index24 color;
    U8 shade;
    Vec3f Normal() const { return normal; }
    int HasColor() const { int r = 1; if (shade == 0) r = 0; return r; }
    Vec3f Color() const;
    float Shade() const { return (float)(shade - 1) * (1.0f / 254.0f); }
};
extern "C" GP(Vec3f) lbl_803A85F4[];           // vertex colour tables
inline Vec3f Tri::Color() const { return lbl_803A85F4[table][color.Get()]; }
struct TriHit { GP(Tri) tri; Vec3f pos; };
struct Surface { char p0[0x58]; U16 mat; U8 surf; };
struct Prim {
    char p0[0x14];
    S32 type;
    char p18[4];
    GP(Surface) surface;
    char p20[0x34 - 0x20];
    TriHit tri;
    char p44[0x64 - 0x44];
    Vec3f pos4, nrm4;
    Vec3f pos1, nrm1;
    TriHit* GetTri() { if (!tri.tri) return 0; return &tri; }
};
struct TypeId { U32 value, mask; };
struct SurfMap {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    virtual void S10();
    virtual int Find(const Vec3f& p, const Vec3f& dir, int);
};
struct HitRec;
struct Sink { S32 f0; virtual void Put(HitRec*); };
struct ObjInfo { U16 f0, flags; };
struct Obj {
    U32 type; char p4[0x34 - 4];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(ObjInfo) info;
    char p84[0x98 - 0x84];
    GP(SurfMap) surfaces;
    char p9c[0x1fc - 0x9c];
    S32 kind;
    char p200[0x2a0 - 0x200];
    Vec3f f2a0;
    char p2ac[0x340 - 0x2ac];
    Vec3f probe;
    char p34c[0x3c0 - 0x34c];
    GP(Sink) sink;
    void Report(HitRec* h) { sink->Put(h); }
};
extern "C" TypeId lbl_803C5C6C[], lbl_803C5CFC[], lbl_803C5D1C[];
static inline U32 Type(Obj* o) { return o->type; }
static inline bool IsType(Obj* o, TypeId* t) { return (Type(o) & t->mask) == t->value; }
struct Touch { char p0[0x1c]; GP(Prim) prim; char p20[8]; GP(Touch) next; bool Is(Prim* p) const { return prim == p; } };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(Touch) touches; char p20[8]; GP(Hit) next;
};
struct HitRec {
    GP(Obj) obj;
    GP(Obj) sub;
    Vec3f pos, nrm;
    S16 mat;
    U8 surf;
    F32 t;
    GP(Prim) prim;
    GP(Hit) owner;
    S32 hasCol;
    F32 shade;
    Vec3f col;
    HitRec() { sub = 0; }
    Vec3f& Col() { return col; }
    Vec3f& Nrm() { return nrm; }
    void Copy(const HitRec& h) {
        sub = h.sub;
        pos = h.pos;
        nrm = h.nrm;
        mat = h.mat;
        surf = h.surf;
        t = h.t;
        prim = h.prim;
        hasCol = h.hasCol;
        shade = h.shade;
        col = h.col;
    }
    static Hit* FindOwner(Result* n, const Ray& r) {
        for (Hit* x = (Hit*)(void*)n->hits; x; x = x->next)
            for (Touch* y = x->touches; y; y = y->next)
                if (y->prim == r.prim) return x;
        return 0;
    }
    int Fill(Ray& r, Result* n) {
        if (!n) { sub = 0; return 0; }
        U32 mode = r.flags.v & lbl_80406FD8;
        if (mode == lbl_80406FCC) {
            int any = 1;
            sub = 0;
            if (!r.prim) any = 0;
            return any;
        }
        if (mode == lbl_80406FC0) {
            sub = 0;
            return 1;
        }
        if (!r.prim) { sub = 0; return 0; }
        owner = FindOwner(n, r);
        obj = owner->obj;
        t = r.t;
        prim = r.prim;
        Prim* p = prim;
        switch (p->type) {
        case 0: {
            TriHit* m = p->GetTri();
            sub = 0;
            pos = m->pos;
            nrm = m->tri->Normal();
            mat = m->tri->mat;
            surf = m->tri->surf;
            if (m->tri->HasColor()) {
                hasCol = 1;
                col = m->tri->Color();
                shade = m->tri->Shade();
            } else {
                Col().Set(0.0f, 0.0f, 0.0f);
                shade = 0.0f;
                hasCol = 0;
            }
            break;
        }
        case 1:
            pos = p->pos1;
            nrm = p->nrm1;
            if (IsType(obj, lbl_803C5C6C)) {
                Surface* s = p->surface;
                sub = 0;
                mat = s->mat;
                surf = s->surf;
            } else if (IsType(obj, lbl_803C5CFC)) {
                sub = obj;
                mat = -1;
                SurfMap* sm = sub->surfaces;
                if (!sm) surf = 0xff;
                else surf = sm->Find(pos, -Nrm(), -1);
            } else {
                sub = 0;
                mat = -1;
                surf = 0xff;
            }
            break;
        case 4:
            pos = p->pos4;
            nrm = p->nrm4;
            sub = 0;
            mat = -1;
            surf = 0xff;
            break;
        }
        return 1;
    }
};
struct Engine;
extern "C" {
extern GP(Engine) lbl_80405750;
void fn_8021D378(Engine*, Result*, Pool*, Query*);
}
struct Engine {
    S32 f0;
    Pool pool;
    Result* Find(Query* q)
    {
        Pool* p = &pool;
        Result* n = NewResult(p);
        if (!n) return 0;
        fn_8021D378(this, n, p, q);
        if (!n->hits) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
static inline int Cast(LineQuery& q, HitRec& h) { return h.Fill(q.GetRay(), lbl_80405750->Find(&q)); }
extern "C" float fn_80110A24(Obj*);          // height of the object
struct Shape { char p0[0x5c]; F32 scale; };
struct Phys { GP(Shape) shape; char p4[0x4c4]; S32 count; int Count() const { return count; } };
struct Point { F32 z, x; };
struct State {
    GP(Obj) pl; char p4[0x124];
    Phys phys;
    char p5f4[0x27e0 - 0x5f4];
    GP(Point) pts;
};
// Cast rays straight down from the top of the object at each point of its footprint polygon (pts, scaled by the shape)
// and hand the highest hit to the object's sink at +0x3c0.
extern "C" void fn_8013A7AC(State* s)
{
    lbl_80405750->pool.Rewind();
    HitRec best;
    HitRec h;
    LineQuery q;
    q.f1c = lbl_80405C28;
    q.SetTarget(s->pl);
    float top = s->pl->pos.y;
    top += fn_80110A24(s->pl);
    q.SetTop(top);
    best.pos.y = -10000.0f;
    best.surf = 0xff;
    for (int i = 0; i < s->phys.Count(); i++) {
        q.SetXZ(s->phys.shape->scale * s->pts[i].x + s->pl->pos.x, s->phys.shape->scale * s->pts[i].z + s->pl->pos.z);
        lbl_80405750->pool.Rewind();
        if (Cast(q, h) && !(h.pos.y <= best.pos.y)) best.Copy(h);
    }
    s->pl->Report(&best);
    q.Destroy(2);
}
