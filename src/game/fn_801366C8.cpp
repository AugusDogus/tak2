#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a3+0x18=0x92100000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a3+0x18=0x92100000,a1+0x2824=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_VRET=0x92300000 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2850=0,a1+0x2834=0,a1+0x2838=0x3f800000,a1+0x283c=0,a2+0=4,0x803C5C8C=4,0x803C5C90=4,0x92300020=0x92301000,0x92300024=0x92302000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0xbf800000;fn_802C1648:a3+8=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_VRET=0x92300000 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2850=0,a1+0x2834=0,a1+0x2838=0x3f800000,a1+0x283c=0,a2+0=4,0x803C5C8C=4,0x803C5C90=4,0x92300020=0x92301000,0x92300024=0x92302000,a3+0x18=0x92100000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2850=0,a1+0x2834=0,a1+0x2838=0x3f800000,a1+0x283c=0,a2+0=4,0x803C5C8C=4,0x803C5C90=4,0x92300020=0x92301000,0x92300024=0x92302000,a2+0x98=0 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0xbf800000;fn_802C1648:a3+8=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2850=0,a1+0x2834=0,a1+0x2838=0x3f800000,a1+0x283c=0 PPC_AFTER=fn_802C1648:a3+0=0x3f19999a;fn_802C1648:a3+4=0x3f000000;fn_802C1648:a3+8=0x3f19999a
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2850=0,a1+0x2834=0,a1+0x2838=0x3f800000,a1+0x283c=0 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0xbf800000;fn_802C1648:a3+8=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2850=1,a1+0x2834=0,a1+0x2838=0x3f800000,a1+0x283c=0 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0xbf800000;fn_802C1648:a3+8=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=0,a1+0x2828=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_CMPVALS=1 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=0,a1+0x2828=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_CMPVALS=1 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2828=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_CMPVALS=1 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2828=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_CMPVALS=1 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a2+0=4,0x803C5CFC=4,0x803C5D00=4
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=1 PPC_VZERO=3 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a2+0=4,0x803C5CFC=4,0x803C5D00=4
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=0 PPC_RETF=fn_8010FEBC=0,fn_80110594=0,fn_8010FC70=0,fn_8011034C=0 PPC_POKE=a1+0=0x92100000,0x92100040=0x3f800000,0x92100044=0,0x92100048=0,0x9210004c=0,0x92100050=0x3f800000,0x92100054=0,0x92100058=0,0x9210005c=0,0x92100060=0x3f800000,0x92100334=0,0x9210033c=0,0x92100148=0,0x92100150=0,0x9210013c=0,0x92100144=0,a1+0x2824=0,0x92100064=0,0x9210006c=0,a1+0x2844=0x40400000,a1+0x284c=0x40a00000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0;fn_802C1648:a2+0=0x40400000;fn_802C1648:a2+4=0x40000000;fn_802C1648:a2+8=0x40a00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=0 PPC_RETF=fn_8010FEBC=0,fn_80110594=0,fn_8010FC70=0,fn_8011034C=0 PPC_POKE=a1+0=0x92100000,0x92100040=0x3f800000,0x92100044=0,0x92100048=0,0x9210004c=0,0x92100050=0x3f800000,0x92100054=0,0x92100058=0,0x9210005c=0,0x92100060=0x3f800000,0x92100334=0,0x9210033c=0,0x92100148=0,0x92100150=0,0x9210013c=0,0x92100144=0,a1+0x2824=0,0x92100064=0,0x9210006c=0,a1+0x2844=0x40400000,a1+0x284c=0x40c00000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0;fn_802C1648:a2+0=0x40400000;fn_802C1648:a2+4=0x40000000;fn_802C1648:a2+8=0x40a00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=0 PPC_RETF=fn_8010FEBC=0,fn_80110594=0,fn_8010FC70=0,fn_8011034C=0 PPC_POKE=a1+0=0x92100000,0x92100040=0x3f800000,0x92100044=0,0x92100048=0,0x9210004c=0,0x92100050=0x3f800000,0x92100054=0,0x92100058=0,0x9210005c=0,0x92100060=0x3f800000,0x92100334=0,0x9210033c=0,0x92100148=0,0x92100150=0,0x9210013c=0,0x92100144=0,a1+0x2824=0,0x92100064=0,0x9210006c=0,a1+0x2844=0x40800000,a1+0x284c=0x40a00000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0;fn_802C1648:a2+0=0x40400000;fn_802C1648:a2+4=0x40000000;fn_802C1648:a2+8=0x40a00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=0 PPC_RETF=fn_8010FEBC=0,fn_80110594=0,fn_8010FC70=0,fn_8011034C=0 PPC_POKE=a1+0=0x92100000,0x92100040=0x3f800000,0x92100044=0,0x92100048=0,0x9210004c=0,0x92100050=0x3f800000,0x92100054=0,0x92100058=0,0x9210005c=0,0x92100060=0x3f800000,0x92100334=0,0x9210033c=0,0x92100148=0,0x92100150=0,0x9210013c=0,0x92100144=0,a1+0x2824=0,0x92100064=0,0x9210006c=0x3f000000,a1+0x2844=0x40400000,a1+0x284c=0x40a00000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0;fn_802C1648:a2+0=0x40400000;fn_802C1648:a2+4=0x40000000;fn_802C1648:a2+8=0x40a00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=0 PPC_RETF=fn_8010FEBC=0,fn_80110594=0,fn_8010FC70=0,fn_8011034C=0 PPC_POKE=a1+0=0x92100000,0x92100040=0x3f800000,0x92100044=0,0x92100048=0,0x9210004c=0,0x92100050=0x3f800000,0x92100054=0,0x92100058=0,0x9210005c=0,0x92100060=0x3f800000,0x92100334=0,0x9210033c=0,0x92100148=0,0x92100150=0,0x9210013c=0,0x92100144=0,a1+0x2824=0,0x92100064=0x3f000000,0x9210006c=0,a1+0x2844=0x40400000,a1+0x284c=0x40a00000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0;fn_802C1648:a2+0=0x40400000;fn_802C1648:a2+4=0x40000000;fn_802C1648:a2+8=0x40a00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=0 PPC_RETF=fn_8010FEBC=0,fn_80110594=0,fn_8010FC70=0,fn_8011034C=0 PPC_POKE=a1+0=0x92100000,0x92100040=0x3f800000,0x92100044=0,0x92100048=0,0x9210004c=0,0x92100050=0x3f800000,0x92100054=0,0x92100058=0,0x9210005c=0,0x92100060=0x3f800000,0x92100334=0,0x9210033c=0,0x92100148=0,0x92100150=0,0x9210013c=0,0x92100144=0,a1+0x2824=0,0x92100064=0,0x9210006c=0x7fc00000,a1+0x2844=0x40400000,a1+0x284c=0x40a00000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0;fn_802C1648:a2+0=0x40400000;fn_802C1648:a2+4=0x40000000;fn_802C1648:a2+8=0x40a00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=0 PPC_RETF=fn_8010FEBC=0,fn_80110594=0,fn_8010FC70=0,fn_8011034C=0 PPC_POKE=a1+0=0x92100000,0x92100040=0x3f800000,0x92100044=0,0x92100048=0,0x9210004c=0,0x92100050=0x3f800000,0x92100054=0,0x92100058=0,0x9210005c=0,0x92100060=0x3f800000,0x92100334=0,0x9210033c=0,0x92100148=0,0x92100150=0,0x9210013c=0,0x92100144=0,a1+0x2824=0,0x92100064=0,0x9210006c=0,a1+0x2844=0x40400000,a1+0x284c=0x7fc00000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0;fn_802C1648:a2+0=0x40400000;fn_802C1648:a2+4=0x40000000;fn_802C1648:a2+8=0x40a00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=0 PPC_RETF=fn_8010FEBC=0,fn_80110594=0,fn_8010FC70=0,fn_8011034C=0 PPC_POKE=a1+0=0x92100000,0x92100040=0x3f800000,0x92100044=0,0x92100048=0,0x9210004c=0,0x92100050=0x3f800000,0x92100054=0,0x92100058=0,0x9210005c=0,0x92100060=0x3f800000,0x92100334=0,0x9210033c=0,0x92100148=0,0x92100150=0,0x9210013c=0,0x92100144=0,a1+0x2824=0,0x92100064=0x7fc00000,0x9210006c=0,a1+0x2844=0x40400000,a1+0x284c=0x40a00000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0;fn_802C1648:a2+0=0x40400000;fn_802C1648:a2+4=0x40000000;fn_802C1648:a2+8=0x40a00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=0 PPC_RETF=fn_8010FEBC=0,fn_80110594=0,fn_8010FC70=0,fn_8011034C=0 PPC_POKE=a1+0=0x92100000,0x92100040=0x3f800000,0x92100044=0,0x92100048=0,0x9210004c=0,0x92100050=0x3f800000,0x92100054=0,0x92100058=0,0x9210005c=0,0x92100060=0x3f800000,0x92100334=0,0x9210033c=0,0x92100148=0,0x92100150=0,0x9210013c=0,0x92100144=0,a1+0x2824=0,0x92100064=0,0x9210006c=0,a1+0x2844=0x7fc00000,a1+0x284c=0x40a00000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0;fn_802C1648:a2+0=0x40400000;fn_802C1648:a2+4=0x40000000;fn_802C1648:a2+8=0x40a00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1,fn_80139A78=0 PPC_POKE=a1+0=0x92100000 PPC_AFTER=fn_802C1648:a3+0=0;fn_802C1648:a3+4=0x3f800000;fn_802C1648:a3+8=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2850=0,a1+0x2834=0,a1+0x2838=0x3f800000,a1+0x283c=0 PPC_AFTER=fn_802C1648:a3+0=0x3f19999a;fn_802C1648:a3+4=0x3f000000;fn_802C1648:a3+8=0x3f19999a;fn_80114794:a5+0=0x3f000000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=0 PPC_AFTER=fn_80114794:a5+0=0x3f000000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2850=0,a1+0x2834=0,a1+0x2838=0x3f800000,a1+0x283c=0 PPC_AFTER=fn_802C1648:a3+0=0x3f19999a;fn_802C1648:a3+4=0x3f000000;fn_802C1648:a3+8=0x3f19999a;fn_80114794:a5+0=0x7fc00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=0 PPC_AFTER=fn_80114794:a5+0=0x7fc00000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=1,a1+0x2850=0,a1+0x2834=0,a1+0x2838=0x3f800000,a1+0x283c=0 PPC_AFTER=fn_802C1648:a3+0=0x3f19999a;fn_802C1648:a3+4=0x3f000000;fn_802C1648:a3+8=0x3f19999a;fn_80114794:a5+0=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92001000,a3=0x92002000 PPC_RET=fn_80114794=1,fn_802C1648=1 PPC_POKE=a1+0=0x92100000,a1+0x2824=0 PPC_AFTER=fn_80114794:a5+0=0
// ppcdiff: vfill=3
#include "math/vec.h"
#include "game/fcmp.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(char*, o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(char*, o, vo), (d) + 4)
// Ground probe record filled by fn_80139A78.
struct Hit {
    S32 w0;
    S32 obj;        // +4 ground object
    S32 w8;
    F32 h;          // +0xc ground height
    S32 w10;
    Vec3f n;        // +0x14 ground normal
    U8 b20, b21, surf, b23;   // +0x22 surface kind
    S32 rest[6];
};
extern "C" {
extern S32 lbl_803C5C8C[], lbl_803C5CFC[];
extern S32 lbl_80407084, lbl_80407094;
int fn_80114794(char* body, char* o, GP(char)* c, int a4, F32* t);   // in a3=1 out a5=1
int fn_802C1648(char* c, Vec3f* p, Vec3f* n);                       // out a2=3 a3=3
void fn_802C217C(char* c, Vec3f* p, Vec3f* n, F32* a, F32* b);  // in a2=3 a3=3 out a4=1 a5=1
float fn_8010FC70(char* body, float x);
float fn_8010FEBC(char* body, float x);
float fn_8011034C(char* body, float z);
float fn_80110594(char* body, float z);
int fn_80139A78(char* self, F32* pos, Hit* out, float up, float reach);   // out a3=15
void fn_8013C2A4(char* self, int obj);
void fn_8013C37C(char* self, Hit* h);                               // in a2=15
void fn_8013C474(char* self, char* carrier, Vec3f* pos, Vec3f* out);   // in a3=3 out a4=3
float fn_80140F10(GP(char)* cfg, int surf);
}
static inline Vec3f Rows(const Mtx33& M, const Vec3f& v) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f Row(const Mtx33* M, int r) { return Vec3f(M->m[r * 3], M->m[r * 3 + 1], M->m[r * 3 + 2]); }
// Snap the local point L to the box face of axis `c` on the side the node is on; T = outward face normal (world).
#define FACE(c, r) \
    if (!(H.c < 0.0f)) { L.c = F(Vec3f, B, 0x10).c; T = Row(F(Mtx33*, B, 0x20), r); } \
    else { L.c = F(Vec3f, B, 4).c; T = Neg(Row(F(Mtx33*, B, 0x20), r)); }

// s: controller (+0 body, +0x128 config, +0x2824 grounded, +0x2828 carrier, +0x2834 up axis, +0x2844 position, +0x2874 lift, +0x28b0 second velocity,
// +0x28d8 height offset). o: the object hit, c0: contact record, a4: forwarded to the contact filter. Pushes the body out of the contact, cancels the
// velocity into it and re-probes the ground. Returns lbl_80407094 when the push was noticeable, lbl_80407084 otherwise.
extern "C" int fn_801366C8(char* s, char* o, char* c0, int a4) {
    char* c = c0;
    float t;
    Vec3f P;
    Vec3f N;
    if (!fn_80114794(F(char*, s, 0), o, &c, a4, &t) || !fn_802C1648(c, &P, &N)) return lbl_80407084;
    if (F(char*, s, 0) == F(char*, c, 0x18)) N = Neg(N);
    int flag = 0;
    float d;
    Vec3f V;
    if (F(S32, s, 0x2824) != 0 && F(S32, s, 0x2850) == 0) {
        Vec3f* g = &F(Vec3f, s, 0x2834);
        d = Dot(*g, N);
        if (d < 0.95f) {
            flag = 1;
            if (d < -0.95f && (F(S32, o, 0) & lbl_803C5C8C[1]) == lbl_803C5C8C[0]) {
                char* w = F(char*, o, 0x98);
                if (w) {
                    char* B = VFN(char*, (char*), w, 0, 0x78)(VTHIS(w, 0, 0x78));
                    Vec3f aA = Abs(Rows(*F(Mtx33*, B, 0x20), N));
                    Vec3f L = Rows(*F(Mtx33*, B, 0x20), P - *F(Vec3f*, B, 0x24));
                    Vec3f E = F(Vec3f, B, 0x10) - Abs(L);
                    char* node = F(char*, F(char*, s, 0), 0x5bc4);
                    Vec3f H = Rows(*F(Mtx33*, B, 0x20), F(Vec3f, node, 0x40) - *F(Vec3f*, B, 0x24));
                    Vec3f T;
                    if (aA.x > aA.y) {
                        if (aA.x > aA.z) {
                            if (E.y < E.z) { FACE(y, 1) } else { FACE(z, 2) }
                        } else {
                            if (E.y < E.x) { FACE(y, 1) } else { FACE(x, 0) }
                        }
                    } else {
                        if (aA.y > aA.z) {
                            if (E.x < E.z) { FACE(x, 0) } else { FACE(z, 2) }
                        } else {
                            if (E.y < E.x) { FACE(y, 1) } else { FACE(x, 0) }
                        }
                    }
                    N = T;
                    P = L * *F(Mtx33*, B, 0x20) + *F(Vec3f*, B, 0x24);
                    d = Dot(*g, N);
                }
            }
        }
    }
    float fa;
    float fb;
    if (F(char*, s, 0) == F(char*, c, 0x18)) fn_802C217C(c, &P, &N, &fa, &fb);
    else fn_802C217C(c, &P, &N, &fb, &fa);
    if (flag) {
        float k;
        if (!(t < 0.0f)) k = fb; else k = fa;
        float e = 0.001f - t * k;
        P = P + N * e;
        char* sub = F(char*, s, 0) + 0x190;
        char* B = VFN(char*, (char*), sub, 0, 0x78)(VTHIS(sub, 0, 0x78));
        Vec3f Ll = Rows(*F(Mtx33*, B, 0x20), P - *F(Vec3f*, B, 0x24));
        Vec3f Nl = Rows(*F(Mtx33*, B, 0x20), N);
        float ext = Dot(F(Vec3f, B, 0x10), Abs(Nl));
        float depth = -ext - Dot(Nl, Ll);
        if (!(depth < 0.0f)) V = Vec3f(0.0f, 0.0f, 0.0f);
        else {
            Vec3f* g = &F(Vec3f, s, 0x2834);
            float q = depth / (d * d - 1.0f);
            V = (N - *g * d) * q;
        }
    } else {
        float e;
        if (!(t < 0.0f)) e = (1.0f - t) * fb + 0.001f;
        else e = (fb - t * fa) + 0.001f;
        V = N * e;
    }
    char* body = F(char*, s, 0);
    V = Rows(F(Mtx33, body, 0x40), V);
    Vec3f hi = F(Vec3f, body, 0x334) + F(Vec3f, body, 0x13c);
    Vec3f lo = F(Vec3f, body, 0x334) + F(Vec3f, body, 0x148);
    if (V.x > 0.0f) { float x = hi.x + V.x; V.x = x - fn_8010FC70(body, x); }
    else { float x = lo.x + V.x; V.x = x - fn_8010FEBC(body, x); }
    if (V.z > 0.0f) { float z = hi.z + V.z; V.z = z - fn_8011034C(F(char*, s, 0), z); }
    else { float z = lo.z + V.z; V.z = z - fn_80110594(F(char*, s, 0), z); }
    V = V * F(Mtx33, F(char*, s, 0), 0x40);
    if (F(S32, s, 0x2824) != 0) {
        Vec3f* g = &F(Vec3f, s, 0x2834);
        F(F32, s, 0x2874) = F(F32, s, 0x2874) + Dot(V, *g) / g->y;
    }
    Vec3f* acc = &F(Vec3f, s, 0x2844);
    Vec3f T = *acc + V;
    *acc = T;
    F(Vec3f, F(char*, s, 0), 0x34) = *acc;
    F(Vec3f, F(char*, s, 0), 0x34).y -= F(F32, s, 0x28d8);
    body = F(char*, s, 0);
    VFN(void, (char*), body, 0x30, 0x90)(VTHIS(body, 0x30, 0x90));
    Vec3f cv;
    if ((F(S32, o, 0) & lbl_803C5CFC[1]) == lbl_803C5CFC[0]) {
        char* w = F(char*, o, 0x98);
        VFN(void, (Vec3f*, char*, Vec3f*), w, 0, 0x48)(&T, VTHIS(w, 0, 0x48), &P);
        cv = T;
        Vec3f a = Abs(cv);
        if (a.x > 10000.0f || a.y > 10000.0f || a.z > 10000.0f) cv = Vec3f(0.0f, 0.0f, 0.0f);
    } else cv = Vec3f(0.0f, 0.0f, 0.0f);
    body = F(char*, s, 0);
    Vec3f* vel = &F(Vec3f, body, 0x64);
    Vec3f rel = *vel - cv;
    float dv = Dot(N, rel);
    if (dv < 0.0f) {
        float k = dv * 0.6f;
        rel = *vel = *vel - N * k;
    }
    if (F(char*, s, 0x2828)) {
        fn_8013C474(s, F(char*, s, 0x2828), &P, &rel);
        cv = cv - rel;
    }
    Vec3f* h = &F(Vec3f, s, 0x28b0);
    float dv2 = Dot(N, *h - cv);
    if (dv2 < 0.0f) *h = *h - N * dv2;
    if (F(F32, s, 0x2874) < 0.0f) F(F32, s, 0x2874) = 0.0f;
    Hit R;
    R.obj = 0;
    char* cfg = F(char*, s, 0x128);
    float up = F(F32, s, 0x2840) + F(F32, cfg, 0x1c);
    float reach = F(F32, s, 0x28d8) - F(F32, s, 0x2830) - F(F32, s, 0x2874) - F(F32, cfg, 0x1c);
    if (fn_80139A78(s, (F32*)(F(char*, s, 0) + 0x34), &R, up, reach) && !(R.n.y < 1e-6f)) {
        float oldy = acc->y;
        acc->y = R.h;
        fn_8013C2A4(s, R.obj);
        Vec3f Z;
        if (F(char*, s, 0x2828)) fn_8013C474(s, F(char*, s, 0x2828), acc, &Z);
        else Z = Vec3f(0.0f, 0.0f, 0.0f);
        Vec3f Q = F(Vec3f, F(char*, s, 0), 0x64) - Z;
        float vn = Dot(R.n, Q);
        float vr;
        if (F(S32, s, 0x2824) != 0) vr = vn - fn_80140F10((GP(char)*)(s + 0x128), R.surf);
        else vr = Q.y;
        if (vr > 0.0f && F(S32, s, 0x2824) == 0) {
            acc->y = oldy;
            fn_8013C2A4(s, 0);
            F(S32, s, 0x2824) = 0;
            F(F32, s, 0x2830) = 0.0f;
        } else {
            fn_8013C37C(s, &R);
            Vec3f* g = &F(Vec3f, s, 0x2834);
            float up2 = Q.y - vn / g->y;
            if (!(up2 > 1e-5f)) F(F32, F(char*, s, 0), 0x68) = up2 + Z.y;
            else {
                Vec3f u(-Q.x * up2, Q.x * Q.x + Q.z * Q.z, -Q.z * up2);
                float den = Dot(u, *g);
                if (IsZero(den, vn)) goto stop;
                Q = Q - u * (vn / den);
                if (Q.y < -1e-5f) {
                stop:
                    Q = Vec3f(0.0f, 0.0f, 0.0f);
                }
                F(Vec3f, F(char*, s, 0), 0x64) = Q + Z;
            }
            F(S32, s, 0x2824) = 1;
            F(Vec3f, F(char*, s, 0), 0x34) = *acc;
            F(Vec3f, F(char*, s, 0), 0x34).y -= F(F32, s, 0x28d8);
        }
    } else {
        if (N.y > 0.8f) {
            body = F(char*, s, 0);
            Vec3f* v = &F(Vec3f, body, 0x64);
            Vec3f Q = F(Vec3f, body, 0x34) - P;
            Vec3f Z;
            // direction of the kick: the horizontal velocity, else the offset from the contact, else +x (NaN components count as "not small")
            if (__builtin_fabsf(v->x) < 1e-7f) {
                if (!OLt(__builtin_fabsf(v->z), 1e-7f)) Z = *v;
                else if (__builtin_fabsf(Q.x) < 1e-7f) {
                    if (!(__builtin_fabsf(Q.z) < 1e-7f)) Z = Q;
                    else Z = Vec3f(1.0f, 0.0f, 0.0f);
                } else Z = Q;
            } else Z = *v;
            Z.y = 0.0f;
            float len = fn_8018CF54((Z * Z).Ref().Sum());
            Z = Z * (1.0f / len);
            *v = *v + (Z + Z);
            F(Vec3f, F(char*, s, 0), 0x64).y -= 2.0f;
        }
        fn_8013C2A4(s, 0);
        F(S32, s, 0x2824) = 0;
        F(F32, s, 0x2830) = 0.0f;
    }
    int r = lbl_80407094;
    if (!(Dot(V, V) > 1e-4f)) r = lbl_80407084;
    return r;
}
