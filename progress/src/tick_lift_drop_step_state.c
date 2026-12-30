typedef struct { s32 a, b, c, d; } Words4;
extern s32 D_20289C;
extern s32 gLiftDropSteps9;
extern s32 gLiftDropStepsOther;
extern s32 gLevelId;
s32 tick_countdown_timer(void *);
void complete_state_transition(void *);
void send_audio_sound_request(s32, s16, s32, s32);
void apply_level9_lift_step_flags(void);
void apply_other_level_lift_step_flags(void);

s32 tick_lift_drop_step_state(void *arg0) {
    Words4 sp10;
    s32 *var_s0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_s1;
    s8 *temp;

    *(Words4 *)&sp10 = *(Words4 *)&D_20289C;
    if (gLevelId == 9) {
        var_s0 = &gLiftDropSteps9;
        var_s1 = 0;
    } else {
        var_s0 = &gLiftDropStepsOther;
        var_s1 = 1;
    }
    temp_v1 = *(s32 *)((s8 *)arg0 + 8);
    switch ((u32)temp_v1) {
    case 0:
    case 2:
        break;
    case 1:
        if (tick_countdown_timer(arg0) != 0) {
            temp_v1_2 = *var_s0;
            if (temp_v1_2 < 5) {
                temp_v1_3 = temp_v1_2 + 1;
                *var_s0 = temp_v1_3;
                var_a0 = var_s1 * 8;
                if (temp_v1_3 == 5) {
                    var_a0 += 4;
                }
                temp = (s8 *)&sp10 + var_a0;
                send_audio_sound_request(0, (s16) *(u16 *)(temp + 2), 1, 0x7F);
                if (gLevelId == 9) {
                    apply_level9_lift_step_flags();
                } else {
                    apply_other_level_lift_step_flags();
                }
            }
            *(s32 *)((s8 *)arg0 + 8) = 3;
        }
        break;
    case 3:
        complete_state_transition(arg0);
        break;
    }
    return 1;
}
