/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 play_sound(M2C_UNK, void *, M2C_UNK);        /* extern */
M2C_UNK stop_sound_voice(s32);                         /* extern */
extern f32 gFrameDelta;

typedef struct { int field_0; float field_4; int field_8; int field_C; float field_10; int field_14; int field_18; } __repair_record_temp_s0;
typedef struct { s32 w[3]; } __repair_words3;

/* Locals: soundState is the emitter/owner block reached through owner+8,
 * voiceRecord is reached through soundState+0x6C. In voiceRecord,
 * field_4 is the fade-in target, field_10 the fade-out target and
 * field_18 the playing voice id (-1 when silent). */
/**
 * Per-frame update of a fading sound (mode in soundState+0x7A):
 * mode 0 copies the emitter block at soundState+0x24 into the voice
 * record (twice), clears the voice id, lowers the fade-out target by a
 * fixed amount and arms mode 1; mode 1 raises the fade value at
 * soundState+0x28 by gFrameDelta toward the fade-in target, playing
 * sound 0x1C9 while fading and stopping its voice when the target is
 * reached; mode 2 lowers the fade value toward the fade-out target the
 * same way, then returns to mode 1.
 */
void update_fading_sound(void *owner) {
    f32 fadedValueIn;
    f32 fadedValueOut;
    f32 currentFade;
    f32 fadeInTarget;
    f32 currentFadeOut;
    f32 fadeOutTarget;
    s16 mode;
    s32 voiceId;
    s32 voiceIdOut;
    void *voiceRecord;
    void *soundState;

    soundState = M2C_FIELD(owner, void **, 8);
    mode = M2C_FIELD(soundState, s16 *, 0x7A);
    voiceRecord = M2C_FIELD(soundState, void **, 0x6C);
    switch (mode) {                              /* irregular */
    case 0:
        M2C_FIELD(voiceRecord, __repair_words3 *, 0x0) = *(__repair_words3 *) ((s8 *) soundState + 0x24);
        M2C_FIELD(voiceRecord, __repair_words3 *, 0xC) = *(__repair_words3 *) ((s8 *) soundState + 0x24);
        ((__repair_record_temp_s0*)voiceRecord)->field_18 = -1;
        ((__repair_record_temp_s0*)voiceRecord)->field_10 = (f32) (((__repair_record_temp_s0*)voiceRecord)->field_10 - *(f32 *)0x203404);
        M2C_FIELD(soundState, s16 *, 0x7A) = 1;
        return;
    case 1:
        currentFade = M2C_FIELD(soundState, f32 *, 0x28);
        if (currentFade < ((__repair_record_temp_s0*)voiceRecord)->field_4) {
            fadedValueIn = currentFade + gFrameDelta;
            M2C_FIELD(soundState, f32 *, 0x28) = fadedValueIn;
            fadeInTarget = ((__repair_record_temp_s0*)voiceRecord)->field_4;
            if (fadeInTarget < fadedValueIn) {
                M2C_FIELD(soundState, f32 *, 0x28) = fadeInTarget;
                voiceId = ((__repair_record_temp_s0*)voiceRecord)->field_18;
                if (voiceId != -1) {
                    stop_sound_voice(voiceId);
                    ((__repair_record_temp_s0*)voiceRecord)->field_18 = -1;
                    return;
                }
            } else if (((__repair_record_temp_s0*)voiceRecord)->field_18 == -1) {
                ((__repair_record_temp_s0*)voiceRecord)->field_18 = play_sound(0x1C9, soundState + 0x24, 1);
                return;
            }
        } else {
            return;
        }
        break;
    case 2:
        currentFadeOut = M2C_FIELD(soundState, f32 *, 0x28);
        if (((__repair_record_temp_s0*)voiceRecord)->field_10 < currentFadeOut) {
            fadedValueOut = currentFadeOut - gFrameDelta;
            M2C_FIELD(soundState, f32 *, 0x28) = fadedValueOut;
            fadeOutTarget = ((__repair_record_temp_s0*)voiceRecord)->field_10;
            if (fadedValueOut < fadeOutTarget) {
                M2C_FIELD(soundState, f32 *, 0x28) = fadeOutTarget;
                voiceIdOut = ((__repair_record_temp_s0*)voiceRecord)->field_18;
                if (voiceIdOut != -1) {
                    stop_sound_voice(voiceIdOut);
                    ((__repair_record_temp_s0*)voiceRecord)->field_18 = -1;
                }
            } else if (((__repair_record_temp_s0*)voiceRecord)->field_18 == -1) {
                ((__repair_record_temp_s0*)voiceRecord)->field_18 = play_sound(0x1C9, soundState + 0x24, 1);
            }
        }
        M2C_FIELD(soundState, s16 *, 0x7A) = 1;
        break;
    }
}
