extern u16 D_8002C110; extern u16 D_8002C112; extern void *D_8002D210;
typedef struct { s16 f0,f2,f4,f6,f8; s16 fA,fC,fE,f10; } Cfg; extern Cfg D_800597B0;
void func_8022D91C(s32 arg0,s32 arg1,s32 arg2,s32 arg3) {
 volatile s32 *p=D_8002D210;
 s32 x=-(arg0+D_800597B0.fA), y=-(arg1+D_800597B0.fC), z=-(arg2+D_800597B0.fE), w=-(arg3+D_800597B0.f10);
 s32 oldx=p[7], oldy=p[12], oldz=p[17];
 s32 nx=(((oldx>>16)+z/2-x)<<16)|((oldx+z*2-x)&0xffff);
 s16 left=(u16)oldy+w/2-y, right=(u16)oldy+w*2-y;
 s16 top=(u16)oldz+w/2-y, bottom=(u16)oldz+w*2-y;
 s32 width=(((s32)(D_8002C112-6)<<11)/(s16)(right-left)&0xffff)|(p[11]&0xffff0000);
 s32 height=((s32)(D_8002C110<<10))/(s16)(nx-(nx>>16));
 s16 a=right-3,b=bottom-3;
 if (right<a) right=(u16)oldy;
 if (top<b) bottom=(u16)oldz;
 if ((s16)oldx<(s16)nx) nx=(nx&0xffff0000)|(oldx&0xffff);
 p[11]=width;p[16]=width;p[12]=left;p[10]=0;p[15]=D_8002C110*2;p[2]=D_8002C110;p[8]=height;p[7]=nx;p[17]=top;
}
