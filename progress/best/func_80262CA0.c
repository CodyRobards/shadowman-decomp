s32 func_80233E50(s32 *, s32, s32, f32, f32, f32, f32);
s32 func_80263C5C(s32 *);
extern s32 D_8002C0F0,D_80030C60,D_80030D38,D_80074E68,D_80074F70,D_80075078,D_800751C8,D_800752D8,D_800753E4,D_800753E8;
extern u16 D_8002C110,D_8002C112;
void func_80262CA0(void) {
char *__repair_addr;
s32 *var_v1; f64 frame_pad; f32 temp_fs0f,temp_fv0,temp_fv0f,temp_fv1; s32 var_a0;
func_80263C5C(&D_80030C60);
__repair_addr=(char *)((s8 *)&D_8002C0F0+4);
func_80233E50(&D_80074F70,0,0,(f32)D_8002C110,(f32)D_8002C112,*(f32 *)__repair_addr,(temp_fs0f=*(f32 *)0x20DD30));
func_80233E50(&D_800752D8,0,0,(f32)D_8002C110,(f32)D_8002C112,*(f32 *)((s8 *)&D_8002C0F0+4),temp_fs0f);
func_80233E50(&D_800751C8,0,0,(f32)D_8002C110,(f32)D_8002C112,*(f32 *)((s8 *)&D_8002C0F0+4),temp_fs0f);
func_80233E50(&D_800753E8,0,0,(f32)D_8002C110,(f32)D_8002C112,*(f32 *)((s8 *)&D_8002C0F0+4),temp_fs0f);
func_80233E50(&D_80075078,0,0,(f32)D_8002C110,(f32)D_8002C112,*(f32 *)((s8 *)&D_8002C0F0+4),temp_fs0f);
func_80233E50(&D_80074E68,0,0,(f32)D_8002C110,(f32)D_8002C112,*(f32 *)((s8 *)&D_8002C0F0+4),temp_fs0f);
var_a0=0; var_v1=&D_80030D38; D_800753E4=0;
frame_pad=0.0; __repair_rows:{temp_fv0f=*(f32 *)((s8 *)var_v1);temp_fv1=*(f32 *)((s8 *)var_v1+4);temp_fv0=*(f32 *)((s8 *)var_v1+8);var_a0+=1;*(f32 *)((s8 *)var_v1+0x18)=(f32)(sqrtf(temp_fv0f*temp_fv0f+temp_fv1*temp_fv1+temp_fv0*temp_fv0)+*(f32 *)0x20DD34);var_v1+=7;} if(var_a0<9)goto __repair_rows;
}
