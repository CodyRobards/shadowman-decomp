#define sp18 (*(s32 *)(sp + 0x18))
#define sp68 (*(f32 *)(sp + 0x68))
#define sp70 (*(f32 *)(sp + 0x70))
#define sp78 (*(u16 *)(sp + 0x78))
s32 func_8010D6D8();
s32 *func_8010D6F8();
s32 func_8010EA2C();
volatile unsigned long func_80113AD0();
s32 func_8023A0DC();
extern char D_8003489C[],D_800348E0[],D_80034924[],D_80034974[],D_80034A58[],D_80034A90[],D_80034AC8[],D_80034B00[],D_80075598[];
s32 *func_8028702C(void *arg0) {
 u8 sp[160]; s32 *ret; s32 r; u8 *p; s32 total; s32 roll; s32 kind;
 sp78=0;
 if (*((u8*)arg0+1)==0) return (s32*)D_80034A90;
 kind=func_8010EA2C()&255; p=*(u8**)((u8*)arg0+0x120);
 total=p[0]+p[1]+p[2]; roll=func_80113AD0()%total;
 if ((u32)roll<p[0]) {
  switch(kind) {
  case 0: func_8010D6D8(&sp18,D_8003489C,&sp78); func_8010D6D8(&sp18,D_800348E0,&sp78); func_8010D6D8(&sp18,D_80034924,&sp78); break;
  case 1:
   func_8023A0DC(0,0,arg0,0x3f800000,&sp68,D_80075598+4);
   if (sp68*((f32*)arg0)[1]+sp70*((f32*)arg0)[3] < 0.0f) {
    func_8010D6D8(&sp18,D_80034A90,&sp78);
   } else {
    r=func_80113AD0();
    if ((r&7)==kind) func_8010D6D8(&sp18,D_80034A90,&sp78);
    else func_8010D6D8(&sp18,D_80034B00,&sp78);
   }
   func_8010D6D8(&sp18,D_80034974,&sp78); break;
  }
 } else if ((u32)roll<(u32)(p[0]+p[1])) {
  switch(kind) { case 0: func_8010D6D8(&sp18,D_80034A58,&sp78); break; case 1: func_8010D6D8(&sp18,D_80034974,&sp78); break; }
 } else if ((u32)roll<(u32)(p[0]+p[1]+p[2])) func_8010D6D8(&sp18,D_80034AC8,&sp78);
 ret=func_8010D6F8(arg0,&sp18,sp78);
 if (ret==0) ret=(s32*)D_80034B00;
 return ret;
}
