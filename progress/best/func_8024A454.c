extern void func_80109318(s32, void *, s32); extern f32 func_80113BE0(f32); extern s32 D_8002DC50; extern s32 D_80052768;
void func_8024A454(void *arg0) {
    f32 __repair_pin_0 = 450.0f;
 f32 temp_fs0,var_fv0,var_fv0f; s16 temp_v1; s32 var_v0; void *temp_s0,*temp_s1; s32 div450 = 450;
 do { do { do { temp_s1=*(void **)((u8*)arg0+8); temp_s0=*(void **)((u8*)temp_s1+0x6C);
 if(*(s32*)temp_s0==0) {
do { *(f32*)((u8*)temp_s0+4)=*(f32*)((u8*)temp_s1+0x18); *(f32*)((u8*)temp_s0+8)=*(f32*)((u8*)temp_s1+0x1C); *(f32*)((u8*)temp_s0+0xC)=*(f32*)((u8*)temp_s1+0x20); *(s32*)temp_s0=1;
} while (0);
} } while (0);
 temp_v1=*(s16*)((u8*)temp_s1+0x7A);
 if(temp_v1==0) { var_fv0=func_80113BE0(((f32)(D_80052768%div450)/(__repair_pin_0 = 450.0f))**(f32*)0x202E10); var_fv0f=*(f32*)((u8*)&D_8002DC50+4); }
 else { var_fv0=func_80113BE0(((f32)((D_80052768+temp_v1)%div450)/(__repair_pin_0 = 450.0f))**(f32*)0x202E14); var_fv0f=(f32)temp_v1; }
 temp_fs0=*(f32*)((u8*)temp_s0+8)+(var_fv0*var_fv0f);
 if(*(f32*)((u8*)temp_s1+0x1C)<temp_fs0) {
                                           s32 var_v0_a1; if(*(s32*)((u8*)temp_s0+0x10)==-1) func_80109318(0x18E,(u8*)temp_s1+0x24,0); var_v0_a1=1; 
 *(s32*)((u8*)temp_s0+0x10)=var_v0_a1;
}
 else {
        s32 var_v0_a2; if(*(s32*)((u8*)temp_s0+0x10)==1) func_80109318(0x18E,(u8*)temp_s1+0x24,0); var_v0_a2=-1; 
 *(s32*)((u8*)temp_s0+0x10)=var_v0_a2;
}
  } while (0); } while (0); *(f32*)((u8*)temp_s1+0x1C)=temp_fs0;
}
