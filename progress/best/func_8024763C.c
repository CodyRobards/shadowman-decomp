extern void func_802BAAF8(f32 *, f32 *, f32); extern s32 D_8002DC4C; extern u16 D_8003A4F4[]; extern s32 D_8006A588; extern u8 D_80075568[];
void func_8024763C(void *arg0) {
 void *temp_v0; void *temp_s0; void *temp_v1; f32 sp10[3]; f32 sp20[3]; f32 temp_fv1f;
f32 __repair_temp_fv1f_1; f32 *base; u16 *flags; s16 mask=-0x41;
 temp_v1=*(void **)((u8*)arg0+8); temp_v0=*(void **)((u8*)temp_v1+0x68);
 if(temp_v0 && (**(s32 **)((u8*)temp_v0+0x10)&4)) { temp_s0=*(void **)((u8*)temp_v1+0x6C); if(*(s32*)temp_s0) {
 if(D_8002DC4C==0) D_8002DC4C=1; base=(f32*)D_80075568; flags=D_8003A4F4;
 sp20[0]=base[9]; sp20[2]=base[11]; sp20[1]=base[10]-*(f32*)0x202C70; temp_fv1f=(f32)D_8002DC4C;
 sp10[0]=base[9]+(*(f32*)((u8*)temp_s0+0x28)*temp_fv1f); sp10[1]=(base[10]+(*(f32*)((u8*)temp_s0+0x2C)*temp_fv1f))-*(f32*)0x202C70; sp10[2]=base[11]+(*(f32*)((u8*)temp_s0+0x30)*temp_fv1f);
 func_802BAAF8(sp20,sp10,10.0f);
 if(D_8006A588==0) { __repair_temp_fv1f_1=(f32)D_8002DC4C; base[9]+=*(f32*)((u8*)temp_s0+0x28)*__repair_temp_fv1f_1; base[10]+=*(f32*)((u8*)temp_s0+0x2C)*__repair_temp_fv1f_1; base[11]+=*(f32*)((u8*)temp_s0+0x30)*__repair_temp_fv1f_1; }
 D_8002DC4C=0; flags[0x378/2]=flags[0x378/2]&mask; flags[0x7A0/2]=flags[0x7A0/2]&mask;
 } }
}
