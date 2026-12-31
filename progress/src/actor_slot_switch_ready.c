extern u16 gCameraMotionId;
extern s32 gCameraModeIndex;
extern u8 gEffectState[];
extern s32 gCameraSlotCounter;
extern f32 gTransitionRadiusSq;
extern s32 flag_is_set(s32);

/**
 * Reports whether the game is ready for a D-pad press to load, restore or unload an actor slot (the
 * check update_actor_slot_input applies before handling one). It is ready only outside camera motions
 * 0x7E and 0x88-0x8D, in camera modes 0 or 6, while effect updates are not frozen (gEffectState byte
 * 0x23 is 0), the slot counter gCameraSlotCounter is below 3, and the transition radius is still at its
 * default; then either flag 0x1A is set or the effect-state override byte at +0x8D is clear.
 */
s32 actor_slot_switch_ready(void) {
    u8 *effectState;
    if (gCameraMotionId - 0x8C >= 2U && gCameraMotionId - 0x88 >= 2U && (s16)gCameraMotionId != 0x7E) {
        if (gCameraModeIndex == 0 || gCameraModeIndex == 6) {
            effectState = gEffectState;
            if (effectState[0x23] == 0 && gCameraSlotCounter < 3 && gTransitionRadiusSq == *(f32 *)0x2182A0) {
                if (flag_is_set(0x1A) != 0 || effectState[0x8D] == 0) return 1;
            }
        }
    }
    return 0;
}

