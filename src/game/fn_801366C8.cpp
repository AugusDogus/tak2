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
#include "game/vtab.h"
struct Box {
    char p0[4];
    Vec3f lo, hi;
    char p1c[4];
    GP(Mtx33) rot;
    GP(Vec3f) pos;
};
struct Volume {
    VS8(a) virtual Vec3f VelocityAt(Vec3f* p); VS5(b) virtual Box* GetBox();
};
struct TypeId { U32 value, mask; };
struct Head { char p0[0x40]; Vec3f pos40; };
// The vptr sits at +0x30, behind the data of the class that introduces the virtuals.
struct ObjectBase { U32 type; char p4[0x2c]; VS8(a) VS8(b) VS1(c) virtual void Moved(); };
struct Object : ObjectBase {
    Vec3f pos; Mtx33 rot; Vec3f vel; Vec3f spin; char p7c[0x1c]; GP(Volume) solid; char p9c[0xa0];
    Vec3f lo, hi;           // +0x13c bounds relative to center
    char p154[0x3c];
    Volume shape;           // +0x190
    char p194[0x1a0];
    Vec3f center;           // +0x334
    char p340[0x5884];
    GP(Head) head;          // +0x5bc4
    void GetBounds(Vec3f& a, Vec3f& b) const { a = center + lo; b = center + hi; }
};
struct Contact { char p0[0x18]; GP(Object) first; };
struct Hit {
    S32 f0; GP(Object) obj; Vec3f pos; Vec3f n; U16 mat; U8 surf; U8 p23; F32 t; S32 prim; S32 f2c; S32 hasCol; F32 shade; F32 col[3];
    Hit() { obj = 0; }
};
struct Config { char p0[0x1c]; F32 step; };
struct Mover {
    GP(Object) body; char p4[0x124]; GP(Config) cfg; char p12c[0x26f8];
    S32 grounded; GP(Object) carrier; S32 material; F32 height; Vec3f n; F32 up; Vec3f pos; S32 steep; char p2854[0x20];
    F32 lift; char p2878[0x38]; Vec3f push; char p28bc[0x1c]; F32 offset;
};
extern "C" {
extern TypeId lbl_803C5C8C[], lbl_803C5CFC[];
extern S32 lbl_80407084, lbl_80407094;
int fn_80114794(Object* body, Object* o, GP(Contact)* c, int a4, F32* t);
int fn_802C1648(Contact* c, Vec3f* p, Vec3f* n);
void fn_802C217C(Contact* c, Vec3f* p, Vec3f* n, F32* a, F32* b);
float fn_8010FC70(Object* body, float x);
float fn_8010FEBC(Object* body, float x);
float fn_8011034C(Object* body, float z);
float fn_80110594(Object* body, float z);
int fn_80139A78(Mover* self, Vec3f* pos, Hit* out, float up, float reach);
void fn_8013C2A4(Mover* self, Object* obj);
void fn_8013C37C(Mover* self, Hit* h);
void fn_8013C474(Mover* self, Object* carrier, Vec3f* pos, Vec3f* out);
float fn_80140F10(GP(Config)* cfg, int surf);
}
// World to box space.
static inline Vec3f Rows(const Vec3f& v, const Mtx33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f operator-=(Vec3f& v, const Vec3f& o) { Vec3f t = v - o; v = t; return t; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// In place, as in the original: `N = -N` takes another stack slot.
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f Row(const Mtx33& M, int r) { return Vec3f(M.m[r * 3], M.m[r * 3 + 1], M.m[r * 3 + 2]); }
static inline int Is(Object* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Lowest support point of the box with half extents `hi` against a plane: p a point of the plane, n its normal, both in box space.
static inline float Depth2(const Vec3f& hi, const Vec3f& p, const Vec3f& n) { return -Dot(hi, Abs(n).Ref()) - Dot(n, p); }
static inline float Depth(Box* b, const Vec3f& P, const Vec3f& N) {
    return Depth2(b->hi, Rows(P - *b->pos, *b->rot), Rows(N, *b->rot));
}
// Snap the local point L to the box face of axis `c` on the side the head is on; N = outward face normal (world).
#define FACE(c, r) \
    if (!(H.c < 0.0f)) { L.c = bhi.c; N = Row(*b->rot, r); } \
    else { L.c = blo.c; N = -Row(*b->rot, r); }

// Pushes the body out of its contact with o, cancels the velocity into it and probes the ground again.
// Returns lbl_80407094 when the push was noticeable, lbl_80407084 otherwise.
extern "C" int fn_801366C8(Mover* s, Object* o, GP(Contact) c, int a4)
{
    F32 t;
    Vec3f P, N;
    if (!fn_80114794(s->body, o, &c, a4, &t) || !fn_802C1648(c, &P, &N)) return lbl_80407084;
    if (s->body == c->first) Flip(N);
    int flag = 0;
    float d;
    if (s->grounded && !s->steep) {
        d = Dot(s->n, N);
        if (d < 0.95f) {
            flag = 1;
            if (d < -0.95f && Is(o, lbl_803C5C8C)) {
                if (o->solid) {
                    Box* b = o->solid->GetBox();
                    const Vec3f& bhi = b->hi;
                    const Vec3f& blo = b->lo;
                    Vec3f A = Abs(Rows(N, *b->rot));
                    Vec3f L = Rows(P - *b->pos, *b->rot);
                    Vec3f E = b->hi - Abs(L);
                    Vec3f H = Rows(s->body->head->pos40 - *b->pos, *b->rot);
                    if (A.x > A.y) {
                        if (A.x > A.z) {
                            if (E.y < E.z) { FACE(y, 1) } else { FACE(z, 2) }
                        } else {
                            if (E.y < E.x) { FACE(y, 1) } else { FACE(x, 0) }
                        }
                    } else {
                        if (A.y > A.z) {
                            if (E.x < E.z) { FACE(x, 0) } else { FACE(z, 2) }
                        } else {
                            if (E.y < E.x) { FACE(y, 1) } else { FACE(x, 0) }
                        }
                    }
                    P = L * *b->rot + *b->pos;
                    d = Dot(s->n, N);
                }
            }
        }
    }
    F32 fa, fb;
    if (s->body == c->first) fn_802C217C(c, &P, &N, &fa, &fb);
    else fn_802C217C(c, &P, &N, &fb, &fa);
    Vec3f V;
    if (flag) {
        float e = 0.001f;
        if (!(t < 0.0f)) e -= t * fb;
        else e -= t * fa;
        P += N * e;
        float depth = Depth((&s->body->shape)->GetBox(), P, N);
        if (!(depth < 0.0f)) Zero(V);
        else { float q = depth / (d * d - 1.0f); V = (N - s->n * d) * q; }
    } else {
        float e = 0.001f;
        if (!(t < 0.0f)) e = (1.0f - t) * fb + e;
        else e = (fb - t * fa) + e;
        V = N * e;
    }
    V = Rows(V, s->body->rot);
    Vec3f lo, hi;
    s->body->GetBounds(lo, hi);
    if (V.x > 0.0f) { float x = lo.x + V.x; V.x = x - fn_8010FC70(s->body, x); }
    else { float x = hi.x + V.x; V.x = x - fn_8010FEBC(s->body, x); }
    if (V.z > 0.0f) { float z = lo.z + V.z; V.z = z - fn_8011034C(s->body, z); }
    else { float z = hi.z + V.z; V.z = z - fn_80110594(s->body, z); }
    V = V * s->body->rot;
    if (s->grounded) s->lift += Dot(V, s->n) / Y(s->n);
    s->pos += V;
    s->body->pos = s->pos;
    Self(s->body->pos).y -= s->offset;
    s->body->Moved();
    Vec3f cv;
    if (Is(o, lbl_803C5CFC)) {
        cv = o->solid->VelocityAt(&P);
        Vec3f a = Abs(cv);
        if (a.x > 10000.0f || a.y > 10000.0f || a.z > 10000.0f) Zero(cv);
    } else Zero(cv);
    {
        float k = Dot(N, s->body->vel - cv);
        if (k < 0.0f) s->body->vel -= N * (k * 0.6f);
    }
    if (s->carrier) {
        Vec3f v;
        fn_8013C474(s, s->carrier, &P, &v);
        cv -= v;
    }
    {
        float k = Dot(N, s->push - cv);
        if (k < 0.0f) s->push -= N * k;
    }
    Hit h;
    Vec3f& pos = s->pos;
    if (s->lift < 0.0f) s->lift = 0.0f;
    if (fn_80139A78(s, &s->body->pos, &h, s->up + s->cfg->step, s->offset - s->height - s->lift - s->cfg->step) && !(h.n.y < 1e-6f)) {
        float y = pos.y;
        pos.y = h.pos.y;
        fn_8013C2A4(s, h.obj);
        Vec3f Z;
        if (s->carrier) fn_8013C474(s, s->carrier, &s->pos, &Z);
        else Zero(Z);
        Vec3f Q = s->body->vel - Z;
        float vn = Dot(h.n, Q);
        float vr;
        if (s->grounded) vr = vn - fn_80140F10(&s->cfg, h.surf);
        else vr = Q.y;
        if (!(vr > 0.0f) || s->grounded) {
            fn_8013C37C(s, &h);
            float up = Q.y - vn / Y(s->n);
            if (!(up > 1e-5f)) s->body->vel.y = up + Z.y;
            else {
                Vec3f u(-Q.x * up, Q.x * Q.x + Q.z * Q.z, -Q.z * up);
                float den = Dot(u, s->n);
                if (IsZero(den, vn)) Zero(Q);
                else {
                    Q -= u * (vn / den);
                    if (Q.y < -1e-5f) Zero(Q);
                }
                s->body->vel = Q + Z;
            }
            s->grounded = 1;
            s->body->pos = s->pos;
            Self(s->body->pos).y -= s->offset;
        } else {
            pos.y = y;
            fn_8013C2A4(s, 0);
            s->height = 0.0f;
            s->grounded = 0;
        }
    } else {
        if (N.y > 0.8f) {
            Vec3f Z;
            Vec3f Q = s->body->pos - P;
            const Vec3f& vel = s->body->vel;
            if (!(__builtin_fabsf(vel.x) < 1e-7f) || !(__builtin_fabsf(vel.z) < 1e-7f)) Z = vel;
            else if (!(__builtin_fabsf(Q.x) < 1e-7f) || !(__builtin_fabsf(Q.z) < 1e-7f)) Z = Q;
            else Z.Set(1.0f, 0.0f, 0.0f);
            SetY(Z, 0.0f);
            float l = Z.Length();
            Z *= 1.0f / l;
            s->body->vel += Z * 2.0f;
            Self(s->body->vel).y -= 2.0f;
        }
        fn_8013C2A4(s, 0);
        s->grounded = 0;
        s->height = 0.0f;
    }
    int r = lbl_80407094;
    if (!(Dot(V, V) > 1e-4f)) r = lbl_80407084;
    return r;
}
