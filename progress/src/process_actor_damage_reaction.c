typedef struct { f32 x, y, z; } V81380;
typedef struct { s32 unk0; u8 pad4[8]; s32 unkC; } O81380;
typedef struct {
    V81380 pos;
    u8 padC[0x18];
    s32 unk24;
    s32 unk28f;
    s32 unk2C;
    u8 pad30[4];
    f32 m[4][3];
    void *unk64;
    O81380 *unk68;
} C81380;
typedef struct {
    u8 pad0[0x38];
    u8 unk38;
    u8 pad39[2];
    u8 unk3B;
    u8 pad3C[8];
    s32 unk44;
    u8 pad48[0x12];
    s16 unk5A;
    u8 pad5C[0x40];
    s16 unk9C;
    u8 pad9E[2];
    s16 unkA0;
    u8 padA2[0x66];
    s8 *unk108;
} P81380;
typedef struct { u8 pad0[8]; s16 unk8; u8 padA[0x2A]; } E81380;
extern C81380 *gBody;
extern P81380 *gActor;
extern E81380 gLevels[];
extern s32 gLevelId;
extern u8 gCameraObjectEnabled;
extern s32 gFrameTicks;
f32 trace_floor_height(s32, s32, s32);
void update_object_rotation_matrix(void *);
void apply_actor_damage(void *);
void handle_anim_state_2_and_start_sound(void);
void trigger_actor_reaction_once(void);
void stop_sound(s8 *);
s32 play_sound(s16, s32, s32);
void set_actor_state(u8);

static inline void xform81380(V81380 *out, s16 *in, f32 (*m)[3]) {
    f32 x = in[0];
    f32 y = in[1];
    f32 z = in[2];
    out->x = x * m[0][0] + y * m[0][1] + z * m[0][2] + m[3][0];
    out->y = x * m[1][0] + y * m[1][1] + z * m[1][2] + m[3][1];
    out->z = x * m[2][0] + y * m[2][1] + z * m[2][2] + m[3][2];
}

/**
 * Per-frame actor update run through a table. In actor state 0x62 it snaps the body's height to the
 * traced floor (plus an offset), refreshes the body matrix and recomputes the body position from the
 * joint point through that matrix. Then, gated by the level's flag and gCameraObjectEnabled, it marks the damage
 * receiver and applies the pending hit; reaction 0 starts the death sound/immunity and counts down a
 * timer before finishing, reaction 0xE revives health to 1, clears flag 0x2000 and sets actor state 2.
 * A receiver state of 8 is reset to 0 at the end.
 */
void process_actor_damage_reaction(void) {
    O81380 *damageData;
    s32 *receiverState;

    if (gActor->unk38 == 0x62) {
        *(f32 *)&gBody->unk28f = trace_floor_height(gBody->unk24, gBody->unk28f, gBody->unk2C) + *(f32 *)0x214B00;
        update_object_rotation_matrix(gBody);
        xform81380(&gBody->pos, (s16 *)((u8 *)gBody->unk64 + 0xC), gBody->m);
    }
    damageData = gBody->unk68;
    if (gLevels[gLevelId].unk8 == 0 || gCameraObjectEnabled == 0) {
        damageData->unkC = 0;
        return;
    }
    damageData->unkC = 1;
    apply_actor_damage(damageData);
    switch (gActor->unk3B) {
    case 0:
        if (gActor->unk9C == 0) {
            gActor->unk9C = 1;
            gActor->unk44 |= 0x10000;
            handle_anim_state_2_and_start_sound();
            stop_sound(gActor->unk108);
            gActor->unk108 = 0;
            play_sound(0xEE, (s32)&gBody->unk24, 0);
        }
        if (gActor->unkA0 != 0) {
            if (gFrameTicks >= gActor->unkA0) {
                gActor->unkA0 = 0;
                trigger_actor_reaction_once();
            } else {
                gActor->unkA0 -= gFrameTicks;
            }
        }
        break;
    case 2:
        break;
    case 0xE:
        gActor->unk5A = 1;
        gActor->unk44 &= ~0x2000;
        set_actor_state(2);
        break;
    }
    receiverState = &gBody->unk68->unk0;
    if (*receiverState == 8) {
        *receiverState = 0;
    }
}

