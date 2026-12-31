extern s32 D_25C440; extern u16 D_80000320; extern s8 gCurrentViewChanged; extern s32 gActorSlots; extern s32 gPreviousLevelId; extern s32 gQueuedActors; extern s32 D_800458F0; extern s32 *gCurrentView; extern s32 gNextLevelId; extern s32 gLevelId; extern s32 gLevelTransitionDelayFrames; extern u8 gLevelTransitionStage; extern u8 gEffectState; extern u8 gFreezeUpdates; s32 screen_fade_active(void); void noop_level_transition_hook(void); void wait_pi_dma_done(void); void reset_effect_and_node_state(void); void teardown_active_game_session(void);
/**
 * Runs a pending level change (gNextLevelId != -1) when the transition stage is 1, its frame delay has
 * elapsed and no screen fade is active. It first copies actor slots 1 and 5 into the queued actors
 * when neither is 0x1D, then waits for DMA, resets effect/node state, marks the view changed, saves
 * the current level as the previous level, stores the next level into the effect state, and starts the
 * new level. Otherwise it arms the stage and, only for level 0x14, counts the delay down.
 */
void update_pending_level_transition(void) {
 s32 *actorSlots; s32 *out; s32 a,b;
 if(gNextLevelId!=-1) {
  if(gLevelTransitionStage==1 && gLevelTransitionDelayFrames==0 && !(screen_fade_active()&0xFF)) {
   if(gFreezeUpdates==0 && D_800458F0==0) {
    actorSlots=(s32*)&gActorSlots; a=actorSlots[1]; if(a!=0x1D) { b=actorSlots[5]; if(b!=0x1D) { out=&gQueuedActors; out[0]=a; out[1]=b; } }
   }
   noop_level_transition_hook(); wait_pi_dma_done(); reset_effect_and_node_state();
   gCurrentViewChanged=1; gCurrentView=&D_25C440; gPreviousLevelId=gLevelId; gEffectState=(u8)gNextLevelId; D_80000320=(u16)gNextLevelId; teardown_active_game_session();
  }
 }
 if(gNextLevelId!=-1) {
  if(gLevelTransitionStage==0) gLevelTransitionStage=1;
  if(gLevelId!=0x14) { gLevelTransitionDelayFrames=0; return; }
  if(gLevelTransitionDelayFrames!=0) gLevelTransitionDelayFrames--;
 }
}
