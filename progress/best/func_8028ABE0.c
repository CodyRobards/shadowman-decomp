extern void *D_8007AFF8;
s32 func_80270E0C(f32);
inline static int inline_fn(volatile u32 *arg0,u8 arg1,u32 arg2,int arg3,u32 arg4,u32 arg5){return (((((*arg0)|arg1)&arg2)&arg3)|arg4)&arg5;}
typedef struct { u8 a[0x6C]; f32 f6C; u8 b[0xB4-0x70]; s32 fB4,fB8; u8 c[0xC0-0xBC]; s32 fC0; u8 d[0xC8-0xC4]; s32 fC8; } S;
void func_8028ABE0(void){
 void *p8007AFF8_2;
 void *p8007AFF8;
 u32 m1=0xFFFEFFFF,m2=0x08000002,m3=0xFFFBFFFF,m4=0xFEFFFFFF;
 u32 v,q;u8 *p=(u8*)D_8007AFF8;
 f32 z=*(f32*)0x215274;f32 k=*(f32*)0x215278;
 v=*(volatile u32*)(p+0x44)&0xFFFFFBFF;
 *(s8*)(p+0x54)=0;
 ((S*)p)->fB4=0;((S*)p)->fB8=0;((S*)p)->fC0=0;((S*)p)->fC8=0;((S*)p)->f6C=z;
 p8007AFF8_2 = D_8007AFF8;
 *(volatile u32*)(p+0x44)=v;
 p8007AFF8 = p8007AFF8_2;
 {
     {
         p8007AFF8_2 = D_8007AFF8;
         p8007AFF8 = p8007AFF8_2;
         q=inline_fn((volatile u32*)((u8*)p8007AFF8+0x44),0x80,m1,0xFFFFFFEF,m2,m3);*(volatile u32*)((u8*)p8007AFF8+0x44)=q;
     }
 }
 q&=m4;p8007AFF8_2 = D_8007AFF8;
 p8007AFF8 = p8007AFF8_2;
 *(u32*)((u8*)p8007AFF8+0x48)=*(u32*)((u8*)p8007AFF8+0x48)|0x1000;
 *(volatile u32*)((u8*)p8007AFF8+0x44)=q;func_80270E0C(k);
}
