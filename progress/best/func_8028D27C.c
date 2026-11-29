typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8 *)(expr)+(offset)))
extern void *D_8006A4FC; extern u32 D_80075568; extern void *D_8007AFF8; extern s32 D_217BEC,D_217C4C;
void func_8023A0DC(f32,f32,f32,void *,void *);
void func_8028D3A4(f32 *,f32 *,s32 *);
void func_802A5EC4(f32 *,f32 *,s32 *,s32,s32,s32);
void func_8028D27C(void) {
 f32 p[3],v[3],d[3],shift=*(f32 *)0x215418,vel=*(f32 *)0x21541C;
 void *o=D_8006A4FC;
 p[0]=p[1]=p[2]=0.0f;
 func_8023A0DC(0.0f,0.0f,250.0f,p,(u8 *)o+0x34);
 p[0]+=M2C_FIELD(o,f32 *,0x24); p[1]+=M2C_FIELD(o,f32 *,0x28); p[2]+=M2C_FIELD(o,f32 *,0x2c);
 d[0]=M2C_FIELD(&D_80075568,f32 *,0x24)-M2C_FIELD(o,f32 *,0x24);
 d[1]=M2C_FIELD(&D_80075568,f32 *,0x28)-(M2C_FIELD(o,f32 *,0x28)+shift);
 d[2]=M2C_FIELD(&D_80075568,f32 *,0x2c)-M2C_FIELD(o,f32 *,0x2c);
 v[0]=d[0]+M2C_FIELD(&D_80075568,f32 *,0x0c)*vel;
 v[1]=d[1]+M2C_FIELD(&D_80075568,f32 *,0x10)*vel;
 v[2]=d[2]+M2C_FIELD(&D_80075568,f32 *,0x14)*vel;
 if(M2C_FIELD(D_8007AFF8,u16 *,0x98)==0) {func_8028D3A4(p,v,&D_217BEC);return;}
 func_802A5EC4(p,v,&D_217C4C,0,1,M2C_FIELD(D_8007AFF8,u8 *,0x40));
}
