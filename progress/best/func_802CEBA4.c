void *func_8025BA08(f32 *, void *, s32, s32, s32, s32 *);
extern s32 D_203AEC;
extern f32 D_80075568[];
void func_802CEBA4(void *arg0) {
 struct { f32 vec[3]; s32 reserved; volatile s32 zero; volatile f32 c0,c1; } local;
 void *a1,*v0;
 f32 x,y,z,t,c0,c1;
 if(*(s16*)((char*)arg0+0x14)==0x24) {
  a1=*(void**)((char*)arg0+8); x=*(f32*)((char*)a1+0x24)-D_80075568[9]; y=*(f32*)((char*)a1+0x28)-D_80075568[10]; z=*(f32*)((char*)a1+0x2c)-D_80075568[11];
  if(x*x+y*y+z*z < *(f32*)0x218848) {
   v0=(char*)a1+0x34;
   c0=*(f32*)0x21884C; c1=*(f32*)0x218850;
   local.zero=0; local.c0=c0; local.c1=c1;
   t=*(f32*)((char*)v0+4)*c0 + *(f32*)((char*)v0+8)*c1;
   *(volatile f32*)&local.vec[0]=t;
   *(volatile f32*)&local.vec[1]=*(f32*)((char*)v0+0x10)*c0 + *(f32*)((char*)v0+0x14)*c1;
   *(volatile f32*)&local.vec[2]=*(f32*)((char*)v0+0x1c)*c0 + *(f32*)((char*)v0+0x20)*c1;
   local.vec[0]=t+*(f32*)a1;
   local.vec[1]=*(volatile f32*)&local.vec[1]+*(f32*)((char*)a1+4);
   local.vec[2]=*(volatile f32*)&local.vec[2]+*(f32*)((char*)a1+8);
   *(void**)((char*)func_8025BA08(local.vec,(char*)a1+0x18,5,0,0,&D_203AEC)+0xc)=(void*)((char*)&D_203AEC-0xdc);
  }
 }
}
