typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;

extern void *D_8006A4FC; extern u32 D_80075568; extern void *D_8007AFF8; extern s32 D_217BEC,D_217C4C;
void func_8023A0DC(f32,f32,f32,void *,void *);
void func_8028D3A4(f32 *,f32 *,s32 *);
void func_802A5EC4(f32 *,f32 *,s32 *,s32,s32,s32);
void func_8028D27C(void) {
 f32 p[3],v[3],d[3],shift=*(f32 *)0x215418,vel=*(f32 *)0x21541C;
 void *o=D_8006A4FC;
 s8 *temp;
 p[0]=p[1]=p[2]=0.0f;
 func_8023A0DC(0.0f,0.0f,250.0f,p,(u8 *)o+0x34);
 p[0]+=(*(f32 *)((s8 *)(o)+(0x24))); p[1]+=(*(f32 *)((s8 *)(o)+(0x28))); p[2]+=(*(f32 *)((s8 *)(o)+(0x2c)));
 temp = (s8 *)(&D_80075568);
 d[0]=(*(f32 *)(temp+(0x24)))-(*(f32 *)((s8 *)(o)+(0x24)));
 d[1]=(*(f32 *)((s8 *)(&D_80075568)+(0x28)))-((*(f32 *)((s8 *)(o)+(0x28)))+shift);
 d[2]=(*(f32 *)((s8 *)(&D_80075568)+(0x2c)))-(*(f32 *)((s8 *)(o)+(0x2c)));
 v[0]=d[0]+(*(f32 *)((s8 *)(&D_80075568)+(0x0c)))*vel;
 v[1]=d[1]+(*(f32 *)((s8 *)(&D_80075568)+(0x10)))*vel;
 v[2]=d[2]+(*(f32 *)((s8 *)(&D_80075568)+(0x14)))*vel;
 if((*(u16 *)((s8 *)(D_8007AFF8)+(0x98)))==0) {func_8028D3A4(p,v,&D_217BEC);return;}
 func_802A5EC4(p,v,&D_217C4C,0,1,(*(u8 *)((s8 *)(D_8007AFF8)+(0x40))));
}
