typedef struct { u8 pad0[0x54]; u8 framesLeft; u8 pad55[0x3D]; u16 modelToggle; u16 stepIndex; } WeaponCycleActor;
extern WeaponCycleActor *gActor; extern u8 D_80031EB0[]; void apply_weapon_model(s32,u8*);

/**
 * Steps the current actor's alternating weapon model on a countdown.
 * Decrements the countdown byte at actor+0x54 every call; when it expires
 * (as a signed byte it reaches 0 or below) the next countdown is loaded
 * from the byte table at D_80031EB0 at the step index (actor+0x94). A
 * loaded value of 0xFF (signed -1) ends the cycle with no change; otherwise
 * the step index advances, the toggle at actor+0x92 flips, and weapon model
 * 0x24 (toggle was clear) or 0x27 (toggle was set) is applied alternately.
 */
void tick_weapon_model_cycle(void) {
 s32 weaponModel; WeaponCycleActor *actor=gActor; u8 *tableEntry=D_80031EB0;
 if ((s32)(--actor->framesLeft << 24)<=0) {
  WeaponCycleActor *currentActor=gActor;
  tableEntry=tableEntry+currentActor->stepIndex;
  currentActor->framesLeft=*tableEntry;
  if ((s8)gActor->framesLeft != -1) {
   gActor->stepIndex++;
   if(gActor->modelToggle==0){gActor->modelToggle=1;weaponModel=0x24;}
   else {gActor->modelToggle=0;weaponModel=0x27;}
   apply_weapon_model(weaponModel,tableEntry);
  }
 }
}
