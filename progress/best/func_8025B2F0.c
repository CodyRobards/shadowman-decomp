s32 func_80109318(s32,void*,s32);
extern s32 D_8002D4B4; extern f32 D_80074BC0;
void func_8025B2F0(void *arg0) {
 char *a1=*(char **)((char*)arg0+8);
 char *s0=*(char **)(a1+0x6c);
 s32 state=*(s32*)s0;
 s32 *v0=*(s32**)(a1+0x68);
 switch ((u32)state) {
     case 0:
         *v0=0;
         if(*(s16*)(a1+0x7a)==3 && D_8002D4B4==1) {
           *(s16*)(a1+0x7a)=0; do { func_80109318(-1,a1+0x24,0); *(s32*)s0=1; } while (0);
         }
         break;
     case 1:
         *v0=1;
         if(*(s16*)(a1+0x7a)==3 && D_8002D4B4==0) {
           *(s16*)(a1+0x7a)=0; *(f32*)(s0+4)=*(f32*)0x203A04; *(s32*)s0=2;
         }
         break;
     case 2:
         if(*(s16*)(a1+0x7a)==3) {
           if(D_8002D4B4==1) { *(s16*)(a1+0x7a)=0; *(s32*)s0=D_8002D4B4; }
         } else {
           f32 f=*(f32*)(s0+4)-D_80074BC0; *(f32*)(s0+4)=f;
           if(f<0.0f) { func_80109318(0x1d2,a1+0x24,0); *(s32*)s0=0; }
         }
         break;
 }
}
