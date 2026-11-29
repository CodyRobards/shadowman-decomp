void *func_8025BA08(f32 *, void *, s32, s32, s32, s32 *); extern s32 D_203AEC; extern f32 D_80075568[];
void func_802CEBA4(void *arg0) {
 f32 sp18,sp1C,sp20,sp2C,sp30; s32 sp28=0; void *a1,*v0; f32 x,y,z,t; u8 pad[24];
 if(*(s16*)((char*)arg0+0x14)==0x24) {
  a1=*(void**)((char*)arg0+8); x=*(f32*)((char*)a1+0x24)-D_80075568[9]; y=*(f32*)((char*)a1+0x28)-D_80075568[10]; z=*(f32*)((char*)a1+0x2c)-D_80075568[11];
  if(x*x+y*y+z*z < *(f32*)0x218848) {
   v0=(char*)a1+0x34; do { do { sp2C=*(f32*)0x21884C; } while (0); } while (0); sp30=*(f32*)0x218850;
   sp18=*(f32*)((char*)v0+4)*sp2C + *(f32*)((char*)v0+8)*sp30;
   t=*(f32*)((char*)v0+0x10)*sp2C + *(f32*)((char*)v0+0x14)*sp30; *(f32*)((char*)&sp18+4)=t;
   t=*(f32*)((char*)v0+0x1c)*sp2C + *(f32*)((char*)v0+0x20)*sp30; *(f32*)((char*)&sp18+8)=t;
   sp18 += *(f32*)a1; sp1C += *(volatile f32*)((char*)a1+4); sp20 += *(volatile f32*)((char*)a1+8);
   *(void**)((char*)func_8025BA08(&sp18,(char*)a1+0x18,5,0,0,&D_203AEC)+0xc)=(void*)((char*)&D_203AEC-0xdc);
  }
 }
 if (0) pad[0] = 0;
}
