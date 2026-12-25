// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x9210032c=0,a1+0x14=0,a1+0xb4=8,a1+0x13c=1 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x3dcccccd
// ppcdiff-run: PPC_POKE=a1+0x10=0x92100000,0x9210032c=1,a1+0x14=0,a1+0xb4=8,a1+0x13c=0 PPC_AFTER=fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x3dcccccd
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=0,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x41a00000;fn_800F647C:a2+0=0x41f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=4,a1+0x14=0x200 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=4,a1+0x14=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0x41a00000;fn_800F647C:a2+0=0x40000000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=0,a1+0x14=0x200 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x41a00000;fn_800F647C:a2+0=0x43480000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=0,a1+0x14=0x8000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800F647C:a2+0=0x41f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=0,a1+0x14=0x200 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x41a00000;fn_800F647C:a2+0=0x40000000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=4,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800F647C:a2+0=0x43480000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=4,a1+0x14=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x41a00000;fn_800F647C:a2+0=0x43480000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=0,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x41a00000;fn_800F647C:a2+0=0x43480000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=4,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x41a00000;fn_800F647C:a2+0=0x41f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=0,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x41a00000;fn_800F647C:a2+0=0x41f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,a1+0xb4=0,0x9210032c=4,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=5,a1+0x14=0x40 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=5,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc2f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=6,a1+0x14=0x200 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x40000000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0x200 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x40000000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x41f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=5,a1+0x14=0x200 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x41f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=5,a1+0x14=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x41200000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=5,a1+0x14=0x100000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x41200000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=6,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x40000000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=6,a1+0x14=0x100000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x41f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=6,a1+0x14=0x200 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=6,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x40000000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=6,a1+0x14=0x200 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0x40 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc2f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.01 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=5,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x41f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=6,a1+0x14=0x1000000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x41200000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0x40 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc2f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0x100000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x41f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0x200 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210036c=0,a1+0xb4=0,0x9210032c=4,a1+0x14=0x100000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x40000000
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x1000000,a1+0xb4=8,a1+0x13c=0,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc3c80000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=2,a1+0x14=0,a1+0xb4=0,a1+0x13c=0,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0xc2f00000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=2,a1+0x14=0x200,a1+0xb4=4,a1+0x13c=1,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0xc3c80000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x8000,a1+0xb4=4,a1+0x13c=0,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc3c80000
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=2,a1+0x14=0x1000000,a1+0xb4=4,a1+0x13c=1,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc2f00000
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x180000,a1+0xb4=8,a1+0x13c=0,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x42f00000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=1,a1+0x14=0,a1+0xb4=8,a1+0x13c=1,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc2f00000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=1,a1+0x14=0x4000200,a1+0xb4=0,a1+0x13c=1,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0x1000000,a1+0xb4=4,a1+0x13c=0,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x43700000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x4000000,a1+0xb4=8,a1+0x13c=1,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0x200,a1+0xb4=8,a1+0x13c=0,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=4,a1+0x14=0,a1+0xb4=8,a1+0x13c=1,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x42f00000
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x4000200,a1+0xb4=8,a1+0x13c=0,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0xc2f00000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x4000200,a1+0xb4=4,a1+0x13c=0,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc3c80000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x4000200,a1+0xb4=0,a1+0x13c=1,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x43c80000
// ppcdiff-run: PPC_ARGS=f1=-200.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x4000000,a1+0xb4=8,a1+0x13c=0,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x1000000,a1+0xb4=4,a1+0x13c=1,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x43c80000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=-200.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=4,a1+0x14=0,a1+0xb4=4,a1+0x13c=0,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x43700000
// ppcdiff-run: PPC_ARGS=f1=-200.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=4,a1+0x14=0x180000,a1+0xb4=8,a1+0x13c=1,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x43c80000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0x1000000,a1+0xb4=8,a1+0x13c=1,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0,a1+0x14=0x5000000,a1+0xb4=8,a1+0x13c=0,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc2f00000
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0,a1+0x14=0x8000,a1+0xb4=0,a1+0x13c=1,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x42b40000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0,a1+0xb4=0,a1+0x13c=1,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0x42f00000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x4000200,a1+0xb4=8,a1+0x13c=1,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc3c80000
// ppcdiff-run: PPC_ARGS=f1=-200.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=1,a1+0x14=0,a1+0xb4=0,a1+0x13c=0,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x43c80000
// ppcdiff-run: PPC_ARGS=f1=-200.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0,a1+0x14=0x180000,a1+0xb4=4,a1+0x13c=1,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x42b40000
// ppcdiff-run: PPC_ARGS=f1=100.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x4000000,a1+0xb4=0,a1+0x13c=0,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc3c80000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=4,a1+0x14=0x4000200,a1+0xb4=0,a1+0x13c=0,a1+0x258=1 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x42f00000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x4000200,a1+0xb4=0,a1+0x13c=0,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800F647C:a2+0=0xc2f00000
// ppcdiff-run: PPC_ARGS=f1=-200.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=1,a1+0x14=0x4000000,a1+0xb4=8,a1+0x13c=1,a1+0x258=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800F647C:a2+0=0x47c35000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0x1000000,a1+0xb4=4,a1+0x13c=0,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0;fn_800F647C:a2+0=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0x180000,a1+0xb4=0,a1+0x13c=1,a1+0x258=0,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0;fn_800F647C:a2+0=0x43700000
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x180000,a1+0xb4=0,a1+0x13c=0,a1+0x258=0,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0x1000000,a1+0xb4=8,a1+0x13c=1,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0;fn_800F647C:a2+0=0x40400000
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0x4000200,a1+0xb4=0,a1+0x13c=1,a1+0x258=0,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=4,a1+0x14=0x4000000,a1+0xb4=4,a1+0x13c=1,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x4000000,a1+0xb4=8,a1+0x13c=0,a1+0x258=1,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0;fn_800F647C:a2+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x4000200,a1+0xb4=4,a1+0x13c=0,a1+0x258=0,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0xc0000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x4000000,a1+0xb4=4,a1+0x13c=1,a1+0x258=0,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x43700000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0x180000,a1+0xb4=4,a1+0x13c=0,a1+0x258=0,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x42b40000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0,a1+0xb4=4,a1+0x13c=0,a1+0x258=1,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x4000200,a1+0xb4=8,a1+0x13c=0,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=1,a1+0x14=0,a1+0xb4=8,a1+0x13c=0,a1+0x258=1,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x43700000
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x4000200,a1+0xb4=0,a1+0x13c=1,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0;fn_800F647C:a2+0=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0,a1+0x14=0x1000000,a1+0xb4=0,a1+0x13c=1,a1+0x258=0,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0;fn_800F647C:a2+0=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x200,a1+0xb4=8,a1+0x13c=1,a1+0x258=0,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x42b40000
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x4000000,a1+0xb4=0,a1+0x13c=0,a1+0x258=0,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=2,a1+0x14=0x180000,a1+0xb4=8,a1+0x13c=0,a1+0x258=0,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=2,a1+0x14=0x4000200,a1+0xb4=8,a1+0x13c=0,a1+0x258=1,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0,a1+0x14=0x1000000,a1+0xb4=4,a1+0x13c=0,a1+0x258=1,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=1,a1+0x14=0,a1+0xb4=0,a1+0x13c=1,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0;fn_800F647C:a2+0=0
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=2,a1+0x14=0x4000000,a1+0xb4=0,a1+0x13c=0,a1+0x258=0,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=1.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0,a1+0x14=0x180000,a1+0xb4=4,a1+0x13c=1,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0;fn_800F647C:a2+0=0xc0000000
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0x4000200,a1+0xb4=0,a1+0x13c=0,a1+0x258=0,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x42b40000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=2,a1+0x14=0x1000000,a1+0xb4=0,a1+0x13c=1,a1+0x258=0,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=4,a1+0x14=0x8000,a1+0xb4=8,a1+0x13c=1,a1+0x258=0,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0xc0000000
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0,a1+0xb4=4,a1+0x13c=1,a1+0x258=0,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x43700000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0x1000000,a1+0xb4=4,a1+0x13c=0,a1+0x258=0,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x42b40000
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x200,a1+0xb4=8,a1+0x13c=1,a1+0x258=0,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0;fn_800F647C:a2+0=0x42b40000
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0,a1+0x14=0x8000,a1+0xb4=4,a1+0x13c=1,a1+0x258=1,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x43700000
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=4,a1+0x14=0x4000000,a1+0xb4=4,a1+0x13c=0,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x42b40000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0xa,a1+0x14=0x200,a1+0xb4=8,a1+0x13c=1,a1+0x258=0,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x40400000
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=4,a1+0x14=0x200,a1+0xb4=0,a1+0x13c=1,a1+0x258=0,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x42b40000
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=5,a1+0x14=0x200,a1+0xb4=0,a1+0x13c=0,a1+0x258=1,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x40400000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=2,a1+0x14=0,a1+0xb4=8,a1+0x13c=0,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0xc0000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=1,a1+0x14=0x4000000,a1+0xb4=8,a1+0x13c=1,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x42b40000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=4,a1+0x14=0,a1+0xb4=4,a1+0x13c=0,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=0.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=6,a1+0x14=0,a1+0xb4=0,a1+0x13c=1,a1+0x258=1,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=1;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0x40000000;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=3.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=2,a1+0x14=0,a1+0xb4=8,a1+0x13c=1,a1+0x258=1,a1+0xe0=0 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0x3f800000;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x40a00000;fn_800F647C:a2+0=0x3f800000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=f1=-2.0 PPC_POKE=a1+0x10=0x92100000,0x9210032c=0,a1+0x14=0x8000,a1+0xb4=8,a1+0x13c=0,a1+0x258=1,a1+0xe0=0x3f800000 PPC_AFTER=fn_800F65B0:a4+0=0;fn_800FC7D0:a1+0=0;fn_800FC7D0:a1+8=0;fn_800FC7D0:a1+4=0x3dcccccd;fn_800F647C:a2+0=0x42b40000 PPC_FEWVALS=3
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1 PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct Part { char p0[0x60]; S32 kind; };
struct PartList {
    GP(Part) p[1];
    GP(Part)& operator[](int i) { return p[i]; }
};
struct Target {
    char p0[0x34];
    Vec3f pos;
    char p40[0x64 - 0x40];
    PORT_TEMP0(Vec3f, vel);
    char p70[0x32c - 0x70];
    S32 state;
    char p330[0x36c - 0x330];
    F32 heading;
    char p370[0x40c - 0x370];
    PartList parts;                      // by state
};
struct FollowCamera {
    char p0[0x10];
    GP(Target) target;
    U32 flags;
    char p18[0x28 - 0x18];
    F32 lastYaw;
    char p2c[4];
    Vec3f pos;
    char p3c[0x48 - 0x3c];
    Vec3f anchor;
    char p54[0xb4 - 0x54];
    S32 mode;
    char pb8[0xe0 - 0xb8];
    F32 turn;
    char pe4[0x13c - 0xe4];
    S32 grounded, hold;
    char p144[0x258 - 0x144];
    S32 f258;
};
extern "C" {
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F88, lbl_80406F8C;   // pi, 2 pi, degrees to radians and back
void fn_800F65B0(FollowCamera*, int, Part*, S32*);
void fn_800FC7D0(Vec3f*);
void fn_800FC4F8(FollowCamera*);
int fn_800F647C(Vec3f*, F32*, float, float);
void fn_800FED44(FollowCamera*, float);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Yaw of the follow camera: writes to *out the new yaw, turned from `cur` toward the heading of `at` by at most a
// speed limit chosen from the size of the turn, the target's speed and the state flags. In mode 4 (target stands
// still) the last yaw is kept until the target moves away from the anchor.
extern "C" void fn_800F6634(FollowCamera* c, Vec3f* at, float cur, F32* out, float dt)
{
    U32 old = c->flags;
    c->flags = old & ~0x8000;
    c->hold = 0;
    if (old & 0x800000) {
        *out = cur;
        return;
    }
    int state = c->target->state;
    fn_800F65B0(c, state, c->target->parts[state], &c->hold);
    PORT_TEMP0(F32, yaw);
    PORT_TEMP0(Vec3f, vel);
    vel = c->target->vel;
    Vec3f& v = vel;
    fn_800FC7D0(&v);
    float speed = vel.Length();
    if (!(c->flags & 0x1000000)) {
        if ((c->mode & 8) && state != 4 && state != 6 && state != 5 && state != 10 && state != 2) {
            if ((vel.x == 0.0f && v.z == 0.0f && __builtin_fabsf(v.y) < 0.3f && c->grounded)
                || (state == 6 && c->target->parts[c->target->state]->kind == 6)) {
                c->anchor = c->target->pos;
                c->mode &= ~8;
                c->mode |= 4;
                *out = c->lastYaw;
                return;
            }
        } else if (c->mode & 4) {
            Vec3f pos = c->target->pos;
            Vec3f d;
            if (c->turn != 0.0f) {
                fn_800FC4F8(c);
                c->turn = 0.0f;
            }
            d = pos - c->anchor;
            if (d.x * d.x + d.z * d.z > 0.1f * 0.1f || __builtin_fabsf(d.y) > 2.25f || state == 10 || state == 4 || state == 6
                || state == 2 || state == 5) {
                c->mode |= 8;
                c->mode &= ~4;
                *out = c->lastYaw;
                return;
            }
            *out = c->lastYaw;
            return;
        }
    }
    if (state == 4) {
        if (!c->hold) cur = c->target->heading * lbl_80406F8C;
    } else if (state == 5) {
        cur += 15.0f;
    }
    fn_800F647C(&c->pos, &yaw, at->x, at->z);
    float turn = yaw - cur;
    turn = WrapPi(turn * lbl_80406F88) * lbl_80406F8C;
    float size = __builtin_fabsf(turn);
    if (!(size < 220.0f) && !(c->flags & 0x200)) {
        fn_800FED44(c, 29.0f);
        if (!c->f258) c->flags |= 0x8000;
    } else if (size < 2.0f && (c->flags & 0x4000000)) {
        c->flags &= ~0x5000000;
    }
    float slow, top;
    if (c->hold) {
        slow = 30.0f;
        top = 75.0f;
    } else {
        slow = 190.0f;
        top = 2.0f;
    }
    float rate, k;
    if ((state != 4 || c->hold) && state != 6 && state != 5) {
        if (speed > 10.0f || size < slow || (c->flags & 0x1000200)) {
            if (!(c->flags & 0x1000000)) {
                if (size < slow) {
                    k = size / slow;
                    rate = top * k;
                    if (rate > top) rate = top;
                } else {
                    rate = top;
                }
            } else {
                rate = 140.0f;
            }
        } else if (c->flags & 0x8000) {
            rate = 0.0f;
        } else {
            rate = top;
        }
    } else {
        if (c->flags & 0x200) {
            rate = 0.0f;
        } else if ((size < 90.0f || (c->flags & 0x1000000)) && state != 6 && state != 5) {
            if (state != 6) {
                k = size * (1.0f / 90.0f);
                if (!(k >= 0.2f)) k = 0.2f;
            } else {
                k = 2.0f;
            }
            rate = top * k * k;
            if (rate > 160.0f) rate = 160.0f;
        } else if (c->flags & 0x180040) {
            rate = 45.0f;
        } else {
            rate = 160.0f;
        }
    }
    if (rate != 0.0f) {
        float step = rate * dt;
        if (size > step) {
            if (turn > 0.0f) *out = yaw - step;
            else *out = yaw + step;
        } else {
            *out = cur;
        }
    } else {
        c->turn = 0.0f;
        *out = c->lastYaw;
    }
}
