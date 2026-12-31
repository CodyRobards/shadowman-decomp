#define F(p, off) (*(f32 *)((u8 *)(p) + (off)))
#define W(p, off) (*(s32 *)((u8 *)(p) + (off)))
#define H(p, off) (*(s16 *)((u8 *)(p) + (off)))

s32 play_sound(s32, void *, s32);
s32 start_or_update_positional_sound(s16, s32, void *);
void stop_sound_voice(s32);
void set_flag(s32);
s32 flag_is_set(s32);

/**
 * State machine on the owner's state block (at soundBlock+0x6C): state 0 sets the glide target from
 * the base value (flag 0x2D jumps straight there), state 1 waits for the flag, state 2 rate-limits the
 * value toward the target while updating positional sound 0x177 and plays 0x178 on arrival.
 */
void update_sound_glide_state(void *owner) {
    u8 *soundBlock;
    u8 *glideState;
    f32 scaledDelta;
    f32 currentStep;
    f32 baseValue;

    soundBlock = *(u8 **)((u8 *)owner + 8);
    glideState = *(u8 **)(soundBlock + 0x6C);
    switch (W(glideState, 0)) {
    case 0:
        { s32 id = H(owner,20); baseValue = *(volatile f32 *)(soundBlock+28); { f32 a = *(f32 *)0x203354; f32 r; if(id != 190) r = baseValue + a; else r = baseValue + *(f32 *)0x203358; F(glideState,4) = r; } }
        if (flag_is_set(0x2D) != 0) {
            W(glideState, 0) = 3;
            F(soundBlock, 0x1C) = F(glideState, 4);
            return;
        }
        W(glideState, 0) = 1;
        return;
    case 1:
        if (flag_is_set(0x2D) != 0) {
            W(glideState, 0) = 2;
            F(glideState, 8) = 0.0f;
            W(glideState, 0xC) = -1;
        }
        return;
    case 2:
        W(glideState, 0xC) = start_or_update_positional_sound(H(glideState, 0xE), 0x177, soundBlock + 0x24);
        scaledDelta = (F(glideState, 4) - F(soundBlock, 0x1C)) * *(f32 *)0x20335C;
        if (scaledDelta < 0.0f) {
            if (scaledDelta < *(f32 *)0x203360) {
                scaledDelta = *(f32 *)0x203360;
            }
            currentStep = F(glideState, 8);
            if (scaledDelta < currentStep) {
                F(glideState, 8) = currentStep - *(f32 *)0x203364;
            } else {
                F(glideState, 8) = scaledDelta;
            }
        } else {
            if (*(f32 *)0x203368 < scaledDelta) {
                scaledDelta = *(f32 *)0x203368;
            }
            currentStep = F(glideState, 8);
            if (currentStep < scaledDelta) {
                F(glideState, 8) = currentStep + *(f32 *)0x20336C;
            } else {
                F(glideState, 8) = scaledDelta;
            }
        }
        if (fabs((f64)(F(glideState, 4) - F(soundBlock, 0x1C))) < *(f64 *)0x203370) {
            W(glideState, 0) = 3;
            F(soundBlock, 0x1C) = F(glideState, 4);
            set_flag(0x2D);
            stop_sound_voice(W(glideState, 0xC));
            play_sound(0x178, soundBlock + 0x24, 0);
            return;
        }
        F(soundBlock, 0x1C) = F(soundBlock, 0x1C) + F(glideState, 8);
        return;
    }
}

