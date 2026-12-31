typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad0[0xC]; void *data; } Anim;
typedef struct {
    u8 pad00[0x3B];
    u8 mode;
    u8 pad3C[0x44 - 0x3C];
    s32 flags;
    u8 pad48[0x5A - 0x48];
    s16 field5A;
    u8 pad5C[0x92 - 0x5C];
    u16 field92;
    u16 field94;
} Player;
typedef struct {
    u8 pad00[0x20];
    f32 field20;
    u8 pad24[4];
    s16 field28;
    u8 pad2A[2];
    u16 field2C;
    u8 pad2E[0x5D - 0x2E];
    u8 field5D;
    u8 pad5E[0x68 - 0x5E];
    u16 *field68;
    u8 pad6C[0x74 - 0x6C];
    u8 anim74[0x48];
    u8 animBC[0x48];
    Anim *anim;
    u8 pad108[0x128 - 0x108];
    u8 field128;
    u8 pad129[3];
    u32 field12C;
    u8 pad130[8];
    u8 field138;
    u8 pad139[3];
    u16 field13C;
    u8 pad13E[0x170 - 0x13E];
    u16 field170;
} Boss;
typedef struct { u8 pad0[0xC]; s16 c, e, g; } Vel;
typedef struct { u8 pad0[0x24]; Vec3 pos; u8 pad30[0x64 - 0x30]; Vel *vel; } Obj;
typedef struct { u8 pad00[8]; s16 field8; u8 pad0A[0x2A]; } Row209890;

Boss *make_pointer_from_halves(s32, s32);
void update_actor_ground_contact(void);
u16 find_entry_at_body_by_kind(u16);
void play_script_actor_animation(Boss *, s32);
void update_script_actor_line_of_sight_yaw(Boss *);
void compute_actor_object_body_axes(Boss *);
u8 steer_actor_toward_goal(Boss *);
s16 find_nearest_visible_node(Vec3 *, f32);
void advance_actor_body_along_vector(Player *, Boss *);
void prepend_record_to_owner_list(Boss *, void *, void *);
void dereference_pointer_field_104(Boss *);
void *pick_random_candidate_entry(Boss *, void **, s32);
void run_actor_script_commands(Anim *, Boss *);
void turn_actor_body_yaw_clamped(Boss *, void *);
void update_object_rotation_matrix(Obj *);
s32 flag_is_set(s32);
u8 refresh_actor_line_of_sight_if_due(void);
void set_actor_state(u8);
void apply_actor_damage(void);
void play_actor_anim(s32, s32);
void get_actor_yaw_difference(void);
void retire_current_actor(void);
void set_state_if_anim_done_with_weapon_init(s32);
void play_random_actor_anim_until_done(s32, void *, s32);
void trace_and_record_floor_height(void);
void update_current_actor_emitter_points(void);
void refresh_body_variant(Obj *);
void start_level_entry(s32);

extern Row209890 gLevels[];
extern u8 D_80034754[], D_800347C0[], D_80034858[], D_800349C4[], D_80034A14[], D_80034B38[], D_80034B4C[];
extern s32 D_800458F0;
extern u8 D_8004EC85;
extern Obj *D_8004EC88[];
extern s32 gFrameTicks;
extern u16 D_80052776;
extern Obj *gBody;
extern s32 gLevelId;
extern Player *gActor;
extern Boss *gCurrentScriptActor;
extern u32 D_8007B1E4;

static inline void distSq(Vec3 *a, Vec3 *b, Vec3 *d, f32 *out)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
    *out = d->x * d->x + d->y * d->y + d->z * d->z;
}

/**
 * Per-frame tick for the current script actor: gated by flag 0x8A, it resolves the actor from gActor's
 * halves, updates ground contact, damage and line of sight, then switches on gActor->mode (0, 1, 2,
 * 12, 13, 14, 20) to play animations, steer, retire or start a level entry, before clamp-turning and
 * advancing the body and updating emitter points. Called through a table with no direct callers known.
 */
void tick_script_actor_behavior(void)
{
    void *anims[2];
    Vec3 home = { 20700.0f, 2900.0f, -2300.0f };
    Vec3 d;
    f32 distSqVal;
    u16 soundEntry;
    void *nextAnim;

    if (flag_is_set(0x8A) == 0) {
        if (D_800458F0 == 1) {
            trace_and_record_floor_height();
            refresh_body_variant(gBody);
        }
        return;
    }
    gCurrentScriptActor = make_pointer_from_halves(gActor->field94, gActor->field92);
    if (D_800458F0 == 1) {
        trace_and_record_floor_height();
        refresh_body_variant(gBody);
        return;
    }
    if (gCurrentScriptActor->field170 == 0) {
        gCurrentScriptActor->field170 = 1;
    }
    update_actor_ground_contact();
    gBody->vel->c = 0;
    gBody->vel->e = 0;
    gBody->vel->g = 0;
    update_object_rotation_matrix(gBody);
    gCurrentScriptActor = make_pointer_from_halves(gActor->field94, gActor->field92);
    gCurrentScriptActor->field20 = 0.8f;
    gActor->flags &= ~0x10;
    if (gCurrentScriptActor->field170 == 1) {
        D_8004EC85 = 1;
        prepend_record_to_owner_list(gCurrentScriptActor, gCurrentScriptActor->anim74, D_800347C0);
        gActor->flags &= ~0x40000;
        gCurrentScriptActor->field28 = find_nearest_visible_node(&gBody->pos, 2000.0f);
        gCurrentScriptActor->field170++;
    }
    if ((gActor->mode != 0xD && gActor->mode != 0xE) || gLevels[gLevelId].field8 == 1) {
        apply_actor_damage();
    }
    if (refresh_actor_line_of_sight_if_due() == 0) {
        return;
    }
    get_actor_yaw_difference();
    if (gActor->mode != 1) {
        compute_actor_object_body_axes(gCurrentScriptActor);
        update_script_actor_line_of_sight_yaw(gCurrentScriptActor);
    }
    if (gActor->mode != 0 && gActor->mode != 0xE && gActor->mode != 0xD) {
        soundEntry = find_entry_at_body_by_kind(5);
        if (soundEntry != 0xFFFF) {
            gCurrentScriptActor->field2C = soundEntry;
            set_actor_state(0x14);
        }
        if (gCurrentScriptActor->field138 != 0 && gCurrentScriptActor->anim->data != D_80034B38 && gCurrentScriptActor->anim != (Anim *)gCurrentScriptActor->anim74) {
            dereference_pointer_field_104(gCurrentScriptActor);
            prepend_record_to_owner_list(gCurrentScriptActor, gCurrentScriptActor->animBC, D_80034B38);
        }
        if (gCurrentScriptActor->field128 == 0) {
            if (gCurrentScriptActor->field12C < 0x4B0) {
                gCurrentScriptActor->field12C += gFrameTicks;
            } else {
                gCurrentScriptActor->field128 = 1;
            }
        }
        if (D_8004EC88[0] == gBody || D_8004EC88[1] == gBody) {
            if (gCurrentScriptActor->anim->data != D_800349C4 && gCurrentScriptActor->anim->data != D_80034A14 && gCurrentScriptActor->anim != (Anim *)gCurrentScriptActor->anim74) {
                gCurrentScriptActor->field13C += D_80052776;
                if (gCurrentScriptActor->field13C > 0x28) {
                    dereference_pointer_field_104(gCurrentScriptActor);
                    anims[0] = D_800349C4;
                    anims[1] = D_80034A14;
                    nextAnim = pick_random_candidate_entry(gCurrentScriptActor, anims, 2);
                    if (nextAnim != NULL) {
                        prepend_record_to_owner_list(gCurrentScriptActor, gCurrentScriptActor->animBC, nextAnim);
                    }
                }
            }
        } else {
            gCurrentScriptActor->field13C = 0;
        }
    }
    switch (gActor->mode) {
    case 0:
        switch (D_8007B1E4) {
        case 0:
            prepend_record_to_owner_list(gCurrentScriptActor, gCurrentScriptActor->anim74, D_80034858);
            distSq(&gBody->pos, &home, &d, &distSqVal);
            if (distSqVal > 570025.0f) {
                D_8007B1E4 = 2;
            } else {
                D_8007B1E4++;
            }
            break;
        case 1:
            run_actor_script_commands(gCurrentScriptActor->anim, gCurrentScriptActor);
            break;
        case 2:
            retire_current_actor();
            start_level_entry(0xE);
            return;
        }
        /* fall through */
    case 14:
        if (gLevels[gLevelId].field8 == 1) {
            gActor->field5A = 1;
            gActor->flags &= ~0x2000;
        }
        set_actor_state(0);
        break;
    case 13:
        play_actor_anim(6, 0x4B);
        set_state_if_anim_done_with_weapon_init(2);
        break;
    case 1:
        play_actor_anim(5, 0x64);
        return;
    case 2:
        gActor->flags &= ~0x8000;
        run_actor_script_commands(gCurrentScriptActor->anim, gCurrentScriptActor);
        break;
    case 12:
        play_random_actor_anim_until_done(2, D_80034754, 1);
        gCurrentScriptActor->field5D = 1;
        break;
    case 20:
        play_script_actor_animation(gCurrentScriptActor, gCurrentScriptActor->field68[1]);
        if (steer_actor_toward_goal(gCurrentScriptActor) == 0) {
            break;
        }
        /* fall through */
    default:
        set_actor_state(2);
        break;
    }
    turn_actor_body_yaw_clamped(gCurrentScriptActor, D_80034B4C);
    advance_actor_body_along_vector(gActor, gCurrentScriptActor);
    D_8004EC88[0] = NULL;
    D_8004EC88[1] = NULL;
    update_current_actor_emitter_points();
}
