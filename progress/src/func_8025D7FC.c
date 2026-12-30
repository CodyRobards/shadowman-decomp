extern s32 D_25C440; extern u16 D_80000320; extern s8 gCurrentViewChanged; extern s32 gActorSlots; extern s32 D_800305A4; extern s32 gQueuedActors; extern s32 D_800458F0; extern s32 *gCurrentView; extern s32 gNextLevelId; extern s32 gLevelId; extern s32 D_80074BF8; extern u8 D_80074C00; extern u8 gEffectState; extern u8 gFreezeUpdates; s32 screen_fade_active(void); void func_80109D80(void); void waitPiDmaDone(void); void func_8022E66C(void); void func_8022EC80(void);
void func_8025D7FC(void) {
 s32 *p; s32 *out; s32 a,b;
 if(gNextLevelId!=-1) {
  if(D_80074C00==1 && D_80074BF8==0 && !(screen_fade_active()&0xFF)) {
   if(gFreezeUpdates==0 && D_800458F0==0) {
    p=(s32*)&gActorSlots; a=p[1]; if(a!=0x1D) { b=p[5]; if(b!=0x1D) { out=&gQueuedActors; out[0]=a; out[1]=b; } }
   }
   func_80109D80(); waitPiDmaDone(); func_8022E66C();
   gCurrentViewChanged=1; gCurrentView=&D_25C440; D_800305A4=gLevelId; gEffectState=(u8)gNextLevelId; D_80000320=(u16)gNextLevelId; func_8022EC80();
  }
 }
 if(gNextLevelId!=-1) {
  if(D_80074C00==0) D_80074C00=1;
  if(gLevelId!=0x14) { D_80074BF8=0; return; }
  if(D_80074BF8!=0) D_80074BF8--;
 }
}
