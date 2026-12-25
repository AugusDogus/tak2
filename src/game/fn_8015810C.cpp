// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=0,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=0,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=0,a1+0x12c=1
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=0,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=0,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=0,a1+0x12c=0
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=1,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=1,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=1,a1+0x12c=2
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=1,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=1,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=1,a1+0x12c=0
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=1,a1+0x12c=0
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=0,a1+0x12c=0
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=3,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=3,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=0,a1+0x12c=1
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=3,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=3,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=0,a1+0x12c=1
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=4,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=4,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=1,a1+0x12c=1
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=4,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=4,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=0,a1+0x12c=2
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=5,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=5,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=0,a1+0x12c=0
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=5,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0x92800000;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=5,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=1,a1+0x12c=1
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=6,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=6,a1+0x118=5,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=0,a1+0x12c=2
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=6,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000  PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x40a00000 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=6,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x92650008=0x00004801,a1+0x120=0,a1+0x12c=2
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0x92680000,fn_8020C018=1  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=0,0x92680390=0x7f7f0906,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0x92680000,fn_8020C018=0  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=0,0x92680390=0x40000000,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0x92680000,fn_8020C018=0  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=1,0x92680390=0x40000000,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0,fn_8020C018=0  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=0,0x92680390=0x7f7f0906,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0,fn_8020C018=0  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=0,0x92680390=0x40000000,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0x92680000,fn_8020C018=1  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=1,0x92680390=0x40000000,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0x92680000,fn_8020C018=1  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=1,0x92680390=0x7f7f0906,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0x92680000,fn_8020C018=1  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=0,0x92680390=0x7f7f0906,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0x92680000,fn_8020C018=1  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=0,0x92680390=0x40000000,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0,fn_8020C018=0  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=1,0x92680390=0x40000000,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0x92680000,fn_8020C018=0  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=1,0x92680390=0x40000000,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_802ABAD4=0x92680000,fn_8020C018=1  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=2,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x9268025c=0,0x92680390=0x7f7f0906,0x92680080=0x92690000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_8021467C=0x926a0000  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=1,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,a1+0x120=0,a1+0x12c=0
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_8021467C=0x926a0000  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=1,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,a1+0x120=1,a1+0x12c=1
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_8021467C=0x926a0000  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=1,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,a1+0x120=0,a1+0x12c=2
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_8021467C=0x926a0000  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=1,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,a1+0x120=1,a1+0x12c=0
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_8021467C=0x926a0000  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=1,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,a1+0x120=0,a1+0x12c=1
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000 PPC_RET=fn_8021467C=0x926a0000  PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=1,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,a1+0x120=1,a1+0x12c=2
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=4,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x926102a4=0x44fa0000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=4,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x926102a4=0xc1100000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=3,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x926102a4=0x3f000000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=3,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x926102a4=0x40e00000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=3,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x926102a4=0xc0400000
// ppcdiff-run: PPC_VRET=1 PPC_ARGS=a1=0x92500000   PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,a1+0x11c=4,a1+0x118=65707,a1+0=0x92600000,a1+0x114=0x92610000,a1+0xf0=0x92620000,0x92600080=0x92630000,0x92610080=0x92640000,0x926300f0=0x92650000,0x926003e4=0x92660000,0x92605bc4=0x92670000,0x926102a4=0x40400000
// ppcdiff-run: PPC_FEWVALS=3 PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
// Proved by fn_8000CE64: downward ray query with DefaultRay, RayFrom(height) and `q.f14 = lbl_80405BF4 | lbl_80405BCC`.
// Needs port/types.h and math/vec.h.
// Collision queries on the stack.
struct Pool;
struct Mark;
struct Chunk { GP(Pool) pool; S32 prev, self, end; };   // block header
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
};
inline void Pool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
extern "C" {
extern char lbl_80344E50[], lbl_80344E68[], lbl_80381640[], lbl_8037FC10[], lbl_80384B20[];
}
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Pool* p) throw() { return p->Alloc(n); }
    Result(Pool* p) { hits = 0; vt = lbl_80344E50; pool = p; }
    Result() { pool = 0; hits = 0; vt = lbl_80344E50; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result; }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free((Chunk*)n);
    } else
        Dtor(n, 3);
}
struct Flags {
    U32 v;
    Flags() { v = 0; }
    Flags(U32 x) { v = x; }
    void Insert(U32 val, U32 mask) { v = (v & ~mask) | (val & mask); }
};
struct Bits {                 // collision layers
    S32 v;
    Bits() {}
    Bits(const Bits& o) { v = o.v; }
    Bits& operator=(const Bits& o) { v = o.v; return *this; }
    void operator|=(const Bits& o) { v |= o.v; }
    Bits operator|(const Bits& o) const { Bits r(*this); r.v |= o.v; return r; }
};
struct EntityId { S32 a, b, c, d; EntityId& operator=(const EntityId& o) { a = o.a; b = o.b; c = o.c; d = o.d; return *this; } };
extern "C" {
extern EntityId lbl_803C5CAC;
extern Bits lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BF4, lbl_80405BCC;
extern U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4;
extern U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern F32 lbl_80405900, lbl_80405908;
struct World;
extern GP(World) lbl_80405750;
struct Entity;
void fn_8021D378(World*, Result*, Pool*, Entity*);
void fn_80004020(void*, int);
}
struct Shape;
struct ShapeList { char pad[0x18]; S32 count; S32 f1c; GP(GP(Shape)) items; };
struct Entity {
    EntityId id;
    Bits f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Shape) f28;
    GP(Shape) f2c;
    GP(void) vt;
    Entity(const EntityId& i, void* table)
    {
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
        vt = table;
    }
};
struct Filter {
    GP(void) vt;
    GP(Shape) shape;
    Filter() { vt = lbl_80344E68; shape = 0; }
    void Set(Shape* s) { shape = s; }
};
struct Query : Entity {
    S32 f34;
    Filter filter;
    GP(ShapeList) list;
    S32 owned;
    Mark mark;
    Query(void* table) : Entity(lbl_803C5CAC, lbl_8037FC10)
    {
        f10 |= lbl_80405BC8;
        list = 0;
        owned = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
        vt = table;
    }
    void Update()
    {
        if (!list) {
            f24 = 0;
            f28 = 0;
        } else {
            int n = list->count;
            if (n > 1) {
                f24 = 1;
            } else {
                f24 = 0;
                if (n == 1) f28 = list->items[0];
                else f28 = 0;
            }
        }
    }
    void SetShape(Shape* s)
    {
        f24 = 0;
        f34 = 1;
        f2c = s;
        filter.Set(s);
    }
    void Destroy(int) asm("fn_80004020");
};
static inline void SetBits(U32& f, U32 v, U32 m) { f = (f & ~m) | (v & m); }
static inline U32 Ins(U32 f, U32 v, U32 m) { return (f & ~m) | (v & m); }
static inline U32 DefaultFlags()
{
    U32 v = Ins(0, lbl_80406FBC, lbl_80406FD4);
    v = Ins(v, lbl_80406FAC, lbl_80406FD0);
    return Ins(v, lbl_80406FC0, lbl_80406FD8);
}
struct Shape {
    S32 kind;
    Vec3f start, dir;
    U32 flags;
    F32 lo, hi;
    char pad[8];
    S32 hit;
    Vec3f point;
    Shape()
    {
        kind = 1;
        start.Set(0.0f, 0.0f, 0.0f);
        dir.Set(1.0f, 0.0f, 0.0f);
        lo = 0.0f;
        hi = 1.0f;
        flags = DefaultFlags();
        hit = 0;
    }
};
struct QueryXZ : Query {
    Shape shape;
    QueryXZ() : Query(lbl_80384B20)
    {
        SetShape(&shape);
    }
};
// start and direction of the ray; `s` and `d` are the shape's own vectors, bound once by the caller
static inline void PutDown(Vec3f& s, Vec3f& d, float x, float y, float z, float a, float b, float c)
{
    s.y = y;
    d.Set(a, b, c);
    s.x = x;
    s.z = z;
}
static inline void DefaultRay(Vec3f& s, Vec3f& d, F32& lo) { s.y = lbl_80405900; d.Set(0.0f, -1.0f, 0.0f); lo = 0.0f; s.x = 0.0f; s.z = 0.0f; }
static inline void RayFrom(Vec3f& s, Vec3f& d, const Vec3f& p, float up) { PutDown(s, d, p.x, p.y + up, p.z, 0.0f, -1.0f, 0.0f); }
struct World {
    S32 f0;
    Pool pool;
    Result* Find(Entity* q)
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
static inline Result* Cast(Entity* q) { lbl_80405750->pool.Rewind(); return lbl_80405750->Find(q); }

struct RideState { S32 w[8]; };
struct Ride { char pad[4]; virtual void Set(RideState* st); virtual void Get(RideState* st); };
struct Clip { char p0[0xa]; S16 id; };
struct Model {
    char p0[0xf0];
    GP(Clip) clip;                       // +0xf0
    char pf4[0x14];
    U16 f108;
};
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    Mtx33 rot;                           // +0x40
    Vec3f vel;                           // +0x64
    char p70[0x10];
    GP(Model) model;                     // +0x80
    char p84[0x1c];
    GP(void) shadow;                     // +0xa0
    char pa4[0x138];
    U32 f1dc;
    char p1e0[0x7c];
    S32 hasGoal;                         // +0x25c
    char p260[0x44];
    F32 heading;                         // +0x2a4
    char p2a8[0x2c];
    F32 gravity;                         // +0x2d4
    char p2d8[0x94];
    F32 yaw;                             // +0x36c
    char p370[0x10];
    Vec3f goal;                          // +0x380
    F32 goalSpeed, goalTime;             // +0x38c, +0x390
    char p394[0x50];
    GP(Ride) ride;                       // +0x3e4
    char p3e8[0x57dc];
    GP(char) cameras;                    // +0x5bc4
    void GetRide(RideState* r) { ride->Get(r); }
    void SetRide(RideState* r) { ride->Set(r); }
    const Vec3f& Pos() const { return pos; }
};
struct Control {
    char p0[0x27e4];
    S32 mode;                            // +0x27e4
    F32 scale, yaw, rate;
    S32 turnMode;                        // +0x27f4
    F32 speed, heading;
    char p2800[0x44];
    Vec3f home;                          // +0x2844
    void SetFacing(float y, float r, float s) { mode = 0; yaw = y; rate = r; scale = s; }
    void Coast(float v) { turnMode = 0; speed = v; }
};
struct Camera { char p0[0x164]; F32 dist; };
struct Bounce {
    GP(Actor) owner;
    char p4[0xec];
    GP(Control) ctl;                     // +0xf0
    char pf4[0x1c];
    F32 camDist;                         // +0x110
    GP(Actor) pad;                       // +0x114
    S32 event;                           // +0x118
    S32 state;                           // +0x11c
    S32 f120;
    F32 timer;                           // +0x124
    F32 fall;
    S32 grade;                           // +0x12c
};
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // pi / 180
void fn_80239CBC(void*);
void fn_80130734(Control*);
char* fn_802ABAD4(Model*, int, const char*);         // model property (number or object)
int fn_8020C018(Actor*);
void fn_8010F474(Actor*, Vec3f*, float);     // in a2=3
void fn_8010F330(Actor*, Vec3f*, float);     // in a2=3
void fn_800FE834(Camera*, int, float);
float fn_801B6C00(float, float, float);
void fn_80135FC0(Control*, float);
void fn_801187FC(Actor*, int, int, int, int, int);
void fn_8029D624(Model*, int);
Camera* fn_8021467C(void*, int);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline bool HasProp(Actor* o, const char* name) { return fn_802ABAD4(o->model, 3, name) ? 1 : 0; }
static inline float Height(Bounce* s)
{
    if (s->f120 == 0) {
        switch (s->grade) {
        case 2: return 12.0f;
        case 1: return 8.0f;
        case 0:
        default: return 4.0f;
        }
    } else {
        switch (s->grade) {
        case 2: return 14.0f;
        case 1: return 10.0f;
        case 0:
        default: return 6.0f;
        }
    }
}
// Catapult / trampoline ride state: per-frame update (2 to 4 drop the shadow while off the pad, 1 the bounce arc,
// 5 slide down to the ground), then the pending animation event (0x100ab) starts the next phase.
extern "C" void fn_8015810C(Bounce* s, float dt)
{
    switch (s->state) {
    case 2:
    case 3:
    case 4:
        if (LenSq(s->owner->pos - s->pad->Pos()) > 0.25f) fn_80239CBC(s->owner->shadow);
        s->owner->model->f108 = s->pad->model->f108;
        break;
    case 1: {
        s->timer += dt;
        float h = s->timer * s->timer * 29.38775062561035f - s->timer * 6.857142925262451f;
        s->owner->pos.y = s->pad->pos.y + 0.6f + h;
        break;
    }
    case 5: {
        if (s->owner->model->clip->id != 0x4801) {
            s->state = 0;
            fn_80130734(s->ctl);
            break;
        }
        PORT_TEMP0(QueryXZ, q);
        q.Update();
        Vec3f& st = q.shape.start;
        Vec3f& di = q.shape.dir;
        q.shape.hi = lbl_80405908;
        DefaultRay(st, di, q.shape.lo);
        SetBits(q.shape.flags, lbl_80406FBC, lbl_80406FD4);
        SetBits(q.shape.flags, lbl_80406FAC, lbl_80406FD0);
        SetBits(q.shape.flags, lbl_80406FC4, lbl_80406FD8);
        q.f14 = lbl_80405BF4;
        RayFrom(st, di, s->owner->pos, 1.0f);
        if (Cast(&q)) {
            float y = q.shape.point.y;
            s->owner->pos.y = y;
        }
        s->timer += dt;
        float v = 3.0f - s->timer * 3.0f;
        if (!(v >= 0.0f)) v = 0.0f;
        s->ctl->Coast(v);
        q.Destroy(2);
        break;
    }
    }
    if (s->event == 0x100ab) {
        switch (s->state) {
        case 2: {
            s->owner->pos.Set(-0.5f, 2.2f, 0.5f);
            s->owner->pos = s->owner->pos * s->pad->rot + s->pad->pos;
            s->ctl->home = s->owner->pos;
            s->owner->yaw = s->pad->heading;
            s->ctl->SetFacing(s->owner->yaw, 0.0f, 1.0f);
            fn_80239CBC(s->owner->shadow);
            fn_801187FC(s->owner, 0x4800, 1, 0, 0, 1);
            Actor* tgt;
            if (HasProp(s->pad, "bPermanentTrampoline"))
                tgt = s->pad;
            else {
                Actor* hive = (Actor*)fn_802ABAD4(s->pad->model, 3, "pBeehive");
                tgt = (Actor*)fn_802ABAD4(hive->model, 3, "pDeadTree");
            }
            if (tgt && tgt->hasGoal) {
                bool timed = false;
                if (fn_8020C018(tgt)) timed = tgt->goalTime != 3.39e38f;
                if (timed)
                    fn_8010F474(s->owner, &tgt->goal, tgt->goalTime);
                else
                    fn_8010F330(s->owner, &tgt->goal, tgt->goalSpeed);
            } else {
                PORT_TEMP(Vec3f, v)(0.0f, 0.0f, 10.0f);
                v = v * s->pad->rot + s->pad->pos;
                fn_8010F474(s->owner, &v, 2.0f);
            }
            PORT_TEMP0(RideState, r);
            s->owner->GetRide(&r);
            r.w[5] = 1;
            s->owner->SetRide(&r);
            s->state = 0;
            break;
        }
        case 1: {
            Camera* cam = fn_8021467C(s->owner->cameras + 0x70, 10);
            s->camDist = cam->dist;
            fn_800FE834(cam, 0, 5.0f);
            float h = Height(s);
            Vec3f& vel = s->owner->vel;
            vel.Set(0.0f, fn_801B6C00(0.0f, h - (s->owner->pos.y - s->pad->pos.y), -s->owner->gravity), 0.0f);
            fn_80130734(s->ctl);
            s->owner->f1dc |= 2;
            s->state = 0;
            break;
        }
        case 3:
        case 4:
            s->owner->pos.Set(0.0f, 0.0f, -1.0f);
            if (s->state == 4) s->owner->pos.x = -s->owner->pos.x;
            s->owner->pos = s->owner->pos * s->pad->rot + s->pad->pos;
            s->ctl->home = s->owner->pos;
            s->owner->yaw = s->pad->heading + lbl_80406F68;
            if (s->state == 4)
                s->owner->yaw += lbl_80406F88 * 45.0f;
            else
                s->owner->yaw += lbl_80406F88 * -45.0f;
            s->owner->yaw = WrapPi(s->owner->yaw);
            fn_80239CBC(s->owner->shadow);
            fn_8029D624(s->owner->model, 1);
            fn_801187FC(s->owner, 0x4801, 1, 0, 0, 1);
            s->state = 5;
            s->timer = 0.0f;
            s->ctl->Coast(3.0f);
            break;
        case 5:
            break;
        }
    }
    s->event = 0;
    fn_80135FC0(s->ctl, dt);
}
