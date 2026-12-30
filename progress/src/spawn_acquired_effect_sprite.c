s32 spawnSprite(f32,f32,s32,s32);
s32 acquireObject(s32);
extern s32 gLoadedObject;
extern s32 gEffectColor;
/**
 * Acquires the effect object named at +0x40 in the source record and stores it in gLoadedObject. If an
 * object was acquired, spawns a sprite at the record's position tinted with gEffectColor, selecting
 * the frame entry from the float at +0x34 (flag bit set once it passes the ROM limit constant).
 */
void spawn_acquired_effect_sprite(void *effectSource) {
 f32 temp_fv0,temp_fv0f;
 s32 loadedObjectId,var_v1;
 s32 *loadedObjectPtr,*temp;
 f32 temp2;
 struct { f32 f0,f1; s32 b0,b1,b2,b3,entry; } local;
 temp=(s32 *)((s8 *)effectSource+0x40);
 loadedObjectId=acquireObject(*temp);
 loadedObjectPtr=&gLoadedObject; *loadedObjectPtr=loadedObjectId;
 if(loadedObjectId!=0) {
  local.f0=*(f32 *)((s8 *)effectSource+0x20);
  local.f1=*(f32 *)0x21661C;
  local.b0=*(u8 *)((s8 *)&gEffectColor);
  local.b1=*(u8 *)((s8 *)&gEffectColor+1);
  local.b2=*(u8 *)((s8 *)&gEffectColor+2);
  local.b3=*(u8 *)((s8 *)&gEffectColor+3);
  temp2=*(f32 *)((s8 *)effectSource+0x34);
  {
   s32 *q;
   temp_fv0 = temp2;
   temp_fv0f = *(f32 *)0x216620;
   q = loadedObjectPtr;
   if (!(temp_fv0f <= temp_fv0)) {
    var_v1 = (s32)temp_fv0;
   } else {
    temp_fv0 -= temp_fv0f;
    var_v1 = (s32)temp_fv0;
    var_v1 |= 0x80000000;
   }
   local.entry = *q + (var_v1 * 0x10);
  }
  spawnSprite(*(f32 *)((s8 *)effectSource+0x54),*(f32 *)((s8 *)effectSource+0x58),*(s32 *)((s8 *)effectSource+0x5C),*(s32 *)((s8 *)effectSource+0x20));
 }
}

