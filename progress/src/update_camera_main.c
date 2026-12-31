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

s32 play_sound(s16, s32, s32);    /* extern */
void draw_loaded_object_quad(f32, f32, f32, f32, u8, s32, void *); /* extern */
M2C_UNK sweep_with_collision_response(M2C_UNK *, f32);          /* extern */
M2C_UNK push_view_matrix(f32 *);                       /* extern */
M2C_UNK pop_view_matrix(void *);                      /* extern */
M2C_UNK multiply_3x4_matrices(void *, M2C_UNK *, void *);   /* extern */
M2C_UNK build_yaw_matrix(f32);                         /* extern */
M2C_UNK advance_object_animation(M2C_UNK *);                   /* extern */
M2C_UNK update_object_rotation_matrix(M2C_UNK *);                   /* extern */
M2C_UNK evaluate_animation_set(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK update_node_motions(M2C_UNK *, s32);              /* extern */
M2C_UNK start_motion(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK build_transition_lists_for_instance(f32 *, M2C_UNK *);            /* extern */
M2C_UNK compute_model_bounding_center(M2C_UNK *, f32 *);            /* extern */
M2C_UNK tick_motion_events(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK update_camera_motion_impulse();                   /* extern */
s32 is_camera_underwater();                                /* extern */
M2C_UNK dispatch_flagged_callbacks(M2C_UNK, M2C_UNK *);          /* extern */
M2C_UNK update_camera_motion(M2C_UNK *);                   /* extern */
M2C_UNK update_camera_motion_rotated(M2C_UNK *);                   /* extern */
M2C_UNK update_water_effects();                            /* extern */
M2C_UNK update_camera_motion_slots();                            /* extern */
s32 acquire_object(M2C_UNK);                         /* extern */
void queue_surface_decal(void *, f32, f32, f32, s32); /* extern */
M2C_UNK update_aim_sweep_and_marker();                            /* extern */
M2C_UNK apply_camera_sweep_transform();                            /* extern */
M2C_UNK update_camera_follow();                            /* extern */
M2C_UNK prepare_camera_contact_query();                            /* extern */
M2C_UNK noop_after_camera_motion_flags_hook();                            /* extern */
M2C_UNK update_camera_contact_yaw();                            /* extern */
M2C_UNK try_player_approach();                            /* extern */
M2C_UNK update_camera_motion_entry3();                            /* extern */
M2C_UNK update_aim_for_camera_motion_slot(M2C_UNK);                     /* extern */
M2C_UNK update_camera_motion_entry4();                            /* extern */
M2C_UNK update_camera_motion_aim_angles();                            /* extern */
M2C_UNK draw_camera_contact_slot_items();                            /* extern */
M2C_UNK update_directional_light_shadow_fade();                            /* extern */
M2C_UNK resolve_camera_contacts();                            /* extern */
M2C_UNK check_camera_transition_entries();                   /* extern */
M2C_UNK update_camera_room_at_position(f32, f32, f32);               /* extern */
M2C_UNK update_camera_underwater_state(f32, f32, f32);               /* extern */
M2C_UNK react_to_contact_category();                            /* extern */
M2C_UNK update_camera_motion_slot_flags();                            /* extern */
M2C_UNK update_aim_targets();                            /* extern */
M2C_UNK update_aim_target_fallback();                            /* extern */
M2C_UNK place_player_at_actor();                            /* extern */
M2C_UNK update_underwater_effect_channel();                            /* extern */
M2C_UNK set_active_model(s32, s8, M2C_UNK);            /* extern */
M2C_UNK refresh_body_variant(M2C_UNK *);                   /* extern */
extern M2C_UNK D_2BAB1C;
extern s32 gLoadedObject;
extern M2C_UNK gYawMatrix;
extern s32 gInputHeld;
extern u16 D_8002D422;
extern s32 gInputPressed;
extern u16 D_8002D426;
extern M2C_UNK gActorSlots;
extern s32 gCameraSlotCounter;
extern M2C_UNK gMotionAccum;
extern M2C_UNK gCameraMotionTable;
extern s32 D_80044E8C;
extern f32 gUnderwaterYawAngle;
extern u16 gPrevInputHeld;
extern u16 gQueuedInput;
extern M2C_UNK gContacts;
extern M2C_UNK gCameraSweep;
extern M2C_UNK D_80045438;
extern f32 gTransitionRadiusSq;
extern s32 gCameraButton80Latch;
extern M2C_UNK gFrameCounters;
extern M2C_UNK gDirectionalLightColor;
extern s32 gObjectList;
extern void *gView;
extern M2C_UNK D_8006A4F0;
extern s32 D_8006A504;
extern M2C_UNK gSweepState;
extern s32 D_8006A5B8;
extern s32 gCameraMotionJointIndex;
extern s32 gUpdateFlags;
extern M2C_UNK gMode5Camera;
extern s32 gAltViewActive;
extern s32 gCameraModeIndex;
typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
    u8 pad20[0x28];
    f32 f48;
    u8 pad4C[0x2C];
    f32 f78;
    u8 pad7C[0x2C];
    f32 fA8;
    u8 padAC[0x5C];
    f32 f108;
} FrameDamping;
typedef struct {
    u8 pad0[4];
    s16 type;
    u8 pad6[0x28];
    s16 active;
    u8 pad30[0x14];
    FrameDamping *damping;
} FrameObject;
extern FrameObject gCameraMotion;
extern f32 fabsf(f32);
extern u16 gCameraMotionMode;
extern s32 gCameraTargets;
typedef struct { f32 x, y, z; } FrameVec;
typedef struct {
    u8 pad0[0xC];
    FrameVec previous;
    FrameVec rotation;
    FrameVec position;
    u8 pad30[0x3C];
    s32 state;
    u8 pad70;
    s8 slot;
} FrameActor;
extern FrameActor gCamera;
extern M2C_UNK gCameraTransform;
extern s32 gUnderwater;
extern s32 D_80075F50;
extern FrameVec D_8007BDA8;
extern FrameVec gPrevCameraPos;
extern FrameVec D_8007BDC8;
extern s32 gActiveRisingPlatform;
extern void *gAimTargets;
extern void *D_8007BDEC;
extern s32 gPendingCameraShotEntry;
extern s32 gAimCandidateCount;
extern M2C_UNK gCameraOffset;
extern s32 gAimFallbackPlayerCount;
extern s32 D_8007BE44;
extern M2C_UNK D_8007BE50;
extern s32 D_8007BE5C;
extern M2C_UNK gBaseDirectionalLightColor;
extern void *gApproachActor;
extern s32 D_8007BE80;
extern M2C_UNK gTransitionCenter;
extern u8 gFreezeUpdates;
extern u8 D_8007DB9B;

typedef struct {
    char pad0[0x88];
    void *m88;
} Rec_func_802BE3D8_D_8007BE7C;
typedef struct {
    char pad0[0xC];
    void *mC;
} Rec_func_802BE3D8_temp_v0_2;
typedef struct {
    s32 m0;
    char pad4[0x12];
    s16 m16;
    char pad18[0x40];
} Rec_func_802BE3D8_var_s0_2;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
    char padC[0x7C];
    void *m88;
} Rec_func_802BE3D8_D_8007BDE8;
typedef struct {
    u8 m0;
    u8 m1;
    u8 m2;
    u8 m3;
} Rec_func_802BE3D8_var_v1_2;
typedef struct {
    char pad0[0x4];
    f32 m4;
    f32 m8;
    f32 mC;
    f32 m10;
    f32 m14;
    f32 m18;
    f32 m1C;
    f32 m20;
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_802BE3D8_temp_v0_3;
typedef struct {
    char pad0[0x3C];
    f32 m3C;
    char pad40[0x8C];
    f32 mCC;
    char padD0[0x4];
    f32 mD4;
    char padD8[0x8];
    f32 mE0;
    f32 mE4;
} Rec_func_802BE3D8_D_8005EA2C;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
    char padC[0x7C];
    void *m88;
} Rec_func_802BE3D8_D_8007BDEC;
typedef struct {
    u8 m0;
    u8 m1;
    u8 m2;
    u8 m3;
} Rec_func_802BE3D8_var_v1_3;
typedef struct {
    char pad0[0x4];
    f32 m4;
    f32 m8;
    f32 mC;
    f32 m10;
    f32 m14;
    f32 m18;
    f32 m1C;
    f32 m20;
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_802BE3D8_temp_v0_4;
typedef struct {
    char pad0[0x4];
    f32 m4;
    f32 m8;
    char padC[0x58];
    void *m64;
} Rec_func_802BE3D8_temp_s2;
typedef struct {
    char pad0[0xC];
    s16 mC;
} Rec_func_802BE3D8_temp_v0_5;
typedef struct {
    char pad0[0x2];
    s16 m2;
    s16 m4;
} Rec_func_802BE3D8_temp_v0_6;
typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_802BE3D8_temp_v0_7;
typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_802BE3D8_temp_s0;

/** * Main per-frame camera update, called from step_camera_state. * Advances node motions and the camera motion (interpolating the camera * position between frames for room/collision queries), sweeps the camera * with collision response, decays damping values and the camera offset, * and updates aim targets. In the render phase (update flag 2) it draws * aim markers, builds the view matrix and queues surface decals. */ void update_camera_main(void) {
    FrameVec previousCameraPos;
    union {
        FrameVec step;
        u8 colors[16];
        Rec_func_802BE3D8_var_v1_2 rgba[4];
    } stepAndColors;
    FrameVec interpolatedPos;
    f32 projectedPos[3];
    M2C_UNK (*approachCallback)(void *, M2C_UNK);
    M2C_UNK *var_s0_2;
    s32 *temp_a1_p;
    s32 *temp_a1_q;
    f32 *temp_s2;
    f32 *motionAccumPtr;
    f32 *mtx1;
    f32 *mtx2;
    u8 *var_s0_3;
    u8 *var_s1_2;
    u8 *var_v1_2;
    u8 *var_v1_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f17;
    f32 temp_f17_10;
    f32 temp_f17_2;
    f32 temp_f17_3;
    f32 temp_f17_4;
    f32 temp_f17_5;
    f32 temp_f17_6;
    f32 temp_f17_7;
    f32 temp_f17_8;
    f32 temp_f17_9;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f8_2;
    s32 savedHeldInput;
    s32 savedPressedInput;
    s32 temp_v0;
    s32 temp_v1;
    s32 interpStep;
    s32 var_s1;
    s32 dampingIter;
    s32 dampingCount;
    s32 ix;
    s32 iy;
    u16 *var_v0;
    u32 var_a0;
    u32 var_a0_2;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_s0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *var_s0_4;

    if (gCamera.slot != -1) {
        if (gUpdateFlags & 1) {
            {
                s32 *p = (s32 *)&gCameraMotionTable;
                p[0x2C1] = 0;
                p[0x2CF] = 0;
            }
            if (D_80044E8C != 0) {
                dispatch_flagged_callbacks(2, &D_2BAB1C);
                temp_f0_6 = M2C_FIELD(&D_80045438, f32 *, 4);
                temp_f20 = *(f32 *)0x218178;
                if (temp_f0_6 == temp_f20) {
                    temp_f17 = M2C_FIELD(&gTransitionCenter, f32 *, 0) - gCamera.position.x;
                    temp_f0 = M2C_FIELD(&gTransitionCenter, f32 *, 8) - gCamera.position.z;
                    gTransitionRadiusSq = (temp_f17 * temp_f17) + (temp_f0 * temp_f0) + *(f32 *)0x21817C;
                    play_sound(-1, (s32)((u8 *)&gCamera + 0x24), 0);
                }
                M2C_FIELD(&D_80045438, f32 *, 4) = temp_f20;
                D_80044E8C = 0;
            }
            refresh_body_variant((M2C_UNK *)&gCamera);
            set_active_model(gObjectList, gCamera.slot, 0);
            D_8006A5B8 = 0;
            {
                s32 *p = (s32 *)&gActorSlots;
                p[3] = 0;
                p[7] = 0;
            }
            temp_a1_q = (s32 *)&D_8006A4F0;
            temp_a1_q[0] = temp_a1_q[1] = temp_a1_q[2] = D_8006A504 + 5;
            savedHeldInput = ((struct { s32 a; } *)&gInputHeld)->a;
            savedPressedInput = ((struct { s32 a; } *)&gInputPressed)->a;
            check_camera_transition_entries();
            if (gTransitionRadiusSq != *(f32 *)0x218180) {
                gPrevInputHeld = 0;
                gQueuedInput = 0;
                gInputHeld = 0;
                gInputPressed = 0;
            }
            if (gAltViewActive != 0) {
                gInputHeld &= 0xFE7FFF50;
                gInputPressed &= 0xFE7FFF50;
            }
            if ((gInputHeld & 0x1000) && (gAltViewActive == 0)) {
                gInputHeld &= 0xFE7FFFF0;
                gInputPressed &= 0xFE7FFFF0;
            }
            if (((gCameraModeIndex == 0) || (gCameraModeIndex == 6) || (gCameraModeIndex == 2)) && (D_8007DB9B == 0)) {
                if (gCameraSlotCounter >= 3) {
                    goto block_19;
                }
            } else {
block_19:
                gInputHeld &= ~0x300;
                gInputPressed &= ~0x300;
            }
            update_node_motions((M2C_UNK *)&gCamera, gCamera.state);
            D_8007BDA8 = gCamera.previous;
            previousCameraPos = gPrevCameraPos;
            gPrevCameraPos = gCamera.position;
            D_8007BDC8 = gCamera.rotation;
            if (M2C_FIELD(&gFrameCounters, s32 *, 4) != 0) {
                temp_v1 = gPendingCameraShotEntry;
                gPendingCameraShotEntry = 0;
                D_8007BE44 = 0;
                D_8007BE80 = temp_v1;
            }
            update_object_rotation_matrix((M2C_UNK *)&gCamera);
            if ((gUnderwater != 0) && (gUnderwaterYawAngle != 0.0f)) {
                build_yaw_matrix(gUnderwaterYawAngle);
                temp_a0 = (u8 *)&gCamera + 0x34;
                multiply_3x4_matrices(temp_a0, &gYawMatrix, temp_a0);

            } else {
                gUnderwaterYawAngle = 0.0f;

            }
            if (!(gCameraMotionMode & 0x100)) {
                update_camera_motion((M2C_UNK *)&gCamera);

            } else {
                update_camera_motion_rotated((M2C_UNK *)&gCamera);

            }
            set_active_model(gObjectList, gCamera.slot, 0);
            if (M2C_FIELD(&gFrameCounters, s32 *, 4) > 0) {
                temp_f3 = (f32) M2C_FIELD(&gFrameCounters, s32 *, 4);
                stepAndColors.step.x = (gCamera.position.x - previousCameraPos.x) / temp_f3;
                stepAndColors.step.y = (gCamera.position.y - previousCameraPos.y) / temp_f3;
                stepAndColors.step.z = (gCamera.position.z - previousCameraPos.z) / temp_f3;
                interpolatedPos = previousCameraPos;
                for (interpStep = 0; interpStep < M2C_FIELD(&gFrameCounters, s32 *, 4); interpStep++) {
                    interpolatedPos.x += stepAndColors.step.x;
                    interpolatedPos.y += stepAndColors.step.y;
                    interpolatedPos.z += stepAndColors.step.z;
                    update_camera_room_at_position(interpolatedPos.x, interpolatedPos.y, interpolatedPos.z);
                }
            } else {
                update_camera_room_at_position(gCamera.position.x, gCamera.position.y, gCamera.position.z);
            }
            prepare_camera_contact_query();
            temp_f20 = 0.0f;
            sweep_with_collision_response(&gCameraSweep, temp_f20);
            apply_camera_sweep_transform();
            update_camera_underwater_state(gCamera.position.x, gCamera.position.y, gCamera.position.z);
            if (D_8007DB9B == 0) {
                update_water_effects();
                update_underwater_effect_channel();
            }
            draw_camera_contact_slot_items();
            update_camera_contact_yaw();
            try_player_approach();
            react_to_contact_category();
            motionAccumPtr = (f32 *)&gMotionAccum;
            motionAccumPtr[1] = temp_f20;
            motionAccumPtr[2] = temp_f20;
            motionAccumPtr[3] = temp_f20;
            M2C_FIELD(&gCameraOffset, f32 *, 0) = (f32) (M2C_FIELD(&gCameraOffset, f32 *, 0) - (M2C_FIELD(&gCameraOffset, f32 *, 0) * *(f32 *)0x218184));
            M2C_FIELD(&gCameraOffset, f32 *, 4) = (f32) (M2C_FIELD(&gCameraOffset, f32 *, 4) - (M2C_FIELD(&gCameraOffset, f32 *, 4) * *(f32 *)0x218184));
            M2C_FIELD(&gCameraOffset, f32 *, 8) = (f32) (M2C_FIELD(&gCameraOffset, f32 *, 8) - (M2C_FIELD(&gCameraOffset, f32 *, 8) * *(f32 *)0x218184));
            update_camera_motion_impulse();
            update_camera_follow();
            resolve_camera_contacts();
            if (gCameraMotionMode & 0x400) {
                if (gApproachActor != NULL) {
                    temp_v0_2 = (((Rec_func_802BE3D8_D_8007BE7C *) gApproachActor)->m88);
                    if (temp_v0_2 != NULL) {
                        approachCallback = M2C_FIELD((((Rec_func_802BE3D8_temp_v0_2 *) temp_v0_2)->mC), M2C_UNK (**)(void *, M2C_UNK), 0x24);
                        D_8007BE5C = 3;
                        if (approachCallback != NULL) {
                            ((void (*)(void *))approachCallback)((((Rec_func_802BE3D8_D_8007BE7C *) gApproachActor)->m88));
                        }
                    }
                }
                place_player_at_actor();
                if (gCameraMotion.active != 0) {
                    for (var_s1 = 0; var_s1 < 0xF; var_s1++) {
                        if ((((Rec_func_802BE3D8_var_s0_2 *)&gContacts)[var_s1].m0 != 0) && (((Rec_func_802BE3D8_var_s0_2 *)&gContacts)[var_s1].m16 != 0)) {
                            start_motion((M2C_UNK *)&gCamera, (M2C_UNK *)&gCameraMotion, 0x58, 0xA, 0x28, 2);
                        }
                    }
                }
            }
            update_camera_motion_slot_flags();
            noop_after_camera_motion_flags_hook();
            gAimFallbackPlayerCount = 0;
            gAimCandidateCount = 0;
            update_aim_targets();
            update_aim_target_fallback();
            update_camera_motion_aim_angles();
            update_camera_motion_entry4();
            update_camera_motion_entry3();
            update_aim_for_camera_motion_slot(0);
            update_aim_for_camera_motion_slot(1);
            if (gInputHeld & 0x80) {
                M2C_FIELD(&gCameraOffset, f32 *, 0) = 0.0f;
                M2C_FIELD(&gCameraOffset, f32 *, 4) = 0.0f;
                M2C_FIELD(&gCameraOffset, f32 *, 8) = 0.0f;
            } else {
                gCameraButton80Latch = 0;
            }
            while (gCamera.rotation.y > *(f32 *)0x218188) {
                gCamera.rotation.y -= *(f32 *)0x21818C;
            }
            while (gCamera.rotation.y < *(f32 *)0x218190) {
                gCamera.rotation.y += *(f32 *)0x218194;
            }
            gInputHeld = savedHeldInput;
            gInputPressed = savedPressedInput;
            tick_motion_events((M2C_UNK *)&gCameraMotion, (M2C_UNK *)&gCamera);
            dampingIter = 0;
            if (M2C_FIELD(&gFrameCounters, s32 *, 4) > 0) {
                temp_f3_2 = *(f32 *)0x218198;
                temp_f2 = *(f32 *)0x21819C;
                do {
                    if (gCameraMotion.type != 4) {
                        temp_f17_5 = gCameraMotion.damping->f108;
                        gCameraMotion.damping->f108 = (f32) (temp_f17_5 + (-temp_f17_5 * temp_f3_2));
                        if (fabsf(gCameraMotion.damping->f108) < temp_f2) {
                            gCameraMotion.damping->f108 = 0.0f;
                        }
                        temp_f17_6 = gCameraMotion.damping->f1C;
                        gCameraMotion.damping->f1C = (f32) (temp_f17_6 + (-temp_f17_6 * temp_f3_2));
                        if (fabsf(gCameraMotion.damping->f1C) < temp_f2) {
                            gCameraMotion.damping->f1C = 0.0f;
                        }
                        temp_f17_7 = gCameraMotion.damping->fA8;
                        gCameraMotion.damping->fA8 = (f32) (temp_f17_7 + (-temp_f17_7 * temp_f3_2));
                        if (fabsf(gCameraMotion.damping->fA8) < temp_f2) {
                            gCameraMotion.damping->fA8 = 0.0f;
                        }
                        temp_f17_8 = gCameraMotion.damping->f78;
                        gCameraMotion.damping->f78 = (f32) (temp_f17_8 + (-temp_f17_8 * temp_f3_2));
                        if (fabsf(gCameraMotion.damping->f78) < temp_f2) {
                            gCameraMotion.damping->f78 = 0.0f;
                        }
                        temp_f17_9 = gCameraMotion.damping->f48;
                        gCameraMotion.damping->f48 = (f32) (temp_f17_9 + (-temp_f17_9 * temp_f3_2));
                        if (fabsf(gCameraMotion.damping->f48) < temp_f2) {
                            gCameraMotion.damping->f48 = 0.0f;
                        }
                    }
                    dampingIter += 1;
                } while (dampingIter < M2C_FIELD(&gFrameCounters, s32 *, 4));
            }
            update_camera_motion_slots();
            gActiveRisingPlatform = 0;
            gPrevInputHeld = D_8002D422;
            gQueuedInput = D_8002D426;
        }
        if (gUpdateFlags & 2) {
            set_active_model(gObjectList, gCamera.slot, 0);
            gCamera.position.x = (f32) (gCamera.position.x - M2C_FIELD(&gCameraOffset, f32 *, 0));
            gCamera.position.y = (f32) (gCamera.position.y - M2C_FIELD(&gCameraOffset, f32 *, 4));
            gCamera.position.z = (f32) (gCamera.position.z - M2C_FIELD(&gCameraOffset, f32 *, 8));
            advance_object_animation((M2C_UNK *)&gCamera);
            update_object_rotation_matrix((M2C_UNK *)&gCamera);
            if ((gUnderwater != 0) && (gUnderwaterYawAngle != 0.0f)) {
                build_yaw_matrix(gUnderwaterYawAngle);
                temp_a0_2 = (u8 *)&gCamera + 0x34;
                multiply_3x4_matrices(temp_a0_2, &gYawMatrix, temp_a0_2);
            } else {
                gUnderwaterYawAngle = 0.0f;
            }
            if (gInputHeld & 0x01800020) {
                if (!(gInputHeld & 0x8000)) {
                    gLoadedObject = acquire_object(0x35);
                    if (gAimTargets != NULL) {
                        if (M2C_FIELD((((Rec_func_802BE3D8_D_8007BDE8 *) gAimTargets)->m88), s32 *, 0x18) == 1) {
                            for (var_a0 = 0; var_a0 < 4; var_a0++) {
                                stepAndColors.rgba[var_a0].m0 = 0xFF;
                                stepAndColors.rgba[var_a0].m1 = 0x32;
                                stepAndColors.rgba[var_a0].m2 = 0x37;
                                stepAndColors.rgba[var_a0].m3 = 0x80;
                            }
                            temp_f3_3 = ((Rec_func_802BE3D8_D_8007BDE8 *) gAimTargets)->m0;
                            mtx1 = (f32 *)((u8 *)gView + 0x3C);
                            temp_f6 = ((Rec_func_802BE3D8_D_8007BDE8 *) gAimTargets)->m4;
                            temp_f5 = ((Rec_func_802BE3D8_D_8007BDE8 *) gAimTargets)->m8;
                            temp_f4 = temp_f3_3 * ((Rec_func_802BE3D8_D_8005EA2C *) gView)->m3C + temp_f6 * mtx1[1] + temp_f5 * mtx1[2] + mtx1[9];
                            temp_f8 = temp_f3_3 * mtx1[3] + temp_f6 * mtx1[4] + temp_f5 * mtx1[5] + mtx1[10];
                            projectedPos[1] = temp_f8;
                            temp_f3_4 = temp_f3_3 * mtx1[6] + temp_f6 * mtx1[7] + temp_f5 * mtx1[8] + mtx1[11];
                            projectedPos[0] = temp_f4;
                            projectedPos[2] = temp_f3_4;
                            if (temp_f3_4 > 0.0f) {
                                temp_f2_2 = *(f32 *)0x2181A0 / temp_f3_4;
                                temp_f2_3 = *(f32 *)0x2181A4;
                                ix = (s32) (temp_f4 * ((Rec_func_802BE3D8_D_8005EA2C *) gView)->mCC * temp_f2_2 + ((Rec_func_802BE3D8_D_8005EA2C *) gView)->mE0); iy = (s32) (temp_f8 * ((Rec_func_802BE3D8_D_8005EA2C *) gView)->mD4 * temp_f2_2 + ((Rec_func_802BE3D8_D_8005EA2C *) gView)->mE4); draw_loaded_object_quad((f32) ix, (f32) iy, temp_f2_3, temp_f2_3, 2, 0x46, stepAndColors.colors);
                            }
                        }
                    }
                    if (D_8007BDEC != NULL) {
                        if (M2C_FIELD((((Rec_func_802BE3D8_D_8007BDEC *) D_8007BDEC)->m88), s32 *, 0x18) == 1) {
                            for (var_a0_2 = 0; var_a0_2 < 4; var_a0_2++) {
                                stepAndColors.rgba[var_a0_2].m0 = 0x37;
                                stepAndColors.rgba[var_a0_2].m1 = 0x32;
                                stepAndColors.rgba[var_a0_2].m2 = 0xFF;
                                stepAndColors.rgba[var_a0_2].m3 = 0x80;
                            }
                            temp_f3_5 = ((Rec_func_802BE3D8_D_8007BDEC *) D_8007BDEC)->m0;
                            mtx2 = (f32 *)((u8 *)gView + 0x3C);
                            temp_f6_2 = ((Rec_func_802BE3D8_D_8007BDEC *) D_8007BDEC)->m4;
                            temp_f5_2 = ((Rec_func_802BE3D8_D_8007BDEC *) D_8007BDEC)->m8;
                            temp_f4_2 = temp_f3_5 * ((Rec_func_802BE3D8_D_8005EA2C *) gView)->m3C + temp_f6_2 * mtx2[1] + temp_f5_2 * mtx2[2] + mtx2[9];
                            temp_f8_2 = temp_f3_5 * mtx2[3] + temp_f6_2 * mtx2[4] + temp_f5_2 * mtx2[5] + mtx2[10];
                            projectedPos[1] = temp_f8_2;
                            temp_f3_6 = temp_f3_5 * mtx2[6] + temp_f6_2 * mtx2[7] + temp_f5_2 * mtx2[8] + mtx2[11];
                            projectedPos[0] = temp_f4_2;
                            projectedPos[2] = temp_f3_6;
                            if (temp_f3_6 > 0.0f) {
                                temp_f2_2 = *(f32 *)0x2181A8 / temp_f3_6;
                                temp_f2_5 = *(f32 *)0x2181AC;
                                ix = (s32) (temp_f4_2 * ((Rec_func_802BE3D8_D_8005EA2C *) gView)->mCC * temp_f2_2 + ((Rec_func_802BE3D8_D_8005EA2C *) gView)->mE0); iy = (s32) (temp_f8_2 * ((Rec_func_802BE3D8_D_8005EA2C *) gView)->mD4 * temp_f2_2 + ((Rec_func_802BE3D8_D_8005EA2C *) gView)->mE4); draw_loaded_object_quad((f32) ix, (f32) iy, temp_f2_5, temp_f2_5, 2, 0x46, stepAndColors.colors);
                            }
                        }
                    }
                }
            }
            evaluate_animation_set((M2C_UNK *)&gCamera, (M2C_UNK *)&gCameraMotion);
            if (gAltViewActive != 0) {
                update_aim_sweep_and_marker();
            }
            update_object_rotation_matrix((M2C_UNK *)&gCamera);
            if ((gUnderwater != 0) && (gUnderwaterYawAngle != 0.0f)) {
                build_yaw_matrix(gUnderwaterYawAngle);
                temp_a0_3 = (u8 *)&gCamera + 0x34;
                multiply_3x4_matrices(temp_a0_3, &gYawMatrix, temp_a0_3);
            } else {
                gUnderwaterYawAngle = 0.0f;
            }
            var_s1_2 = (u8 *)&gCameraTransform + 4;
            var_s0_3 = var_s1_2;
            push_view_matrix((f32 *)var_s0_3);
            temp_s2 = (f32 *)(var_s0_3 - 0x34);
            compute_model_bounding_center((M2C_UNK *)&gCameraMotion, temp_s2);
            temp_v0_5 = (((Rec_func_802BE3D8_temp_s2 *) temp_s2)->m64);
            temp_f2_6 = (f32) (((Rec_func_802BE3D8_temp_v0_5 *) temp_v0_5)->mC);
            temp_v0_6 = temp_v0_5 + 0xC;
            temp_f7 = (f32) (((Rec_func_802BE3D8_temp_v0_6 *) temp_v0_6)->m2);
            temp_f6_3 = (f32) (((Rec_func_802BE3D8_temp_v0_6 *) temp_v0_6)->m4);
            M2C_FIELD(var_s0_3, f32 *, -0x34) = (f32) ((temp_f2_6 * *(f32 *)var_s1_2) + (temp_f7 * M2C_FIELD(var_s0_3, f32 *, 4)) + (temp_f6_3 * M2C_FIELD(var_s0_3, f32 *, 8)) + M2C_FIELD(var_s0_3, f32 *, 0x24));
            (((Rec_func_802BE3D8_temp_s2 *) temp_s2)->m4) = (f32) ((temp_f2_6 * M2C_FIELD(var_s0_3, f32 *, 0xC)) + (temp_f7 * M2C_FIELD(var_s0_3, f32 *, 0x10)) + (temp_f6_3 * M2C_FIELD(var_s0_3, f32 *, 0x14)) + M2C_FIELD(var_s0_3, f32 *, 0x28));
            (((Rec_func_802BE3D8_temp_s2 *) temp_s2)->m8) = (f32) ((temp_f2_6 * M2C_FIELD(var_s0_3, f32 *, 0x18)) + (temp_f7 * M2C_FIELD(var_s0_3, f32 *, 0x1C)) + (temp_f6_3 * M2C_FIELD(var_s0_3, f32 *, 0x20)) + M2C_FIELD(var_s0_3, f32 *, 0x2C));
            update_directional_light_shadow_fade();
            if ((gAltViewActive == 0) && (gView != &gMode5Camera)) {
                if (gCameraMotion.type != 0xB0) {
                    if (!(D_80075F50 & 8)) {
                        build_transition_lists_for_instance(temp_s2, (M2C_UNK *)&gCameraMotion);
                    }
                }
                if (gTransitionRadiusSq > 0.0f) {
                    { s32 b = gCameraTargets; temp_v0_7 = (gCameraMotionJointIndex << 6) + b; }
                    temp_f17_10 = (((Rec_func_802BE3D8_temp_v0_7 *) temp_v0_7)->m24) - M2C_FIELD(&gTransitionCenter, f32 *, 0);
                    temp_f3_7 = (((Rec_func_802BE3D8_temp_v0_7 *) temp_v0_7)->m28) - M2C_FIELD(&gTransitionCenter, f32 *, 4);
                    temp_f0_5 = (((Rec_func_802BE3D8_temp_v0_7 *) temp_v0_7)->m2C) - M2C_FIELD(&gTransitionCenter, f32 *, 8);
                    if (gTransitionRadiusSq < ((temp_f17_10 * temp_f17_10) + (temp_f3_7 * temp_f3_7) + (temp_f0_5 * temp_f0_5))) {
                        if (gFreezeUpdates == 0) {
                            temp_f0_6 = *(f32 *)0x2181B0;
                            queue_surface_decal((M2C_UNK *)&gCamera, 400.0f, temp_f0_6, temp_f0_6, 3);
                        }
                    }
                } else if (is_camera_underwater() == 0) {
                    if (gFreezeUpdates == 0) {
                        temp_f0_7 = *(f32 *)0x2181B4;
                        queue_surface_decal((M2C_UNK *)&gCamera, 400.0f, temp_f0_7, temp_f0_7, 3);
                    }
                    {
                        u8 *q = (u8 *)&gSweepState;
                        if (M2C_FIELD(q, s32 *, 0x78) != 0) {
                            M2C_FIELD(&D_8007BE50, f32 *, 0) = M2C_FIELD(q, f32 *, 0x80);
                            M2C_FIELD(&D_8007BE50, f32 *, 4) = M2C_FIELD(q, f32 *, 0x84);
                            M2C_FIELD(&D_8007BE50, f32 *, 8) = M2C_FIELD(q, f32 *, 0x88);
                        }
                    }
                }
            }
            var_s0_4 = (u8 *)&gCameraTransform + 4;
            pop_view_matrix(var_s0_4);
            ((struct { u8 r; u8 g; u8 b; } *)&gDirectionalLightColor)->r = ((struct { u8 r; u8 g; u8 b; } *)&gBaseDirectionalLightColor)->r;
            ((struct { u8 r; u8 g; u8 b; } *)&gDirectionalLightColor)->g = ((struct { u8 r; u8 g; u8 b; } *)&gBaseDirectionalLightColor)->g;
            ((struct { u8 r; u8 g; u8 b; } *)&gDirectionalLightColor)->b = ((struct { u8 r; u8 g; u8 b; } *)&gBaseDirectionalLightColor)->b;
            temp_s0 = var_s0_4 - 0x34;
            (((Rec_func_802BE3D8_temp_s0 *) temp_s0)->m24) = (f32) ((((Rec_func_802BE3D8_temp_s0 *) temp_s0)->m24) + M2C_FIELD(&gCameraOffset, f32 *, 0));
            (((Rec_func_802BE3D8_temp_s0 *) temp_s0)->m28) = (f32) ((((Rec_func_802BE3D8_temp_s0 *) temp_s0)->m28) + M2C_FIELD(&gCameraOffset, f32 *, 4));
            (((Rec_func_802BE3D8_temp_s0 *) temp_s0)->m2C) = (f32) ((((Rec_func_802BE3D8_temp_s0 *) temp_s0)->m2C) + M2C_FIELD(&gCameraOffset, f32 *, 8));
        }
    }
}
