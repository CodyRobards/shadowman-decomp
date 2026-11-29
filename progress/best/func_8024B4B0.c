/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
s32 func_80109318(s32, void *, s32, s32); /* extern */
typedef struct { f32 x,y,z; } V3;
f32 func_802369D8(V3 *, V3 *); /* extern */
void func_8023A0DC(f32, f32, f32, void *, void *); /* extern */
extern s32 D_80052770;
extern f32 D_8007558C[3];
void func_8024B4B0(void *arg0) {
 f32 sp18[3]; s32 var_a0; f32 temp_fv1; s16 temp_a0,temp_a1; s32 *temp_s2; s32 temp_v0_2,temp_v0_3,temp_v1,temp_v1_2; void *temp_s0,*temp_s1,*temp_s3,*temp_v0,*var_a1;
 temp_s0=(*(void **)((s8 *)arg0 + 8)); temp_s1=(*(void **)((s8 *)temp_s0 + 0x6C)); temp_s2=(*(s32 **)((s8 *)temp_s0 + 0x68)); temp_v0=(*(void **)((s8 *)temp_s0 + 0x64)); temp_s3=(*(void **)((s8 *)temp_s2 + 0x10)); temp_a0=(*(s16 *)((s8 *)temp_v0 + 0xC)); temp_a1=(*(s16 *)((s8 *)temp_v0 + 0xE));
 temp_v1=(*(s16 *)((s8 *)temp_v0 + 0x10));
 func_8023A0DC((f32)temp_a0,(f32)temp_a1,*(s32 *)&temp_v1,&sp18,temp_s0+0x34); sp18[0]+=(*(f32 *)((s8 *)temp_s0 + 0x58)); sp18[1]+=(*(f32 *)((s8 *)temp_s0 + 0x5C)); sp18[2]+=(*(f32 *)((s8 *)temp_s0 + 0x60)); temp_v1=(*(s32 *)((s8 *)temp_s1 + 0)); temp_fv1=func_802369D8(&D_8007558C,&sp18);
 switch((u32)temp_v1) {
 case 0: var_a0=0x136; if(temp_fv1<((f32)(*(u16 *)((s8 *)(*(void **)((s8 *)temp_s0 + 0x64)) + 0x12))**(f32 *)0x202E60)){var_a1=temp_s0+0x24;(*(s32 *)((s8 *)temp_s1 + 0))=1;(*(s32 *)((s8 *)temp_s1 + 4))=0;func_80109318(var_a0,var_a1,0,1);return;}return;
 case 1: if(temp_fv1<((f32)(*(u16 *)((s8 *)(*(void **)((s8 *)temp_s0 + 0x64)) + 0x12))**(f32 *)0x202E64)){temp_v0_2=(*(s32 *)((s8 *)temp_s1 + 4))-(*(s32 *)((s8 *)&D_80052770 + 4));(*(s32 *)((s8 *)temp_s1 + 4))=temp_v0_2;if(temp_v0_2<=0){
do {(*(s32 *)((s8 *)temp_s2 + 0))+=(*(s32 *)((s8 *)&D_80052770 + 4));(*(s32 *)((s8 *)temp_s1 + 4))=(s32)(*(s32 *)((s8 *)temp_s3 + 4));
} while (0);
}temp_v1_2=(*(s32 *)((s8 *)temp_s3 + 8))-1;if((*(s32 *)((s8 *)temp_s2 + 0))>=temp_v1_2){(*(s32 *)((s8 *)temp_s2 + 0))=temp_v1_2;(*(s32 *)((s8 *)temp_s1 + 0))=2;return;}}else{(*(s32 *)((s8 *)temp_s1 + 0))=3;(*(s32 *)((s8 *)temp_s1 + 4))=0;}break;
 case 2: var_a0=0x137; if(((f32)(*(u16 *)((s8 *)(*(void **)((s8 *)temp_s0 + 0x64)) + 0x12))**(f32 *)0x202E68)<temp_fv1){var_a1=temp_s0+0x24;(*(s32 *)((s8 *)temp_s1 + 0))=3;(*(s32 *)((s8 *)temp_s1 + 4))=0;func_80109318(var_a0,var_a1,0,1);return;}break;
 case 3: if(((f32)(*(u16 *)((s8 *)(*(void **)((s8 *)temp_s0 + 0x64)) + 0x12))**(f32 *)0x202E6C)<temp_fv1){temp_v0_3=(*(s32 *)((s8 *)temp_s1 + 4))-(*(s32 *)((s8 *)&D_80052770 + 4));(*(s32 *)((s8 *)temp_s1 + 4))=temp_v0_3;if(temp_v0_3<=0){(*(s32 *)((s8 *)temp_s2 + 0))-=(*(s32 *)((s8 *)&D_80052770 + 4));(*(s32 *)((s8 *)temp_s1 + 4))=(s32)(*(s32 *)((s8 *)temp_s3 + 4));}if((*(s32 *)((s8 *)temp_s2 + 0))<=0){(*(s32 *)((s8 *)temp_s2 + 0))=0;(*(s32 *)((s8 *)temp_s1 + 0))=0;return;}}else{(*(volatile s32 *)((s8 *)temp_s1 + 0))=1;(*(volatile s32 *)((s8 *)temp_s1 + 4))=0;}break;
 }
}
