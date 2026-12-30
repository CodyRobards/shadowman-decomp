extern s32 gLiftDropSteps9;
extern s32 gLiftDropStepsOther;
extern s32 gLevelId;
s32 tick_countdown_timer(void *);
void complete_state_transition(void *);
void send_audio_sound_request(s32, s16, s32, s32);
void apply_level9_lift_step_flags(void);
void apply_other_level_lift_step_flags(void);
typedef struct { s32 a, b, c, d; } Words4;
extern s32 gLiftDropSoundIds;

s32 tick_lift_drop_step_state(void *state) {
    Words4 soundIdTable;
    s32 *stepCounter;
    s32 currentState;
    s32 stepCount;
    s32 newStepCount;
    s32 soundEntryOffset;
    s32 tableRow;
    s8 *soundEntryBase;

    *(Words4 *)&soundIdTable = *(Words4 *)&gLiftDropSoundIds;
    if (gLevelId == 9) {
        stepCounter = &gLiftDropSteps9;
        tableRow = 0;
    } else {
        stepCounter = &gLiftDropStepsOther;
        tableRow = 1;
    }
    currentState = *(s32 *)((s8 *)state + 8);
    switch ((u32)currentState) {
    case 0:
    case 2:
        break;
    case 1:
        if (tick_countdown_timer(state) != 0) {
            stepCount = *stepCounter;
            if (stepCount < 5) {
                newStepCount = stepCount + 1;
                *stepCounter = newStepCount;
                soundEntryOffset = tableRow * 8;
                if (newStepCount == 5) {
                    soundEntryOffset += 4;
                }
                soundEntryBase = (s8 *)&soundIdTable + soundEntryOffset;
                send_audio_sound_request(0, (s16) *(u16 *)(soundEntryBase + 2), 1, 0x7F);
                if (gLevelId == 9) {
                    apply_level9_lift_step_flags();
                } else {
                    apply_other_level_lift_step_flags();
                }
            }
            *(s32 *)((s8 *)state + 8) = 3;
        }
        break;
    case 3:
        complete_state_transition(state);
        break;
    }
    return 1;
}
