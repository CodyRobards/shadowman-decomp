s32 func_8011A160(s32, s32, s32, s32, s32);
s16 func_8011A334();
extern s16 D_8002882E;
extern s32 D_800288D4;
extern s16 D_800506B0[];
s32 func_8011A738(s32 arg0) {
char *__repair_addr;

int __repair_constant = -1;

 s16 sp18; s16 a,b; s32 *s0; s32 result; s32 i, offset; u16 *p; u16 x;
 s0=&D_800288D4;
 if(D_8002882E==0) {
   D_8002882E=1;
   a=0;
   if((func_8011A160(arg0+0x18,6,0x10,0,arg0)<<16)>0) {
__repair_addr = (char *)((u8 *)&D_800288D4+0xc);

      *(s32 *)(__repair_addr)+=0x60;
      do {
        offset=(a<<16)>>15; b=a+1; a=b;
        do { D_800506B0[offset/2]=*(u16 *)((u8 *)arg0+0x18+offset); } while (0);
      } while(b<16);
      if(*(s32 *)s0) do { /*__repair_update_run*/do { s0+=5; } while (0); } while(*s0!=0);
      goto block11;
   }
   goto block12;
 }
 result=__repair_constant;
 if(func_8011A334(&D_800288D4,arg0+0x18,0x10,&sp18,arg0)==0x10) {
   a=0;
   s0=(s32 *)((u8 *)&D_800288D4+sp18*0x14);
   do {
      offset=(a<<16)>>15; p=(u16 *)((u8 *)D_800506B0+offset);
      __repair_addr = (void *) (*(u16 *)((u8 *)arg0+0x18+offset)); x= (*p) + (u32) __repair_addr;
      *(u16 *)((u8 *)arg0+0x18+offset)=x; *p=x;
      b=a+1; a=b;
   } while(b<16);
block11:
   result=1;
   if(func_8011A334(s0,arg0+0xB8,0x100,&sp18)!=0x100) {
block12: result=__repair_constant;
   }
 }
 return result;
}
