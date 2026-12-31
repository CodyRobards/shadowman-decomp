extern char gFrameTicks[];
/* Reconstructed from the retail disassembly. */
typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0x3B];
    u8 mode;
    u8 pad3C[0x08];
    s32 flags;
    u8 pad48[0x12];
    s16 field5A;
    u8 pad5C[0x24];
    f32 field80;
    u8 pad84[0x0E];
    u16 field92;
    u16 field94;
    u8 pad96[0x0A];
    u16 fieldA0;
    u8 padA2[0x62];
    void *field104;
    u8 pad108[4];
    void *field10C;
} Actor;

typedef struct {
    u8 pad00[1];
    u8 field01;
    u8 pad02[0x26];
    s16 field28;
    u8 pad2A[2];
    s16 field2C;
    u8 pad2E[0x12];
    u16 field40;
    u8 pad42[6];
    u16 field48;
    u8 pad4A[4];
    u16 field4E;
    u8 pad50[2];
    u16 field52;
    u16 field54;
    u8 pad56[6];
    u8 field5C;
    u8 field5D;
    u8 pad5E[7];
    u8 field65;
    u8 pad66[2];
    void *field68;
    u8 pad6C[0x94];
    u8 field100;
    u8 pad101[3];
    void *field104;
    u8 pad108[0x20];
    u8 field128;
    u8 pad129[3];
    u32 field12C;
    u8 pad130[8];
    u8 field138;
    u8 pad139[5];
    u16 field13E;
    u8 field140;
} ActorObj;

typedef struct {
    u8 pad00[8];
    s16 field8;
    u8 pad0A[0x2A];
} Row209890;

void set_mem();
void trace_and_record_floor_height();
void refresh_body_variant();
s32 flag_is_set();
void apply_actor_damage(void);
void update_object_rotation_matrix();
s32 make_pointer_from_halves(s32, s32);
void prepend_record_to_owner_list();
void set_actor_state();
s32 find_nearest_visible_node(void *, f32);
void update_actor_ground_contact(void);
void get_actor_yaw_difference();
void compute_actor_object_body_axes();
void update_script_actor_line_of_sight_yaw();
void update_weapon_model_sequence();
s32 find_entry_at_body_by_kind();
void dereference_pointer_field_104();
void append_candidate_entry();
void *pick_random_candidate_entry();
s32 refresh_actor_line_of_sight_if_due();
void play_actor_state_animation();
void transform_motion_point();
void spawn_object();
s32 set_state_if_anim_done();
s32 random_next();
void queue_sound();
void play_actor_anim();
void set_state_if_anim_done_with_weapon_init();
void run_actor_script_commands();
void play_random_actor_anim_until_done();
void play_script_actor_animation();
s32 steer_actor_toward_goal();
void turn_actor_body_yaw_clamped();
void advance_actor_body_along_vector();

extern s32 D_800458F0;
extern void *gCurrentLevel;
extern void *gBody;
extern u16 gType4FirstTableCount;
extern u16 gType4SecondTableCount;
extern u8 gAreaEntrySlotClaimedFlags[];
extern s16 D_8004EC28;
extern void *D_8004EC88[];
extern u8 D_80031460[];
extern Actor *gActor;
extern ActorObj *gActorObject4;
extern Row209890 gLevels[];
extern s32 gLevelId;
extern u8 gFrameCounters[];
extern u16 D_80052776;
extern Vec3 D_80031730;
extern u8 D_80031544[];
extern u8 D_80031594[];
extern u8 D_800315E4[];
extern u8 D_800317B8[];
extern u8 D_8003188C[];
extern u8 D_800313F0[];
extern u8 D_203D80[];
extern void *jtbl_214318[];

/**
 * Runs the type-4 actor object's AI tick: refreshes ground contact, line of sight and the weapon
 * model, acquires a hunt target and swaps its animation candidate on a timer, then dispatches on actor
 * mode 0-6 (spawn effect, timed anims, scripted steer-to-goal moves) before turning and advancing the
 * body and clearing the visible-node slots.
 */
void update_type4_actor_object(void)
{
    f32 transformed[3];
    f32 origin[3];
    void *candidateList[20];
    u16 candidateCount;
    Actor *actor_1;
    Actor *actor_2;
    void *actorObjectPtr;
    void *temp_v0_3;
    void *temp_a1_2;
    void *var_a1;
    s32 temp_v0_2;
    u16 temp_v1_3;
    u32 temp_a0;
    u8 modeValue;
    u8 temp_v1;
    static void *const keep[] = { &&case0_lbl, &&case1_lbl, &&case2_lbl, &&case3_lbl, &&case4_lbl, &&case5_lbl, &&case6_lbl, &&default_lbl };

    set_mem(origin, 0, 0xC);
    candidateCount = 0;
    if (D_800458F0 == 1) {
        actor_1 = gActor;
        actor_1->flags &= ~0x10;
        trace_and_record_floor_height();
        refresh_body_variant(gBody);
        return;
    }
    if (*(u8 *)(*(u8 **)((u8 *)gCurrentLevel + 0x14) + 0x3E) == 2) {
        if (flag_is_set(0x6F) != 0) {
            apply_actor_damage();
        }
        *(s16 *)(*(u8 **)((u8 *)gBody + 0x64) + 0x0C) = 0;
        *(s16 *)(*(u8 **)((u8 *)gBody + 0x64) + 0x0E) = 0;
        *(s16 *)(*(u8 **)((u8 *)gBody + 0x64) + 0x10) = 0;
        update_object_rotation_matrix(gBody);
        actorObjectPtr = (void *)make_pointer_from_halves(gActor->field94, gActor->field92);
        ((ActorObj *)actorObjectPtr)->field40 = gType4FirstTableCount;
        ((ActorObj *)actorObjectPtr)->field48 = gType4SecondTableCount;
        *(f32 *)((u8 *)actorObjectPtr + 0x20) = *(f32 *)0x214310;
        gActorObject4 = actorObjectPtr;
        if (gAreaEntrySlotClaimedFlags[4] == 0) {
            if (D_8004EC28 == -1) {
                return;
            }
            gAreaEntrySlotClaimedFlags[4] = 1;
            prepend_record_to_owner_list(actorObjectPtr, (u8 *)actorObjectPtr + 0x74, D_80031460);
            gActor->flags &= ~0x10;
            gActor->flags &= 0xFFFBFFFF;
            set_actor_state(2);
            gActorObject4->field28 = find_nearest_visible_node((u8 *)gBody + 0x24, 2000.0f);
        }
        gActor->flags &= ~0x10;
        update_actor_ground_contact();
        modeValue = gActor->mode;
        if ((((u32)(modeValue - 0xD) >= 2) || gLevels[gLevelId].field8 == 1) && (modeValue != 0x14)) {
            apply_actor_damage();
        }
        if ((refresh_actor_line_of_sight_if_due() & 0xFF) == 0) {
            return;
        }
        get_actor_yaw_difference();
        if (gActor->mode != 1) {
            compute_actor_object_body_axes(gActorObject4);
            update_script_actor_line_of_sight_yaw(gActorObject4);
        }
        update_weapon_model_sequence(gActorObject4);
        modeValue = gActor->mode;
        if (modeValue == 0 || modeValue == 0xE) {
            goto dispatch;
        }
        if (modeValue == 0xD) {
            goto dispatch;
        }
        temp_v0_2 = find_entry_at_body_by_kind(4);
        if ((temp_v0_2 & 0xFFFF) != 0xFFFF && gActor->mode != 0x14) {
            gActorObject4->field2C = temp_v0_2;
            gActorObject4->field140 = 0;
            set_actor_state(0x14);
        }
        if (gActorObject4->field138 != 0) {
            temp_a1_2 = gActorObject4->field104;
            if (*(void **)((u8 *)temp_a1_2 + 0x0C) != D_800317B8) {
                if (temp_a1_2 != (void *)((u8 *)gActorObject4 + 0x74)) {
                    dereference_pointer_field_104(gActorObject4);
                    prepend_record_to_owner_list(gActorObject4, (u8 *)gActorObject4 + 0xBC, D_800317B8);
                }
            }
        }
        if (gActorObject4->field128 == 0) {
            temp_a0 = gActorObject4->field12C;
            if (temp_a0 < 0x4B0) {
                gActorObject4->field12C = temp_a0 + *(s32 *)(((u8 *)&gFrameTicks));
            } else {
                gActorObject4->field128 = 1;
            }
        }
        if (D_8004EC88[0] == gBody || D_8004EC88[1] == gBody) {
            if (gActorObject4->field104 != (void *)((u8 *)gActorObject4 + 0x74)) {
                temp_v1_3 = gActorObject4->field13E + D_80052776;
                gActorObject4->field13E = temp_v1_3;
                if ((temp_v1_3 & 0xFFFF) >= 0x29) {
                    var_a1 = &D_80031730;
                    candidateCount = 0;
                    if (D_80031730.y * D_80031730.y < gActor->field80) {
                        append_candidate_entry(candidateList, var_a1, &candidateCount);
                    } else {
                        append_candidate_entry(candidateList, D_80031544, &candidateCount);
                        append_candidate_entry(candidateList, D_80031594, &candidateCount);
                        var_a1 = D_800315E4;
                        append_candidate_entry(candidateList, var_a1, &candidateCount);
                    }
                    temp_v0_3 = pick_random_candidate_entry(gActorObject4, candidateList, candidateCount);
                    if (temp_v0_3 != 0) {
                        if (*(void **)((u8 *)gActorObject4->field104 + 0x0C) != temp_v0_3) {
                            dereference_pointer_field_104(gActorObject4);
                            prepend_record_to_owner_list(gActorObject4, (u8 *)gActorObject4 + 0xBC, temp_v0_3);
                        }
                    }
                }
            }
        } else {
            gActorObject4->field13E = 0;
        }

dispatch:
        temp_v1 = gActor->mode;
        if (temp_v1 < 0x15) {
            void **jumpTable = jtbl_214318;
            goto *jumpTable[temp_v1];
case0_lbl:
            play_actor_state_animation(10, 10, 10, 75);
            if (flag_is_set(0x82) != 0) {
                return;
            }
            if (gActorObject4->field5C == 0) {
                transform_motion_point(gActor->field10C, gActorObject4->field65, origin, transformed);
                spawn_object(transformed, (u8 *)gBody + 0x18, 0x14, 0, 0, D_203D80);
                gActorObject4->field5C = 1;
            }
            return;
case1_lbl:
            {
                void *animation;
                s16 animationId;

                actor_2 = gActor;
                animation = actor_2->field10C;
                animationId = *(s16 *)((u8 *)animation + 4);
                if (animationId == 0xB) {
                    s32 animFlags = *(s16 *)((u8 *)animation + 0x1C);
                    if ((animFlags & 2) == 0) {
                        goto dispatch_end;
                    }
                    actor_2->field5A = 1;
                    actor_2->fieldA0 = actor_2->fieldA0 + D_80052776;
                    actor_2->flags &= ~0x2000;
                    if ((s16)actor_2->fieldA0 < 0x79) {
                        goto dispatch_end;
                    }
                    play_actor_anim(0x10, 10);
                } else if (animationId == 0x10) {
                    s32 row8;
                    if ((set_state_if_anim_done(0xD) & 0xFF) == 0) {
                        goto dispatch_end;
                    }
                    row8 = gLevels[gLevelId].field8;
                    gActor->fieldA0 = 0;
                    if (row8 != 0) {
                        goto dispatch_end;
                    }
                    queue_sound((random_next() & 0x10) ? 0x32 : 0x33, 0x3F, 0x7FFF);
                } else {
                    play_actor_anim(0xB, 10);
                }
            }
            goto dispatch_end;
case2_lbl:
            play_actor_anim(0xD, 75);
            set_state_if_anim_done_with_weapon_init(2);
            goto dispatch_end;
case3_lbl:
            play_actor_anim(0xC, 100);
            return;
case4_lbl:
            gActor->flags &= ~0x8000;
            run_actor_script_commands(gActorObject4->field104, gActorObject4);
            goto dispatch_end;
case5_lbl:
            if (gActorObject4->field54 == 0) {
                gActorObject4->field54 = 1;
                gActorObject4->field4E = 0;
                gActorObject4->field52 = 0;
            }
            play_random_actor_anim_until_done(2, D_800313F0, 2);
            gActorObject4->field5D = 1;
            goto dispatch_end;
case6_lbl:
            switch (gActorObject4->field140) {
            case 0:
                gActorObject4->field28 = -3;
                gActorObject4->field140++;
                /* fall through */
            case 1:
                play_script_actor_animation(gActorObject4, *(u16 *)((u8 *)gActorObject4->field68 + 2));
                if ((steer_actor_toward_goal(gActorObject4) & 0xFF) != 0) {
                    gActorObject4->field140++;
                }
                break;
            case 2:
                if (gActorObject4->field01 == 0) {
                    play_script_actor_animation(gActorObject4, 8);
                } else {
                    set_actor_state(2);
                }
                break;
            }
            set_actor_state(2);
            goto dispatch_end;
default_lbl:
            set_actor_state(2);
            goto dispatch_end;
        } else {
            set_actor_state(2);
        }
dispatch_end:
        turn_actor_body_yaw_clamped(gActorObject4, D_8003188C);
        advance_actor_body_along_vector(gActor, gActorObject4);
        D_8004EC88[0] = 0;
        D_8004EC88[1] = 0;
    }
}
