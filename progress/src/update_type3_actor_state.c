typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    char pad0[4];
    s16 m4;
    char pad6[0x16];
    s16 m1C;
} Ctl;

typedef struct {
    char pad0[0x1C];
    s16 pad:14;
    s16 b:1;
    s16 c:1;
} Ctl2;
typedef struct {
    char pad0[0x1C];
    u16 pad:14;
    u16 ub:1;
    u16 c:1;
} Ctl3;
#define ub b
typedef struct {
    char pad0[0x3B];
    u8 m3B;
    char pad3C[0x8];
    u32 m44;
    s32 m48;
    char pad4C[0xE];
    s16 m5A;
    char pad5C[0x24];
    f32 m80;
    char pad84[0xE];
    u16 m92;
    u16 m94;
    char pad96[0xA];
    s16 mA0;
    char padA2[0x6A];
    Ctl *m10C;
} Player;

typedef struct {
    char pad0[2];
    u16 m2;
} Anim;

typedef struct {
    char pad0[0xC];
    void *mC;
} Link;

typedef struct {
    char pad0[0x20];
    f32 m20;
    char pad24[4];
    s16 m28;
    char pad2A[2];
    s16 m2C;
    char pad2E[0x12];
    u16 m40;
    char pad42[2];
    s32 m44;
    s16 m48;
    char pad4A[4];
    s16 m4E;
    char pad50[2];
    s16 m52;
    u16 m54;
    char pad56[7];
    u8 m5D;
    char pad5E[0xA];
    Anim *m68;
    char pad6C[0x98];
    Link *m104;
    char pad108[0x20];
    u8 m128;
    char pad129[3];
    u32 m12C;
    char pad130[8];
    u8 m138;
    char pad139[3];
    u8 m13C;
    u8 m13D;
    u16 m13E;
    u16 m140;
    u8 m142;
} Ent;

typedef struct {
    char pad0[0xC];
    s16 mC;
    s16 mE;
    s16 m10;
} Cam;

typedef struct {
    char pad0[0x1C];
    f32 m1C;
    char pad20[4];
    Vec3 m24;
    char pad30[0x34];
    Cam *m64;
} Obj;

typedef struct {
    char pad0[0x3E];
    u8 m3E;
} Mode;

typedef struct {
    char pad0[0x14];
    Mode *m14;
} Game;

typedef struct {
    char pad0[8];
    s16 m8;
    char padA[0x2A];
} Room;

typedef struct {
    u8 m0, m1, m2, m3;
} Flags;

typedef struct {
    Obj *m0;
    Obj *m4;
} Pair;

extern Game *gCurrentLevel;
extern s32 D_800458F0;
extern Obj *gBody;
extern Player *gActor;
extern Ent *gType3Object;
extern s16 D_8004EC26;
extern u16 gType3FirstTableCount;
extern u16 gType3SecondTableCount;
extern Flags gAreaEntrySlotClaimedFlags;
extern Pair D_8004EC88;
extern s32 D_800331B8;
extern s32 D_80033620;
extern s32 D_800337F4;
extern s32 D_80033148;
extern s32 gCameraPos;
extern u32 gFrameTicks;
extern u16 D_80052776;
extern f32 gCameraPosY;
extern s32 gLevelId;
extern Room D_00209890[];
extern u8 gAimYawLimits;
extern char D_00214C30[];
extern char D_00214C4C[];

void set_mem(void *, s32, s32);
void update_actor_ground_contact(void);
void trace_and_record_floor_height(void);
void refresh_body_variant(Obj *);
s32 flag_is_set(s32);
void apply_actor_damage(void);
void start_level_entry(s32);
void update_object_rotation_matrix(Obj *);
s32 make_pointer_from_halves(s32, s32);
f32 yaw_between_points(Vec3 *, void *);
void prepend_record_to_owner_list(Ent *, void *, void *);
s16 find_nearest_visible_node(Vec3 *, f32);
void set_actor_state(s32);
void apply_second_saved_weapon_model(void);
u8 refresh_actor_line_of_sight_if_due(void);
void get_actor_yaw_difference(void);
void compute_actor_object_body_axes(Ent *);
void update_script_actor_line_of_sight_yaw(Ent *);
void update_weapon_model_sequence(Ent *);
s16 find_entry_at_body_by_kind(u16);
u32 random_next(void);
void dereference_pointer_field_104(Ent *);
void play_actor_state_animation(s32, s32, s32, s32);
void play_actor_anim(s32, s32);
u8 set_state_if_anim_done(s32);
void load_sound_by_name(s32, char *, s32, s32);
void set_state_if_anim_done_with_weapon_init(s32);
void run_actor_script_commands(Link *, Ent *);
void play_random_actor_anim_until_done(s32, void *, s32);
void play_script_actor_animation(Ent *, u16);
u8 steer_actor_toward_goal(Ent *);
s16 find_nearest_reachable_node(Vec3 *, s32, s16);
void update_script_actor_anim_loop_flag(Ent *);
void restart_script_actor_animation(Ent *, s32);
u8 is_actor_wait_condition_met(void);
void turn_actor_body_yaw_clamped(Ent *, void *);
void advance_actor_body_along_vector(Player *, Ent *);

/**
 * Per-frame state-machine update for the type-3 script actor held in gType3Object:
 * ground-contact/damage checks, timers that trigger state 0x14/0x15/0x16 reactions, and a switch on
 * the actor state driving animations, steering toward goals/nodes, and movement.
 */
void update_type3_actor_state(void) {
    Vec3 scratchVec;
    Ent *type3Obj;
    s16 foundEntry;
    u8 actorState;
    Ctl *ctl;

    set_mem(&scratchVec, 0, 0xC);
    if (gCurrentLevel->m14->m3E != 2) {
        return;
    }
    update_actor_ground_contact();
    if (D_800458F0 == 1) {
        trace_and_record_floor_height();
        refresh_body_variant(gBody);
        return;
    }
    if (flag_is_set(0x71) == 0) {
        apply_actor_damage();
        if (gActor->m48 & 0x10000) {
            start_level_entry(8);
            D_8004EC26 = 1;
        }
    }
    gBody->m64->mC = 0;
    gBody->m64->mE = 0;
    gBody->m64->m10 = 0;
    update_object_rotation_matrix(gBody);
    type3Obj = (Ent *) make_pointer_from_halves(gActor->m94, gActor->m92);
    type3Obj->m40 = gType3FirstTableCount;
    type3Obj->m48 = gType3SecondTableCount;
    type3Obj->m20 = *(f32 *) 0x214C68;
    gType3Object = type3Obj;
    if (gAreaEntrySlotClaimedFlags.m3 == 0) {
        if (D_8004EC26 == -1) {
            gBody->m1C = yaw_between_points(&gBody->m24, &gCameraPos);
            return;
        }
        type3Obj->m128 = 1;
        gType3Object->m12C = 1200;
        gAreaEntrySlotClaimedFlags.m3 = 1;
        prepend_record_to_owner_list(gType3Object, (char *) gType3Object + 0x74, &D_800331B8);
        gType3Object->m28 = find_nearest_visible_node(&gBody->m24, 2000.0f);
        gActor->m44 &= ~0x40000;
        set_actor_state(2);
        apply_second_saved_weapon_model();
    }
    if (refresh_actor_line_of_sight_if_due() == 0) {
        return;
    }
    get_actor_yaw_difference();
    if (gActor->m3B != 1) {
        compute_actor_object_body_axes(gType3Object);
        update_script_actor_line_of_sight_yaw(gType3Object);
    }
    update_weapon_model_sequence(gType3Object);
    actorState = gActor->m3B;
    if (actorState != 0 && actorState != 0xE && actorState != 0xD) {
        foundEntry = find_entry_at_body_by_kind(3);
        if ((u16) foundEntry != 0xFFFF && gActor->m3B != 0x14) {
            gType3Object->m2C = foundEntry;
            gType3Object->m13D = 0;
            set_actor_state(0x14);
        }
        if ((D_8004EC88.m0 == gBody || D_8004EC88.m4 == gBody)
            && gActor->m3B != 0x15 && gActor->m3B != 0x16) {
            gType3Object->m13E += D_80052776;
            if (gType3Object->m13E >= 0x3D) {
                set_actor_state(0x15);
                if ((random_next() & 1) && gActor->m80 > *(f32 *) 0x214C6C) {
                    set_actor_state(0x16);
                }
                gType3Object->m13C = 0;
            }
        } else {
            gType3Object->m13E = 0;
        }
        if (gType3Object->m138 >= 8) {
            Link *l = gType3Object->m104;
            if (l->mC != &D_80033620 && l != (Link *) ((char *) gType3Object + 0x74)) {
                dereference_pointer_field_104(gType3Object);
                prepend_record_to_owner_list(gType3Object, (char *) gType3Object + 0xBC, &D_80033620);
            }
        }
        if (gType3Object->m128 == 0) {
            if (gType3Object->m12C < 1200) {
                gType3Object->m12C += gFrameTicks;
            } else {
                gType3Object->m128 = 1;
            }
        }
        if (*(f64 *) 0x214C70 < __builtin_fabs(gBody->m24.y - gCameraPosY)) {
            gType3Object->m140 += D_80052776;
            if (gType3Object->m140 >= 0x29) {
                gType3Object->m142 = 1;
            } else {
                gType3Object->m142 = 0;
            }
        } else {
            gType3Object->m140 = 0;
            gType3Object->m142 = 0;
        }
    }
    if (!(gActor->m3B == 0xD || gActor->m3B == 0xE) || D_00209890[gLevelId].m8 == 1) {
        apply_actor_damage();
    }
    switch (gActor->m3B) {
    case 0:
        play_actor_state_animation(6, 6, 6, 0x4B);
        gAimYawLimits = 1;
        return;
    case 14:
        ctl = gActor->m10C;
        if (ctl->m4 == 0x11) {
            s32 f = ctl->m1C;
            if (f & 2) {
                gActor->m5A = 1;
                gActor->mA0 += D_80052776;
                gActor->m44 &= ~0x2000;
                if (gActor->mA0 >= 0x79) {
                    play_actor_anim(0x12, 0xA);
                }
            }
        } else if (ctl->m4 == 0x12) {
            if (set_state_if_anim_done(0xD) != 0) {
                s32 x = D_00209890[gLevelId].m8;
                gActor->mA0 = 0;
                if (x == 0) {
                    if (random_next() & 0x10) {
                        load_sound_by_name(0x14, D_00214C30, 1, 0x7F);
                    } else {
                        load_sound_by_name(0x14, D_00214C4C, 1, 0x7F);
                    }
                }
            }
        } else {
            play_actor_anim(0x11, 0xA);
        }
        break;
    case 13:
        play_actor_anim(0x10, 0x4B);
        set_state_if_anim_done_with_weapon_init(2);
        break;
    case 1:
        play_actor_anim(0xC, 0x64);
        return;
    case 2:
        gActor->m44 &= ~0x8000;
        run_actor_script_commands(gType3Object->m104, gType3Object);
        break;
    case 12:
        if (gType3Object->m54 == 0) {
            gType3Object->m54 = 1;
            gType3Object->m4E = 0;
            gType3Object->m52 = 0;
        }
        play_random_actor_anim_until_done(2, &D_80033148, 4);
        gType3Object->m5D = 1;
        break;
    case 20:
        switch (gType3Object->m13D) {
        case 0:
            gType3Object->m28 = -3;
            gType3Object->m13D++;
        case 1:
            play_script_actor_animation(gType3Object, gType3Object->m68->m2);
            if (steer_actor_toward_goal(gType3Object) != 0) {
                set_actor_state(2);
            }
            break;
        }
        break;
    case 21:
        play_script_actor_animation(gType3Object, gType3Object->m68->m2);
        switch (gType3Object->m13C) {
        case 0:
            gType3Object->m28 = -3;
            if ((gType3Object->m2C = find_nearest_reachable_node(&gBody->m24, gType3Object->m44, gType3Object->m48)) == -1) {
                set_actor_state(2);
            }
            gType3Object->m13C++;
            break;
        case 1:
            if (steer_actor_toward_goal(gType3Object) != 0) {
                set_actor_state(2);
            }
            break;
        }
        break;
    case 22:
        update_script_actor_anim_loop_flag(gType3Object);
        switch (gType3Object->m13C) {
        case 0:
            restart_script_actor_animation(gType3Object, 9);
            gType3Object->m13C++;
            break;
        case 1:
            if (is_actor_wait_condition_met() != 0) {
                play_script_actor_animation(gType3Object, 8);
                gType3Object->m13C++;
            }
            break;
        case 2:
            if (is_actor_wait_condition_met() != 0) {
                set_actor_state(2);
            }
            break;
        }
        break;
    default:
        set_actor_state(2);
        break;
    }
    turn_actor_body_yaw_clamped(gType3Object, &D_800337F4);
    advance_actor_body_along_vector(gActor, gType3Object);
    D_8004EC88.m0 = 0;
    D_8004EC88.m4 = 0;
}
