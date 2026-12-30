extern s32 D_8002DF48[]; extern f32 D_8002DF90[]; extern f32 D_8002DF98[]; extern f32 gFrameDelta;
/**
 * Updates one puzzle part (object type 0x130): latches its goal step and base height on first run,
 * then steps its model height toward baseY plus the current step offset until settled.
 */
void update_puzzle_part_height(void *arg0) {
int __repair_load_1C;
 f32 temp_fv0,temp_fv0_2,temp_fv0_3,temp_fv0f,temp_fv1; s16 packed,temp_v1_2; s32 mode,temp_v1_3,temp_v1_4,var_condition_bit; void *temp_a2,*temp_a3; s32 q;
 temp_a3=*(void **)((char *)arg0 + 8); temp_a2=*(void **)((char *)temp_a3 + 0x6c); mode=*(s32 *)temp_a2;
 switch(mode) {
 case 0:
  packed=*(u16 *)((char *)temp_a3 + 0x7c); *(s32 *)((char *)temp_a2 + 4)=(s32)(s16)(packed%10);
  temp_v1_2=(s16)((s16)*(u16 *)((char *)temp_a3 + 0x7c)/10);
  *(s32 *)((char *)temp_a2 + 8)=(s32)temp_v1_2;
  q = temp_v1_2 - 1;
  *(s32 *)((char *)temp_a2 + 0x14)=D_8002DF48[q*3 + *(s32 *)((char *)temp_a2 + 4)];
  temp_fv0=*(f32 *)((char *)temp_a3 + 0x28); *(s32 *)((char *)temp_a2 + 0x18)=3; *(s32 *)((char *)temp_a2 + 0x1c)=3; *(f32 *)((char *)temp_a2 + 0x10)=temp_fv0;
  temp_fv0f = D_8002DF98[1]; *(f32 *)((char *)temp_a3 + 0x28)= (temp_fv0) + (temp_fv0f);
  *(s32 *)temp_a2=1; *(s8 *)((char *)temp_a2 + 0xc)=0; *(s16 *)((char *)temp_a3 + 0x7a)=0; return;
 case 1:
  packed=*(s16 *)((char *)temp_a3 + 0x7a);
  if(packed==mode){temp_v1_3=*(s32 *)((char *)temp_a2 + 0x18);if(temp_v1_3<5)*(s32 *)((char *)temp_a2 + 0x18)=temp_v1_3+1;else *(s32 *)((char *)temp_a2 + 0x18)=packed;*(s32 *)((char *)temp_a2 + 0x1c)=0;*(s16 *)((char *)temp_a3 + 0x7a)=0;}
  __repair_load_1C = *(s32 *)((char *)temp_a2 + 0x1c);
temp_v1_4=*(s32 *)((char *)temp_a2 + 0x18);if(__repair_load_1C!=temp_v1_4){temp_fv0f=*(f32 *)((char *)temp_a2 + 0x10)+D_8002DF90[temp_v1_4];temp_fv1=*(f32 *)((char *)temp_a3 + 0x28);if(temp_fv0f<temp_fv1){temp_fv0_2=temp_fv1-gFrameDelta;*(f32 *)((char *)temp_a3 + 0x28)=temp_fv0_2;if(temp_fv0_2<=temp_fv0f){*(f32 *)((char *)temp_a3 + 0x28)=temp_fv0f;*(s32 *)((char *)temp_a2 + 0x1c)=*(s32 *)((char *)temp_a2 + 0x18);}}else{temp_fv0_3=temp_fv1+gFrameDelta;*(f32 *)((char *)temp_a3 + 0x28)=temp_fv0_3;if(temp_fv0f<=temp_fv0_3){*(f32 *)((char *)temp_a3 + 0x28)=temp_fv0f;*(s32 *)((char *)temp_a2 + 0x1c)=*(s32 *)((char *)temp_a2 + 0x18);}}}
  *(s8 *)((char *)temp_a2 + 0xc)=(s8)(*(s32 *)((char *)temp_a2 + 0x1c)==*(s32 *)((char *)temp_a2 + 0x14)); return;
 }
}

