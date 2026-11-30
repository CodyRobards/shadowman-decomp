extern void *D_80061A10;
s32 func_802BA800(f32 arg0, f32 arg1, f32 arg2, void *arg3) {
    f32 temp_f0; f32 temp_f1; f32 temp_f1_2; f32 temp_f1_3;
    f32 temp_f2; f32 temp_f3; f32 temp_f4; f32 temp_f4_2; f32 temp_f4_3;
    f32 temp_f6; f32 temp_f6_2; f32 temp_f9; f32 temp_f9_2; f32 temp_f9_3;
    f32 var_f12; f32 var_f14; s32 temp_a0; s32 temp_v0; s32 temp_v0_2;
    s32 temp_v1_2; s32 temp_v1_3; s32 var_a1; s32 var_condition_bit;
    s32 var_t0; s32 var_t1; s32 var_t2; s32 var_v1; char *var_a2;
    u16 *var_v1_2; u16 *var_v1_3; void *temp_v1;
    var_f12=arg0; var_f14=arg1; var_t1=0; var_t2=0; var_a1=0;
    temp_a0=*(s32*)((u8*)D_80061A10+0x18);
    var_t0 = (*(u16*)((u8*)arg3+8)*0x10); temp_v1=*(u8**) ((u8*)D_80061A10+0x1C) + var_t0;
    temp_f9=*(f32*)((u8*)temp_v1); temp_f4=*(f32*)((u8*)temp_v1+4); temp_f1=*(f32*)((u8*)temp_v1+8);
    temp_f3=fabsf(temp_f9); temp_f2=fabsf(temp_f4); temp_f0=fabsf(temp_f1);
    if(temp_f2<=temp_f3){var_v1=0;if(temp_f0<temp_f3)var_condition_bit=temp_f9>0.0f;else{var_v1=2;var_condition_bit=temp_f1>0.0f;}}
    else {var_v1=1;if(temp_f0<temp_f2)var_condition_bit=temp_f4<0.0f;else{var_v1=2;var_condition_bit=temp_f1>0.0f;}}
    if(var_condition_bit)var_a1=1;
    switch(var_v1){case 0:var_f12=var_f14;var_f14=arg2;var_t1=temp_a0+2;var_t2=temp_a0+4;break;case 1:var_f14=arg2;var_t1=temp_a0;var_t2=var_t1+4;break;case 2:var_t1=temp_a0;var_t2=var_t1+2;break;}
    var_t0=*(u8*)arg3-1;
    if(var_a1==0){var_a2=*(char**)((u8*)D_80061A10+0x20)+(*(u16*)((u8*)arg3+6)*6);var_v1_2=(u16*)(var_a2+(*(u8*)arg3*6-6));
      if(var_t0!=-1){loop_25: temp_v1_2=*var_v1_2*6;temp_f1_2=(f32)*(s16*)((s32)temp_v1_2+var_t2);temp_f9_2=(f32)*(s16*)((s32)temp_v1_2+var_t1);temp_v0=*(u16*)var_a2*6;temp_f6=temp_f1_2-(f32)*(s16*)((s32)temp_v0+var_t2);temp_f4_2=(f32)*(s16*)((s32)temp_v0+var_t1)-temp_f9_2;var_v1_2=(u16*)var_a2;if(!((temp_f9_2*temp_f6+temp_f1_2*temp_f4_2)<(var_f12*temp_f6+var_f14*temp_f4_2))){var_t0--;var_a2+=6;if(var_t0==-1)return 1;goto loop_25;}return 0;}return 1;}
    var_v1_3=(u16*)(*(char**)((u8*)D_80061A10+0x20)+(*(u16*)((u8*)arg3+6)*6));var_a2=(char*)var_v1_3+(*(u8*)arg3*6-6);
    if(var_t0!=-1){loop_30:temp_v1_3=*var_v1_3*6;temp_f1_3=(f32)*(s16*)((s32)temp_v1_3+var_t2);temp_v0_2=*(u16*)var_a2*6;temp_f6_2=temp_f1_3-(f32)*(s16*)((s32)temp_v0_2+var_t2);temp_f9_3=(f32)*(s16*)((s32)temp_v1_3+var_t1);temp_f4_3=(f32)*(s16*)((s32)temp_v0_2+var_t1)-temp_f9_3;var_v1_3=(u16*)var_a2;if(!((temp_f9_3*temp_f6_2+temp_f1_3*temp_f4_3)<(var_f12*temp_f6_2+var_f14*temp_f4_3))){var_t0--;var_a2-=6;if(var_t0==-1)return 1;goto loop_30;}return 0;}return 1;
}
