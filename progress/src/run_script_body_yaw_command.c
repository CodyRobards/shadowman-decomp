#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr,type_ptr,offset) (*(type_ptr)((s8*)(expr)+(offset)))
#endif
void turn_body_yaw_scaled(f32); void play_script_actor_animation(void*,u16); f32 yaw_between_points(void*,M2C_UNK*); void transform_vector(f32,f32,s32,void*,void*);
extern M2C_UNK gFrameCounters; extern void *gBody; extern M2C_UNK gCameraPos; extern void *gActor;
typedef struct { u8 pad_0[0xC]; f32 fC; f32 f10; f32 f14; u8 pad_18[0x4]; f32 f1C; } PtrRec_D_8006A4FC;
/**
 * Body-script command dispatched by the script interpreter. Mode 3 sets the body yaw (gBody+0x1C) to
 * the yaw between the body facing point and the camera position and marks the script command done.
 * Mode 0 turns the body yaw by the actor's f1C scaled by a constant and clamped to plus/minus the
 * actor's byte at +0x4A; if the absolute f1C is below the actor's byte at +0x4C it marks the command
 * done, otherwise it plays the actor animation and, when the current anim matches, offsets and scales
 * the body velocity along that anim entry's transformed vector.
 */
void run_script_body_yaw_command(void *script,void *actor,s32 mode) {
 f32 sp[3]; f32 temp_fs0,temp_fv0f,temp_fv1,var_fa0,var_fv0; s16 temp_v1; u8 temp_v0; void *temp_a0,*temp_v0_2;
 switch(mode) {
 case 3:
  ((PtrRec_D_8006A4FC *) gBody)->f1C=yaw_between_points((char*)gBody+0x24,&gCameraPos);
  M2C_FIELD(script,s8*,0x10)=1; return;
 case 0:
  var_fa0=M2C_FIELD(actor,f32*,0x1C)**(f32*)0x101FF8*(f32)M2C_FIELD(actor,u8*,0x4B);
  temp_v0=M2C_FIELD(actor,u8*,0x4A); var_fv0=(f32)temp_v0;
  if((var_fv0<var_fa0)||(var_fv0=(f32)-(s32)temp_v0,var_fa0<var_fv0)) var_fa0=var_fv0;
  turn_body_yaw_scaled(var_fa0);
  if(fabs((f64)M2C_FIELD(actor,f32*,0x1C)) < (f64)M2C_FIELD(actor,u8*,0x4C)) { M2C_FIELD(script,s8*,0x10)=1; return; }
  play_script_actor_animation(actor,M2C_FIELD(M2C_FIELD(actor,void**,0x68),u16*,4));
  temp_a0=M2C_FIELD(gActor,void**,0x10C); temp_v1=M2C_FIELD(temp_a0,s16*,4);
  if(temp_v1==M2C_FIELD(M2C_FIELD(actor,void**,0x68),u16*,4)) {
   temp_v0_2=(char*)(temp_v1*0x38)+M2C_FIELD(temp_a0,s32*,0x30); temp_fs0=M2C_FIELD(temp_v0_2,f32*,0x24);
   transform_vector(M2C_FIELD(temp_v0_2,f32*,0xC),M2C_FIELD(temp_v0_2,f32*,0x10),M2C_FIELD(temp_v0_2,s32*,0x14),sp,(char*)gBody+0x34);
   temp_fv1=(f32)M2C_FIELD(&gFrameCounters,s32*,4);
   ((PtrRec_D_8006A4FC *) gBody)->fC+=-sp[0]*temp_fv1;
   ((PtrRec_D_8006A4FC *) gBody)->f10+=-sp[1]*temp_fv1;
   ((PtrRec_D_8006A4FC *) gBody)->f14+=-sp[2]*temp_fv1;
   ((PtrRec_D_8006A4FC *) gBody)->fC*=temp_fs0;
   temp_fv0f=((PtrRec_D_8006A4FC *) gBody)->f14;
 ((PtrRec_D_8006A4FC *) gBody)->f14=temp_fv0f*temp_fs0;
   if(M2C_FIELD(M2C_FIELD(gActor,void**,0x10C),u16*,0x1C)&0x20) ((PtrRec_D_8006A4FC *) gBody)->f10*=temp_fs0;
  }
  return;
 }
}

