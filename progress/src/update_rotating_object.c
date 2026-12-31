#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif
s32 random_next(void); s32 flag_is_set(M2C_UNK);
typedef struct { unsigned char pad_0[28]; float field_1C; unsigned char pad_20[72]; void * field_68; unsigned char pad_6C[14]; short field_7A; } __repair_record_obj;
/**
 * Per-frame rotation update for a spinning object, gated on behaviour id 1 (object+0x7A) or global
 * flag 0xA4. It wraps the object's rotation.y (+0x1C) into range (raising it by a step to at least the
 * wrap minimum at 0x202E98, then subtracting whole periods). While rotation.y is positive it tilts the
 * driven object (reached via the holder at object+0x68, +0x10) by a fixed rotation.x, advances its
 * rotation.y (+0x1C) by a step (twice on a random tick) and clamps it to a yaw limit. Otherwise it
 * zeroes the tilt and the object's rotation.y and parks the driven object at an idle yaw plus a random
 * jitter
 */
void update_rotating_object(void *arg0) {
 void *obj,*actor; f32 spinValue;
 obj=M2C_FIELD(arg0,void **,8);
 if(((__repair_record_obj*)obj)->field_7A!=1 && flag_is_set(0xA4)==0)return;
 spinValue=((__repair_record_obj*)obj)->field_1C; actor=M2C_FIELD(((__repair_record_obj*)obj)->field_68,void **,0x10);
 { f32 wrapMin=*(f32 *)0x202E98; while(spinValue<wrapMin){spinValue+=*(f32 *)0x202E9C;((__repair_record_obj*)obj)->field_1C=spinValue;} }
 spinValue=((__repair_record_obj*)obj)->field_1C;
 { f32 wrapPeriod=*(f32 *)0x202EA0; while(wrapPeriod<spinValue){spinValue-=wrapPeriod;((__repair_record_obj*)obj)->field_1C=spinValue;} }
 if(((__repair_record_obj*)obj)->field_1C>0.0f){
  {f32 drivenYaw=M2C_FIELD(actor,f32 *,0x1C); f32 yawStep=*(f32 *)0x202EA4; M2C_FIELD(actor,f32 *,0x18)=*(f32 *)0x202EA8; M2C_FIELD(actor,f32 *,0x1C)=drivenYaw+yawStep; if(random_next()&1)M2C_FIELD(actor,f32 *,0x1C)=M2C_FIELD(actor,f32 *,0x1C)+yawStep;}
  {f32 drivenYawNow=M2C_FIELD(actor,f32 *,0x1C); f32 yawLimit=*(f32 *)0x202EAC;if(yawLimit<drivenYawNow)M2C_FIELD(actor,f32 *,0x1C)=yawLimit;}
 }else{
  M2C_FIELD(actor,f32 *,0x18)=0.0f;((__repair_record_obj*)obj)->field_1C=0.0f;M2C_FIELD(actor,f32 *,0x1C)=*(f32 *)0x202EB0;
  if(random_next()&1)M2C_FIELD(actor,f32 *,0x1C)=M2C_FIELD(actor,f32 *,0x1C)+*(f32 *)0x202EB4;else M2C_FIELD(actor,f32 *,0x1C)=M2C_FIELD(actor,f32 *,0x1C)-*(f32 *)0x202EB8;
 }
}

