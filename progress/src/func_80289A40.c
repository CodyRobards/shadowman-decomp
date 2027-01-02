/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void accumulate_actor_velocity_and_move(void); /* matched callee */
void actor_attack_nearest_visible_node(s32); /* matched callee */
s32 advance_actor_to_target_node(s32); /* matched callee */
void apply_actor_damage(void); /* matched callee */
s32 check_actor_effect_timer(s32, u32); /* matched callee */
void commit_actor_attack(s32); /* matched callee */
void copy_body_position_to_actor(void); /* matched callee */
s32 flag_is_set(s32); /* matched callee */
s32 force_play_actor_anim(s32, s32); /* matched callee */
void forward_actor_sound_command(s32, s32, s32); /* matched callee */
f32 get_actor_yaw_difference(void); /* matched callee */
int get_state_value(int); /* matched callee */
s32 play_actor_anim(s32, s32); /* matched callee */
void play_actor_anim_if_not_playing(s32, s32, s32, s32); /* matched callee */
s32 play_actor_state_animation(s32, s32, s32, s32); /* matched callee */
void play_random_actor_anim_until_done(s32, s32, s32); /* matched callee */
s32 play_sound(s16, s32, s32); /* matched callee */
void queue_sound(s16, s32, s32); /* matched callee */
u32 random_next(void); /* matched callee */
s32 refresh_actor_line_of_sight_if_due(void); /* matched callee */
void refresh_body_variant(s32); /* matched callee */
void reset_actor_action_state(void); /* matched callee */
void send_audio_sound_request(s32, s16, s32, s32); /* matched callee */
void noop_player_state_transition_hook(s32); /* extern */
void set_actor_state(u8); /* extern */
M2C_UNK set_flag(M2C_UNK);                          /* extern */
M2C_UNK set_mem(M2C_UNK *, M2C_UNK, M2C_UNK);       /* extern */
s32 set_state_if_anim_done(M2C_UNK);                /* extern */
M2C_UNK set_state_if_anim_done_with_weapon_init(M2C_UNK); /* extern */
M2C_UNK spawn_object(M2C_UNK *, s32, M2C_UNK, M2C_UNK, s32, M2C_UNK *); /* extern */
M2C_UNK trace_and_record_floor_height();            /* extern */
f32 trace_floor_height(s32, s32, s32); /* extern */
s32 trace_player_to_camera_los();                   /* extern */
M2C_UNK transform_motion_point(void *, M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
s32 try_commit_actor_attack(s32); /* extern */
M2C_UNK try_play_actor_anim_pair(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 try_record_actor_aim(s8, f32); /* extern */
s32 try_start_actor_attack(f32, s32); /* extern */
M2C_UNK turn_body_toward_actor_yaw(M2C_UNK);        /* extern */
M2C_UNK turn_body_yaw(f32);                         /* extern */
M2C_UNK update_actor_airborne_flag();               /* extern */
M2C_UNK update_actor_attack_or_move_to_goal_node(M2C_UNK); /* extern */
M2C_UNK update_actor_lunge_attack_step();           /* extern */
void update_object_rotation_matrix(s32); /* extern */
M2C_UNK update_weapon_model_blink(M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_203D80;
extern M2C_UNK D_800355B0;
extern s32 D_800458F0;
extern s8 D_8007AFE2;
extern M2C_UNK *gActor;
extern u8 gAreaEntrySlotClaimedFlags;
extern M2C_UNK gAreaEntrySlotIds;
extern s32 gBody;
extern s32 gInputHeld;
extern s32 gLevelId;

typedef struct {
    char pad0[0x14];
    s8 m14;
    char pad15[0x17];
    s16 m2C;
    char pad2E[0xA];
    u8 m38;
    char pad39[0x2];
    u8 m3B;
    u8 m3C;
    char pad3D[0x3];
    u8 m40;
    char pad41[0x3];
    s32 m44;
    s32 m48;
    char pad4C[0x8];
    s8 m54;
    char pad55[0x5];
    s16 m5A;
    char pad5C[0x10];
    f32 m6C;
    f32 m70;
    f32 m74;
    f32 m78;
    char pad7C[0x8];
    f32 m84;
    char pad88[0x8];
    u16 m90;
    char pad92[0x1E];
    f32 mB0;
    f32 mB4;
    f32 mB8;
    char padBC[0x4];
    f32 mC0;
    f32 mC4;
    f32 mC8;
    char padCC[0x40];
    void *m10C;
} Rec_func_80289A40_gActor;
typedef struct {
    char pad0[0xC];
    s32 mC;
    f32 m10;
    s32 m14;
    char pad18[0x4];
    f32 m1C;
    char pad20[0x4];
    f32 m24;
    f32 m28;
    f32 m2C;
    char pad30[0x34];
    void *m64;
} Rec_func_80289A40_gBody;
typedef struct {
    char pad0[0x4];
    f32 m4;
} Rec_func_80289A40_D_8004E058;
extern Rec_func_80289A40_D_8004E058 D_8004E058;
typedef struct {
    char pad0[0x4];
    s32 m4;
    char pad8[0x4];
    s32 mC;
    char pad10[0x4];
    s32 m14;
    char pad18[0x4];
    s32 m1C;
} Rec_func_80289A40_gActorSlots;
extern Rec_func_80289A40_gActorSlots gActorSlots;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_80289A40_gFrameCounters;
extern Rec_func_80289A40_gFrameCounters gFrameCounters;
typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_80289A40_gCamera;
extern Rec_func_80289A40_gCamera gCamera;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80289A40_D_8004EC88;
extern Rec_func_80289A40_D_8004EC88 D_8004EC88;
typedef struct {
    char pad0[0xB8];
    f32 mB8;
} Rec_func_80289A40_temp_v1_2;
typedef struct {
    char pad0[0x1C];
    u16 m1C;
} Rec_func_80289A40_temp_v1_3;
typedef struct {
    char pad0[8];
    s16 m8;
    char padA[0x2A];
} LevelEntry_80289A40;
extern LevelEntry_80289A40 gLevels[];
typedef struct {
    char pad0[0x1C];
    f32 m1C;
    char pad20[0xC];
    f32 m2C;
    char pad30[4];
    f32 m34;
    char pad38[0x34];
} WeaponEntry_80289A40;
extern WeaponEntry_80289A40 gWeaponInfo[];

void func_80289A40(void) {
    f32 sp18[3];
    f32 sp28[3];
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    f32 temp_fv0_6;
    f32 temp_fv0_8;
    f32 temp_fv0_9;
    f32 temp_fv0_7;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv0f_4;
    f32 var_fv0f;
    s16 temp_v0;
    s32 temp_v0_5;
    s32 temp_flags;
    u8 var_s0;
    s32 temp_ret;
    u8 temp_v0_2;
    u8 temp_v0_3;
    u8 temp_v0_4;
    u8 temp_v1;
    void *temp_v1_3;
    WeaponEntry_80289A40 *temp_wp1;
    WeaponEntry_80289A40 *temp_wp2;

    set_mem(&sp18, 0, 0xC);
    if (D_800458F0 == 1) {
        trace_and_record_floor_height();
        (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & ~0x10);
        refresh_body_variant(gBody);
        return;
    }
    M2C_FIELD((((Rec_func_80289A40_gBody *) gBody)->m64), s16 *, 0xC) = 0;
    M2C_FIELD((((Rec_func_80289A40_gBody *) gBody)->m64), s16 *, 0xE) = 0;
    M2C_FIELD((((Rec_func_80289A40_gBody *) gBody)->m64), s16 *, 0x10) = 0;
    update_object_rotation_matrix(gBody);
    if (gAreaEntrySlotClaimedFlags == 0) {
        if (M2C_FIELD(&gAreaEntrySlotIds, s16 *, 0) != -1) {
            (((Rec_func_80289A40_gActor *) gActor)->m38) = (u8) M2C_FIELD(&gAreaEntrySlotIds, u8 *, 1);
            copy_body_position_to_actor();
            temp_v0 = (u16) M2C_FIELD(&gAreaEntrySlotIds, s16 *, 0) - 1;
            switch (temp_v0) {                      /* switch 1 */
            case 0:                                 /* switch 1 */
                if (gLevels[gLevelId].m8 == 0) {
                    if (flag_is_set(0x67) == 0) {
                        gAreaEntrySlotClaimedFlags = 1;
                        send_audio_sound_request(0, 0xB, 1, 0x7F);
                        set_flag(0x67);
                        force_play_actor_anim(3, 0);
                        (((Rec_func_80289A40_gBody *) gBody)->m28) = (f32) ((((Rec_func_80289A40_gBody *) gBody)->m28) - *(f32 *)0x2151D8);
                        reset_actor_action_state();
                        temp_flags = (((Rec_func_80289A40_gActor *) gActor)->m44);
                        temp_flags &= ~0x80;
                        temp_fv0_9 = (f32) gWeaponInfo[(((Rec_func_80289A40_gActor *) gActor)->m40)].m34;
                        temp_flags &= 0xFFFDFFFF;
                        (((Rec_func_80289A40_gActor *) gActor)->m44) = temp_flags;
                        (((Rec_func_80289A40_gActor *) gActor)->mB4) = temp_fv0_9;
                        temp_fs0 = (((Rec_func_80289A40_gBody *) gBody)->m28);
                        (((Rec_func_80289A40_gActor *) gActor)->mB0) = trace_floor_height(*(s32 *)&(((Rec_func_80289A40_gBody *) gBody)->m24), *(s32 *)&(((Rec_func_80289A40_gBody *) gBody)->m28), *(s32 *)&(((Rec_func_80289A40_gBody *) gBody)->m2C));
                        set_actor_state(0x14);
                        (((Rec_func_80289A40_gBody *) gBody)->m28) = temp_fs0;
                        goto block_23;
                    }
                }
                break;
            case 1:                                 /* switch 1 */
                if (gLevels[gLevelId].m8 == 0) {
                    if (flag_is_set(0x68) == 0) {
                        send_audio_sound_request(0, 0xB, 1, 0x7F);
                        gAreaEntrySlotClaimedFlags = 1;
                        reset_actor_action_state();
                        set_flag(0x68);
                        force_play_actor_anim(3, 0);
                        (((Rec_func_80289A40_gBody *) gBody)->m28) = (f32) ((((Rec_func_80289A40_gBody *) gBody)->m28) - *(f32 *)0x2151DC);
                        (((Rec_func_80289A40_gActor *) gActor)->mB4) = (f32) gWeaponInfo[(((Rec_func_80289A40_gActor *) gActor)->m40)].m34;
                        (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & ~0x80);
                        (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & 0xFFFDFFFF);
                        temp_fs0_2 = (((Rec_func_80289A40_gBody *) gBody)->m28);
                        (((Rec_func_80289A40_gActor *) gActor)->mB0) = trace_floor_height(*(s32 *)&(((Rec_func_80289A40_gBody *) gBody)->m24), *(s32 *)&(((Rec_func_80289A40_gBody *) gBody)->m28), *(s32 *)&(((Rec_func_80289A40_gBody *) gBody)->m2C));
                        set_actor_state(0x14);
                        (((Rec_func_80289A40_gBody *) gBody)->m28) = temp_fs0_2;
                        goto block_23;
                    }
                }
                break;
            case 2:                                 /* switch 1 */
                if (gLevels[gLevelId].m8 == 0) {
                    if (flag_is_set(0xA7) != 0) {
                        if (flag_is_set(0x69) == 0) {
                            Rec_func_80289A40_gActor *act;
                            WeaponEntry_80289A40 *wp1;
                            WeaponEntry_80289A40 *wp2;
                            u16 k2;
                            f32 f1;
                            f32 f2;
                            gAreaEntrySlotClaimedFlags = 1;
                            reset_actor_action_state();
                            (((Rec_func_80289A40_gActor *) gActor)->mC8) = *(f32 *)(f32 *)0x2151E0;
                            turn_body_yaw(*(f32 *)0x2151E4);
                            send_audio_sound_request(0, 0xB, 1, 0x7F);
                            set_flag(0x69);
                            act = (Rec_func_80289A40_gActor *) gActor;
                            wp1 = &gWeaponInfo[act->m40];
                            k2 = act->m40;
                            wp2 = &gWeaponInfo[k2];
                            f1 = (f32) wp1->m34;
                            f2 = (f32) wp2->m1C;
                            act->mB4 = f1;
                            act->mB8 = f2;
                            set_actor_state(1);
                        }
                    }
                }
                break;
            case 3:                                 /* switch 1 */
                if (gLevels[gLevelId].m8 == 0) {
                    if (flag_is_set(0x6A) == 0) {
                        Rec_func_80289A40_gActor *act;
                        WeaponEntry_80289A40 *wp1;
                        WeaponEntry_80289A40 *wp2;
                        u16 k2;
                        f32 f1;
                        f32 f2;
                        set_flag(0x6A);
                        gAreaEntrySlotClaimedFlags = 1;
                        (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & ~0x10);
                        send_audio_sound_request(0, 0xB, 1, 0x7F);
                        reset_actor_action_state();
                        act = (Rec_func_80289A40_gActor *) gActor;
                        wp1 = &gWeaponInfo[act->m40];
                        k2 = act->m40;
                        wp2 = &gWeaponInfo[k2];
                        f1 = (f32) wp1->m1C;
                        f2 = (f32) wp2->m34;
                        act->mB8 = f1;
                        act->mB4 = f2;
                        set_actor_state(1);
                        noop_player_state_transition_hook(-1);
                        goto block_23;
                    }
                }
                break;
            case 4:                                 /* switch 1 */
                if (flag_is_set(0x6B) == 0) {
                    Rec_func_80289A40_gActor *act;
                    WeaponEntry_80289A40 *wp1;
                    WeaponEntry_80289A40 *wp2;
                    u16 k2;
                    f32 f1;
                    f32 f2;
                    set_flag(0x6B);
                    gAreaEntrySlotClaimedFlags = 1;
                    reset_actor_action_state();
                    send_audio_sound_request(0, 0xB, 1, 0x7F);
                    set_actor_state(1);
                    act = (Rec_func_80289A40_gActor *) gActor;
                    wp1 = &gWeaponInfo[act->m40];
                    k2 = act->m40;
                    wp2 = &gWeaponInfo[k2];
                    f1 = (f32) wp1->m1C;
                    f2 = (f32) wp2->m34;
                    act->mB8 = f1;
                    act->mB4 = f2;
                    noop_player_state_transition_hook(-1);
                    (((Rec_func_80289A40_gActor *) gActor)->mC0) = *(f32 *)(f32 *)0x2151E8;
                    (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & ~0x10);
                    goto block_23;
                }
                break;
            case 5:                                 /* switch 1 */
                reset_actor_action_state();
                gAreaEntrySlotClaimedFlags = 1;
                send_audio_sound_request(0, 0xB, 1, 0x7F);
                goto block_22;
block_22:
                set_actor_state(1);
                noop_player_state_transition_hook(-1);
                goto block_23;
            }
        } else {
block_23:
            ;
        }
        if (gAreaEntrySlotClaimedFlags == 0) {
            Rec_func_80289A40_gActor *act;
            s32 t;
            act = (Rec_func_80289A40_gActor *) gActor;
            t = act->m44 | 0x10;
            D_8004E058.m4 = *(f32 *)(f32 *)0x2151EC;
            act->m44 = t;
            return;
        }
        goto block_26;
    }
block_26:
    if ((u8) (((Rec_func_80289A40_gActor *) gActor)->m38) >= 3U) {
        update_actor_airborne_flag();
    }
    if (refresh_actor_line_of_sight_if_due() & 0xFF) {
        temp_fs0_3 = (((Rec_func_80289A40_gActor *) gActor)->m6C);
        get_actor_yaw_difference();
        if ((((Rec_func_80289A40_gActor *) gActor)->m38) == 6) {
            var_s0 = 0;
            (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & 0xFEFFFFFF);
            if (get_state_value(5) != 0) {
                if (gActorSlots.m4 == 0xA) {
                    s32 tbool;
                    tbool = gActorSlots.mC != 0;
                    var_s0 = tbool;
                }
                if (gActorSlots.m14 == 0xA) {
                    if (gActorSlots.m1C != 0) {
                        var_s0 = 1;
                    }
                }
            }
            if (var_s0 == 1) {
                (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) | 0x01000000);
            }
        }
        if (((u8) (((Rec_func_80289A40_gActor *) gActor)->m38) < 6U) && ((((Rec_func_80289A40_gActor *) gActor)->m44) & 0x01000000)) {
            temp_fv0 = (((Rec_func_80289A40_gActor *) gActor)->mB4) - (f32) gFrameCounters.m4;
            (((Rec_func_80289A40_gActor *) gActor)->mB4) = temp_fv0;
            if (temp_fv0 < 0.0f) {
                (((Rec_func_80289A40_gActor *) gActor)->mB4) = 0.0f;
                set_actor_state(0x17);
            }
        }
        (((Rec_func_80289A40_gActor *) gActor)->m48) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m48) | 0x4000);
        apply_actor_damage();
        update_weapon_model_blink(0x2D, 0x2C);
        if ((((Rec_func_80289A40_gActor *) gActor)->m38) == 6) {
            temp_fv0_2 = (((Rec_func_80289A40_gActor *) gActor)->mC4) - (f32) gFrameCounters.m4;
            (((Rec_func_80289A40_gActor *) gActor)->mC4) = temp_fv0_2;
            if (temp_fv0_2 < 0.0f) {
                (((Rec_func_80289A40_gActor *) gActor)->mC4) = (f32) (((s32) random_next() % 200) + 0xC8);
                noop_player_state_transition_hook(-1);
            }
        }
        temp_fv0f = (((Rec_func_80289A40_gBody *) gBody)->m24) - gCamera.m24;
        temp_fv0_3 = (((Rec_func_80289A40_gBody *) gBody)->m2C) - gCamera.m2C;
        D_8004E058.m4 = (f32) ((temp_fv0f * temp_fv0f) + (temp_fv0_3 * temp_fv0_3));
        temp_v1 = (((Rec_func_80289A40_gActor *) gActor)->m3B);
        switch (temp_v1) {                          /* switch 2 */
        case 0:                                     /* switch 2 */
            play_actor_state_animation(7, 7, 7, 0x4B);
            if ((flag_is_set(0x81) == 0) && ((((Rec_func_80289A40_gActor *) gActor)->m90) == 0)) {
                D_8007AFE2 = 1;
                (((Rec_func_80289A40_gActor *) gActor)->m90) = 1U;
                transform_motion_point((((Rec_func_80289A40_gActor *) gActor)->m10C), 0x13, &sp18, &sp28);
                spawn_object(&sp28, gBody + 0x18, 0x14, 0, 0, &D_203D80);
            }
            D_8004E058.m4 = *(f32 *)(f32 *)0x215254;
            return;
        case 1:                                     /* switch 2 */
            temp_fv0f_2 = (((Rec_func_80289A40_gActor *) gActor)->mC8);
            if (temp_fv0f_2 > 0.0f) {
                temp_fv0_4 = temp_fv0f_2 - (f32) gFrameCounters.m4;
                (((Rec_func_80289A40_gActor *) gActor)->mC8) = temp_fv0_4;
                if (temp_fv0_4 <= 0.0f) {
                    (((Rec_func_80289A40_gActor *) gActor)->mC8) = 0.0f;
                    noop_player_state_transition_hook(-1);
                }
            }
            temp_fv0f_3 = (((Rec_func_80289A40_gActor *) gActor)->mC0);
            if (temp_fv0f_3 > 0.0f) {
                temp_fv0_5 = temp_fv0f_3 - (f32) gFrameCounters.m4;
                (((Rec_func_80289A40_gActor *) gActor)->mC0) = temp_fv0_5;
                if (temp_fv0_5 <= 0.0f) {
                    set_actor_state(0x16);
                }
            }
            try_start_actor_attack(gWeaponInfo[(((Rec_func_80289A40_gActor *) gActor)->m40)].m2C, 2);
            return;
        case 2:                                     /* switch 2 */
            (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & 0xFFFF7FFF);
            if ((try_commit_actor_attack(6) & 0xFF) == 1) {
                noop_player_state_transition_hook(-1);
            } else {
                advance_actor_to_target_node(4);
                play_actor_anim(0xD, 0x7D);
            }
            goto block_123;
        default:                                    /* switch 2 */
            goto block_123;
        case 4:                                     /* switch 2 */
            update_actor_attack_or_move_to_goal_node(5);
            goto block_123;
        case 11:                                    /* switch 2 */
            actor_attack_nearest_visible_node(5);
            return;
        case 5:                                     /* switch 2 */
            play_actor_anim_if_not_playing(0xD, 0xD, 0xD, 0x4B);
            turn_body_toward_actor_yaw(2);
            if ((((Rec_func_80289A40_gActor *) gActor)->m3C) != 3) {
                goto block_123;
            }
            return;
        case 6:                                     /* switch 2 */
            turn_body_toward_actor_yaw(0xA);
            if ((((Rec_func_80289A40_gActor *) gActor)->m3B) == 0xA) {
                force_play_actor_anim(8, 0x64);
                return;
            }
            play_actor_anim_if_not_playing(0xD, 0xD, 0xD, 0x4B);
            return;
        case 10:                                    /* switch 2 */
            if ((u8) (((Rec_func_80289A40_gActor *) gActor)->m38) < 6U) {
                if ((trace_player_to_camera_los() & 0xFF) == 1) {
                    goto block_88;
                }
                if ((try_record_actor_aim(2, temp_fs0_3) & 0xFF) == 1) {
                    goto block_123;
                }
                goto block_85;
            }
            if (((D_8004EC88.m0 == gBody) || (D_8004EC88.m4 == gBody)) && (gInputHeld & 0x01800020)) {
                var_fv0f = (((Rec_func_80289A40_gActor *) gActor)->m84);
                var_fv0f += *(f32 *)0x215258;
                if (var_fv0f < 0.0f) {
                    var_fv0f += *(f32 *)0x21525C;
                }
                temp_fv0_6 = *(f32 *)0x215260;
                if (temp_fv0_6 < var_fv0f) {
                    var_fv0f -= temp_fv0_6;
                }
                temp_fv0_7 = *(f32 *)0x215264;
                (((Rec_func_80289A40_gBody *) gBody)->m1C) = var_fv0f;
                temp_v1_3 = gActor;
                if (!(temp_fv0_7 <= var_fv0f)) {
                    temp_ret = (s32) var_fv0f;
                } else {
                    temp_ret = ((s32) (var_fv0f - temp_fv0_7) | 0x80000000);
                }
                (((Rec_func_80289A40_gActor *) temp_v1_3)->m2C) = (s16) temp_ret;
                update_object_rotation_matrix(gBody);
                goto block_85;
            }
            if ((try_record_actor_aim(2, temp_fs0_3) & 0xFF) == 1) {
                goto block_123;
            }
block_85:
            (((Rec_func_80289A40_gActor *) gActor)->m54) = 0xA;
            temp_fv0f_4 = (((Rec_func_80289A40_gActor *) gActor)->mB8);
            if (temp_fv0f_4 > 0.0f) {
                temp_fv0_8 = temp_fv0f_4 - (f32) gFrameCounters.m4;
                (((Rec_func_80289A40_gActor *) gActor)->mB8) = temp_fv0_8;
                if (temp_fv0_8 <= 0.0f) {
                    (((Rec_func_80289A40_gActor *) gActor)->mB8) = 0.0f;
block_88:
                    set_actor_state(0x16);
                    goto block_123;
                }
            }
            if ((((Rec_func_80289A40_gActor *) gActor)->m38) == 6) {
                if ((set_state_if_anim_done(2) & 0xFF) == 1) {
                    force_play_actor_anim(0xD, 0x7D);
                    return;
                }
            } else if ((set_state_if_anim_done(0x18) & 0xFF) == 1) {
                (((Rec_func_80289A40_gActor *) gActor)->m14) = 0x14;
                force_play_actor_anim(3, 0x4B);
                return;
            }
            return;
        case 24:                                    /* switch 2 */
            if ((((Rec_func_80289A40_gActor *) gActor)->m14) <= 0) {
                (((Rec_func_80289A40_gActor *) gActor)->m70) = (f32) gCamera.m24;
                (((Rec_func_80289A40_gActor *) gActor)->m74) = (f32) gCamera.m28;
                (((Rec_func_80289A40_gActor *) gActor)->m78) = (f32) gCamera.m2C;
                (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) | 0x40);
                commit_actor_attack(6);
                return;
            }
            return;
        case 3:                                     /* switch 2 */
            if ((((Rec_func_80289A40_gActor *) gActor)->m44) & 0x01000000) {
                set_actor_state(0x17);
                goto block_123;
            }
            update_actor_lunge_attack_step();
            return;
        case 15:                                    /* switch 2 */
            play_actor_anim(0, 0x64);
            turn_body_toward_actor_yaw(2);
            return;
        case 12:                                    /* switch 2 */
            play_random_actor_anim_until_done(2, (s32) &D_800355B0, 2);
            goto block_123;
        case 14:                                    /* switch 2 */
            if (M2C_FIELD((((Rec_func_80289A40_gActor *) gActor)->m10C), s16 *, 4) == 0x14) {
                (((Rec_func_80289A40_gActor *) gActor)->m5A) = 1;
                (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & ~0x2000);
            }
            try_play_actor_anim_pair(0xB, 0x14, 0xA);
            if ((set_state_if_anim_done(0xD) & 0xFF) && (gLevels[gLevelId].m8 == 0)) {
                queue_sound((random_next() & 0x10) ? 0x32 : 0x33, 0x3F, 0x7FFF);
            }
            goto block_123;
        case 13:                                    /* switch 2 */
            play_actor_anim(0xC, 0x4B);
            set_state_if_anim_done_with_weapon_init(2);
            goto block_123;
        case 16:                                    /* switch 2 */
        case 18:                                    /* switch 2 */
            set_actor_state(2);
            goto block_123;
        case 20:                                    /* switch 2 */
            noop_player_state_transition_hook(-1);
                        (((Rec_func_80289A40_temp_v1_3 *) (((Rec_func_80289A40_gActor *) gActor)->m10C))->m1C) = (u16) ((((Rec_func_80289A40_temp_v1_3 *) (((Rec_func_80289A40_gActor *) gActor)->m10C))->m1C) | 0x60);
            (((Rec_func_80289A40_gBody *) gBody)->m10) = *(f32 *)(f32 *)0x215268;
            if ((((Rec_func_80289A40_gBody *) gBody)->m28) < (((Rec_func_80289A40_gActor *) gActor)->mB0)) {
                (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) | 0x20080);
                (((Rec_func_80289A40_gBody *) gBody)->m28) = (((Rec_func_80289A40_gActor *) gActor)->mB0);
                (((Rec_func_80289A40_gBody *) gBody)->m10) = 0.0f;
                (((Rec_func_80289A40_gActor *) gActor)->m54) = 0xA;
                if ((((Rec_func_80289A40_gActor *) gActor)->m38) == 1) {
                    play_sound(0x11E, gBody + 0x24, 0);
                } else {
                    play_sound(0x111, gBody + 0x24, 0);
                }
                set_actor_state(2);
            }
            (((Rec_func_80289A40_gBody *) gBody)->mC) = 0;
            (((Rec_func_80289A40_gBody *) gBody)->m14) = 0;
            (((Rec_func_80289A40_gBody *) gBody)->m28) = (f32) ((((Rec_func_80289A40_gBody *) gBody)->m28) + (((Rec_func_80289A40_gBody *) gBody)->m10));
            return;
        case 21:                                    /* switch 2 */
            (((Rec_func_80289A40_gActor *) gActor)->m54) = 0xA;
            play_actor_anim(0x10, 0x7D);
            set_state_if_anim_done(2);
            goto block_123;
        case 22:                                    /* switch 2 */
            (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) | 0x10000);
            (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) | 0x01000000);
            set_actor_state(4);
            goto block_123;
        case 23:                                    /* switch 2 */
            temp_v0_5 = (((Rec_func_80289A40_gActor *) gActor)->m44);
            temp_v0_5 &= ~0x80;
            temp_v0_5 &= 0xF7FFFFFF;
            temp_v0_5 &= ~2;
            (((Rec_func_80289A40_gActor *) gActor)->m44) = temp_v0_5;
            noop_player_state_transition_hook(-1);
            temp_v0_5 = check_actor_effect_timer((s32) gActor, 6U);
            if (temp_v0_5 == 1) {
                goto block_123;
            }
            switch (temp_v0_5) {
            case 0:
                forward_actor_sound_command(6, (s32) gActor, gBody);
                break;
            case 2:
                M2C_FIELD(&gAreaEntrySlotIds, s16 *, 0) = -1;
                gAreaEntrySlotClaimedFlags = 0;
                force_play_actor_anim(3, 0x64);
                (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & ~0x80);
                (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) | 0x10010);
                (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & ~2);
                (((Rec_func_80289A40_gActor *) gActor)->m44) = (s32) ((((Rec_func_80289A40_gActor *) gActor)->m44) & 0xF7FFFFFF);
                break;
            default:
                break;
            }
            goto block_123;
        }
block_123:
        accumulate_actor_velocity_and_move();
    }
}
