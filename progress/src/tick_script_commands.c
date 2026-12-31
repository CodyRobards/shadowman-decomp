typedef struct { s32 handlerIndex; } ScriptCommand;
typedef struct { s32 pad0; ScriptCommand *(*handler)(ScriptCommand *); } ScriptCommandHandler;
/* Tail of the script queue/transition state at gScriptQueueState. The busy
 * fields at +0x350..+0x368 are entries [2]..[8] of the gScriptBusyFlags busy-flag
 * array that update_and_check_busy_flags ticks and tests. */
typedef struct {
    u8 pad0[4]; s32 *commandLimit; u8 pad8[0x33C]; s32 frameTickTotal; u8 pad348[8]; s32 busyFlag2; u8 pad354[4]; s32 busyFlag4; u8 pad35C[4];
    s32 busyFlag6; s32 busyFlag7; u8 pad368[4]; ScriptCommand *currentCommand; s32 commandIndex;
} ScriptQueueState;
/* 0x14-byte entry of gScriptActorEntries: a callback at +8 (invoked with the
 * entry index by reload_current_scene) plus the two flag bytes used below. */
typedef struct { u8 pad0[0x10]; u8 reloadFlag; u8 letterboxFlag; u8 pad12[2]; } ScriptActorEntry;
/* gEffectState (0x8007DB78) as seen here: +0x8C is the gGameMode byte and
 * +0x90 is the word other code stores as D_8007DC08. Both are reached
 * through this struct (not the alias symbols) to keep the matching code. */
typedef struct { u8 pad0[0x8C]; u8 gameMode; u8 pad8D[3]; s32 queuedGameMode; } GameModeState;
/* +4 is the word also named gFrameTicks; kept as a struct member access. */
typedef struct { s32 pad0; s32 frameTicks; } FrameTicksHolder;
void wait_pi_dma_done(void);
void set_letterbox(s32, s32);
void run_frame_updates(void);
void set_state_value(s32, s32);
void reload_current_scene(void);
void update_wave_playback_position(void);
s32 update_and_check_busy_flags(void);
extern ScriptCommandHandler gScriptCommandHandlers[];
extern s32 D_2286E8;
extern u8 gCurrentViewChanged;
extern s32 gInputHeld;
extern s32 gCurrentActorIndex;
extern u8 gScriptFadeActive;
extern f32 gScriptFadeValue;
extern ScriptCommand *gPendingScriptCommand;
extern s32 gPendingScriptCommandIndex;
extern FrameTicksHolder gFrameCounters;
extern s32 *gCurrentView;
extern s32 gPadPressed;
extern f32 gFrameDelta;
extern s32 gCameraModeIndex;
extern ScriptQueueState gScriptQueueState;
extern u8 D_8007C328;
extern ScriptActorEntry *gScriptActorEntries;
extern GameModeState gEffectState;
extern u8 D_8007DB7A;

/**
 * Per-frame tick of the script command queue (called through a function
 * table, so it has no direct callers).
 *
 * While every scene-transition subsystem is idle, runs queued script
 * commands through their handlers in gScriptCommandHandlers until the
 * command index reaches the limit. Then, for the cutscene camera, applies
 * letterbox bars if the current actor entry asks for them, runs the frame
 * updates, and lets Start (or held D-down) jump straight to a pending
 * script command. When the queue is drained and idle it reloads the scene
 * (reload_current_scene, with a DMA wait and next-scene pointer setup in game
 * modes 4/5). Finally it counts down the channel-3 script fade, reloads
 * the scene again if the current actor entry and D_8007C328 both demand
 * it, and accumulates the frame tick count.
 */
void tick_script_commands(void) {
    while (update_and_check_busy_flags() != 0 && gScriptQueueState.commandIndex < *gScriptQueueState.commandLimit) {
        if (gScriptCommandHandlers[gScriptQueueState.currentCommand->handlerIndex].handler != NULL) {
            gScriptQueueState.currentCommand = gScriptCommandHandlers[gScriptQueueState.currentCommand->handlerIndex].handler(gScriptQueueState.currentCommand);
        }
        gScriptQueueState.commandIndex++;
    }
    if (gCameraModeIndex == 4 && D_8007DB7A == 0 && gScriptActorEntries[gCurrentActorIndex].letterboxFlag != 0) {
        set_letterbox(0x28, 0xF);
    }
    run_frame_updates();
    update_wave_playback_position();
    if (gPendingScriptCommandIndex != -1 && ((gPadPressed & 0x1000) || (gInputHeld & 0x400))) {
        gScriptQueueState.busyFlag2 = 0;
        gScriptQueueState.busyFlag4 = 0;
        gScriptQueueState.busyFlag6 = 0;
        gScriptQueueState.busyFlag7 = 0;
        gScriptQueueState.commandIndex = gPendingScriptCommandIndex;
        gPendingScriptCommandIndex = -1;
        gScriptQueueState.currentCommand = gPendingScriptCommand;
    }
    if (gScriptQueueState.commandIndex >= *gScriptQueueState.commandLimit) {
        if (update_and_check_busy_flags() != 0) {
            if ((u32)(gEffectState.gameMode - 4) < 2U) {
                if (gPendingScriptCommandIndex == -1) {
                    gEffectState.queuedGameMode = 2;
                }
                wait_pi_dma_done();
                reload_current_scene();
                gCurrentViewChanged = 1;
                gCurrentView = &D_2286E8;
            } else {
                reload_current_scene();
            }
        }
    }
    if (gScriptFadeActive != 0) {
        gScriptFadeValue -= gFrameDelta * *(f32 *)0x21D410;
        if (gScriptFadeValue < 0.0f) {
            gScriptFadeValue = 0.0f;
            gScriptFadeActive = 0;
        }
        set_state_value(3, (s32)(gScriptFadeValue * *(f32 *)0x21D414));
    }
    if (gScriptActorEntries[gCurrentActorIndex].reloadFlag != 0 && D_8007C328 != 0) {
        reload_current_scene();
    }
    gScriptQueueState.frameTickTotal += gFrameCounters.frameTicks;
}
