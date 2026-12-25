// ppcdiff-run: PPC_POKE=a1+0x918=0x49f42400,a1+0x24c=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x49f42400,a1+0x24c=0
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0x92200000,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0x92200000,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x934=1,a1+0x918=0,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=0,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40400000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=1,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=0,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=0,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x41200000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=1,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=0,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40466666 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=2,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0x447a0000,a1+0x24c=0,a1+0x934=2,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40400000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=1,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40466666 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0x447a0000,a1+0x24c=1,a1+0x934=2,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0x447a0000,a1+0x24c=1,a1+0x934=1,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x40466666 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=2,0x92106364=0x92200000,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=0,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x41200000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=1,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40400000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=1,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40466666 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=2,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x41200000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=1,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=1,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=2,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40400000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=1,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=1,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x41200000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=0,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=0,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=0,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40466666 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=0,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40400000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=1,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=1,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=1,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x41200000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0x447a0000,a1+0x24c=0,a1+0x934=1,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40466666 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0x447a0000,a1+0x24c=0,a1+0x934=2,0x92106364=0,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40466666 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=2,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x40466666 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=1,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x41200000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=2,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0x447a0000,a1+0x24c=0,a1+0x934=1,0x92106364=0x92200000,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=1,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x40400000;fn_8023BF5C:a1+8=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=1,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40466666 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=1,0x92106364=0x92200000,a1+0x8dc=5 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=2,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x3f8ccccd;fn_8023BF5C:a1+4=0x40000000;fn_8023BF5C:a1+8=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=1,a1+0x934=1,0x92106364=0x92200000,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0 PPC_AFTER=fn_8023BF5C:a1+0=0x41200000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x41200000 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,a1+0x918=0,a1+0x24c=0,a1+0x934=0,0x92106364=0,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0x4400 PPC_AFTER=fn_8023BF5C:a1+0=0x3f800000;fn_8023BF5C:a1+4=0x3fc00000;fn_8023BF5C:a1+8=0x40466666 PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct Creature;
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct Target {
    char pad0[0x34]; Vec3f pos; char pad40[0x80 - 0x40]; GP(Model) model; char pad84[0x21c - 0x84]; F32 m21c;
    char pad220[0x6364 - 0x220]; GP(Creature) holder; char pad6368[0x6374 - 0x6368]; S32 m6374;
    char pad6378[0x6534 - 0x6378]; F32 m6534, m6538;
    const Vec3f& Pos() const { return pos; }
};
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    char pad0[0x34]; Vec3f pos;            // +0x34
    Mtx33 rot; Vec3f vel;    // +0x64
    char pad70[0x10]; GP(Model) model;
    char pad84[0x24c - 0x84]; S32 m24c, m250;
    char pad254[0x410 - 0x254]; S32 m410;
    char pad414[0x4b0 - 0x414]; S32 m4b0;
    char pad4b4[0x4f0 - 0x4b4]; S32 gravityOff;   // +0x4f0
    char pad4f4[0x500 - 0x4f4]; S32 m500; char pad504[0x534 - 0x504]; F32 m534;
    S32 chargeHit; char pad53c[0x77c - 0x53c]; S32 hold;  // +0x77c
    char pad780[0x824 - 0x780]; S32 stance;
    char pad828[8]; F32 health; F32 m834, giveUp, m83c, far;  // +0x830
    char pad844[0x850 - 0x844]; F32 reach; // +0x850
    char pad854[0x868 - 0x854]; S32 m868;
    char pad86c[0x890 - 0x86c]; F32 respawn;
    char pad894[0x8dc - 0x894]; GP(void) effect;   // +0x8dc
    char pad8e0[8]; S32 sound1, sound2;    // +0x8e8
    char pad8f0[0x904 - 0x8f0]; S32 m904; GP(Target) target;
    Vec3f goal;                            // +0x90c
    F32 dist;                              // +0x918
    F32 yaw, turn;                         // +0x91c
    char pad924[4]; S32 state, prevState, m930, phase;   // +0x928
    char pad938[0x944 - 0x938]; S32 event; // +0x944
    char pad948[4]; S32 m94c; F32 stateTime;
    Vec3f effectPos; S32 running; F32 since, until;  // +0x954
    char pad96c[4]; S32 armed;             // +0x970
    char pad974[4]; Vec3f grab; F32 goalYaw;
    char pad988[8]; GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[0xc]; char ma84[0xac4 - 0xa84]; S32 mac4;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
int fn_8023B8C8(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void fn_800B65C8(Creature*, int);                       // set state
int fn_8023B99C(Target*, const char*);                  // node index by name
Vec3f fn_8023BF5C(Target*, int);                        // node world position
void* fn_80293088(const char*, Vec3f*, int, int, int, int, int, int, int);   // looping effect
int fn_800D7AF4(Creature*, float, float, float, float);
void fn_802066D8(Creature*, float);
void fn_8020B34C(Creature*);
int fn_802ABEEC(Model*, int);
int fn_80294BF0(void*);
void fn_800939F8(Creature*, int);
void* fn_8023B9D0(Creature*, int);                      // node by index
char* fn_8028646C(Creature*, Target*, void*, int, float, float);
void fn_8028775C(char*);
void fn_8029B57C(Model*, int);
float fn_800D3B44(Creature*);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float DistSq(const Vec3f& a, const Vec3f& b) { return LenSq((a - b).Ref()); }
// Approach/grab state of an actor around the target object (+0x908): compute the pull velocity (+0x64) toward the
// target's grab point (+0x978), by phase (+0x934): 0 spawn the approach effect, 1 once close enough and the target is
// free, take hold of it (fn_8028646C), otherwise release when it has gone out of range.
extern "C" void fn_800C08D8(Creature* p)
{
    if (!(p->dist <= 1000000.0f)) {
        if (p->m24c) p->m24c = 0;
        fn_800B65C8(p, 1);
        return;
    }
    int id = fn_8023B99C(p->target, "head");
    p->grab = fn_8023BF5C(p->target, id);
    Vec3f d = p->grab - p->Pos();
    Vec3f v = d;
    float dy = Y(d);
    SetY(d, 0.0f);
    if (!(dy > 0.0f) && !(LenSq(d) >= 0.64000005f)) {
        v.Normalize();
        v *= 20.0f;
        p->SetVel(v);
    } else {
        Zero(v);
        SetY(v, -20.0f);
        p->SetVel(v);
    }
    switch (p->phase) {
    case 2: break;
    case 0:
        p->effect = fn_80293088("PufferTrail", &p->pos, 0, 0, 0, 0, 0, 0, -1);
        fn_800D7AF4(p, 1.0f, 0.25f, 1.0f, -100.0f);
        fn_802066D8(p, 0.0f);
        fn_800B6808(p, 1);
        p->m250 = 1;
        p->m24c = 1;
        fn_8020B34C(p);
        break;
    case 1:
        if (!(DistSq(p->pos, p->grab) >= 0.1f)) {
            if (p->target->holder == 0) {
                if ((S16)fn_802ABEEC(p->target->model, 0) == 0x4400) {
                    Zero(v);
                    SetY(v, -20.0f);
                    p->SetVel(v);
                    break;
                }
                Zero(v);
                p->SetVel(v);
                if (p->effect) fn_80294BF0(p->effect);
                p->hold = 0xd;
                fn_800939F8(p, 1);
                fn_8023B8C8(p, 0x500, 0, 0, 0);
                p->trail = fn_8028646C(p, p->target, fn_8023B9D0(p, id), 1, 0.0f, 0.0f);
                fn_8028775C(p->trail);
                p->target->m6534 = 0.1f;
                p->target->m6538 = 0.1f;
                p->target->m6374 = 0;
                p->target->holder = p;
                p->m904 = 1;
                fn_8029B57C(p->model, 0);
                Zero(v);
                p->SetVel(v);
                fn_800D7AF4(p, 1.0f, 1.0f, 1.0f, -100.0f);
                fn_800B65C8(p, 0x10);
                if (p->m24c) p->m24c = 0;
                break;
            }
        }
        if (fn_800D3B44(p) > 0.1f) break;
        Zero(v);
        p->SetVel(v);
        if (p->effect) fn_80294BF0(p->effect);
        fn_800B65C8(p, 0xf);
        if (p->m24c) p->m24c = 0;
        break;
    }
}
