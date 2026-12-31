f32 func_8011B7E0(f32, f32);
extern f32 sqrtf(f32);
void *play_sound_at(void *, s32, s16);
void stop_sound(void *);
s32 random_next(void);
f32 random_offset(f32);
f32 random_scaled(f32);
s32 get_particle_frame_count(s32);
void spawn_effect(s32, void *, void *, f32, f32, s32);
void spawn_particle_with_rotation(s32, f32 *, f32 *, f32);
void spawn_typed_particle(f32 *, f32 *, f32, f32, f32, s32, f32, s32);
void play_sound_by_index(void *, s32);
void run_contact_callback(void *, void *);
s32 level8_current_actor_fx_suppressed(void);
s32 lookup_actor_table_value(u8, s32);
void record_contact_hit(void *, void *, void *);
extern s32 gParticleVelBase;
extern s32 D_800458F0;
extern s16 D_00216BFE;
typedef struct { f32 x, y, z; } Vec3f;
extern Vec3f *gView;
typedef struct { u8 pad[0x80]; Vec3f position; void *mesh; void *selection; } PositionSource;
extern PositionSource gSweepState;
extern Vec3f gEffectContactPos;

typedef struct { void *a; void *b; s8 c; } Link;
typedef struct {
    u8 pad_0[0xC];
    Link *link;
    u8 pad_10[0xC];
    void *sound;
    u8 pad_20[0x8];
    f32 f28;
    f32 f2C;
    f32 f30;
    u8 pad_34[0x1C];
    u8 flags;
    s8 count;
    u8 pad_52[2];
    u8 f54[0xC];
    Vec3f pos;
} Obj;

/**
 * Contact-callback handler for a burst/sweep effect object, invoked through a table with a phase in
 * contactPhase. On a first hit (phase 1) it records the contact, spawns impact effect/particles and a
 * sound, and either links the object to the hit actor at the contact position (restarting its looping
 * sound) or scatters it randomly around the view position; on phases 0/2 it spawns a rotating particle
 * at the sweep position oriented along the contacted vertex. Sets the object's handled flag (bit 2)
 * when done.
 */
void handle_effect_object_contact(Obj *effectObj, s32 contactPhase, void **contactInfo) {
    f32 rotation[3];
    f32 spawnPos[3];
    f32 particleDir[3];
    Vec3f burstPos;
    f32 transformedPos[3];
    u8 forceLink;
    u32 i;
    void *s5;
    void *s4;
    void *s3;
    Link *link;
    f32 *m;
    f32 *vtx;
    f32 r;
    f32 x;
    f32 y;
    f32 z;
    f32 d;

    forceLink = 0;
    if (contactPhase == 1 && effectObj->count == 0) {
        if (!(effectObj->flags & 4)) {
            s5 = ((void **)contactInfo)[2];
            s4 = *(void **)((u8 *)s5 + 0x6C);
            record_contact_hit(s4, s5, effectObj);
            if (!(level8_current_actor_fx_suppressed() & 0xFF)) {
                for (i = 0; i < 3; i++) {
                    burstPos.x = gEffectContactPos.x + random_offset(30.0f);
                    burstPos.y = gEffectContactPos.y + random_offset(30.0f);
                    burstPos.z = gEffectContactPos.z + random_offset(30.0f);
                    spawn_effect(0x24, &gEffectContactPos, &gParticleVelBase, 4.0f, random_scaled(0.1f) + 0.15f, 3);
                }
                burstPos = gEffectContactPos;
                for (i = 0; i < 0x10; i++) {
                    particleDir[0] = random_offset(10.0f);
                    particleDir[1] = random_offset(10.0f);
                    particleDir[2] = random_offset(10.0f);
                    r = random_scaled(20.0f) + 30.0f;
                    spawn_typed_particle(&burstPos.x, particleDir, 1.0f, r, 32.0f, 0x23, random_scaled(get_particle_frame_count(0x23) - 1), 3);
                }
            }
            if ((random_next() % 10) >= 7) {
                forceLink = 1;
            }
            if ((*((u8 *)s4 + 0x3B) == 0xE && *(s16 *)((u8 *)s4 + 0x5A) == 1) || *((u8 *)s4 + 0x40) == 0x19 || forceLink) {
                switch (lookup_actor_table_value(*((u8 *)s4 + 0x40), 2)) {
                case 4:
                case 5:
                case 6:
                    if (effectObj->f28 < 5.0f) {
                        link = effectObj->link;
                        if (link == NULL) {
                            return;
                        }
                        link->a = s4;
                        link->b = s5;
                        link->c = 1;
                        effectObj->pos = *(Vec3f *)s5;
                        effectObj->count++;
                        effectObj->f30 = effectObj->f2C = 200.0f;
                        if (effectObj->sound != NULL) {
                            stop_sound(effectObj->sound);
                        }
                        if (D_800458F0 == 0) {
                            effectObj->sound = play_sound_at(effectObj->f54, 0x7F, D_00216BFE);
                        }
                    } else {
                        effectObj->pos = *gView;
                        effectObj->f30 = effectObj->f2C = 80.0f;
                    }
                    break;
                default:
                    d = random_offset(150.0f);
                    if (d < 0.0f) {
                        d -= 70.0f;
                    } else {
                        d += 70.0f;
                    }
                    effectObj->pos.x = gView->x + d;
                    d = random_offset(150.0f);
                    if (d < 0.0f) {
                        d -= 70.0f;
                    } else {
                        d += 70.0f;
                    }
                    effectObj->pos.y = gView->y + d;
                    d = random_offset(150.0f);
                    if (d < 0.0f) {
                        d -= 70.0f;
                    } else {
                        d += 70.0f;
                    }
                    effectObj->pos.z = gView->z + d;
                    effectObj->f30 = effectObj->f2C = 80.0f;
                    break;
                }
            } else {
                d = random_offset(150.0f);
                if (d < 0.0f) {
                    d -= 70.0f;
                } else {
                    d += 70.0f;
                }
                effectObj->pos.x = gView->x + d;
                d = random_offset(150.0f);
                if (d < 0.0f) {
                    d -= 70.0f;
                } else {
                    d += 70.0f;
                }
                effectObj->pos.y = gView->y + d;
                d = random_offset(150.0f);
                if (d < 0.0f) {
                    d -= 70.0f;
                } else {
                    d += 70.0f;
                }
                effectObj->pos.z = gView->z + d;
                effectObj->f30 = effectObj->f2C = 80.0f;
            }
            effectObj->flags |= 4;
            if (!(level8_current_actor_fx_suppressed() & 0xFF)) {
                spawn_effect(0, effectObj->f54, &gParticleVelBase, 4.0f, 0.3f, 3);
            }
        }
    } else if (!(effectObj->flags & 4)) {
        if (contactPhase == 2) {
            s3 = contactInfo[2];
            run_contact_callback(effectObj, contactInfo);
            if (!(level8_current_actor_fx_suppressed() & 0xFF)) {
                vtx = (f32 *)(*(u8 **)((u8 *)gSweepState.mesh + 0x1C) + *(u16 *)((u8 *)gSweepState.selection + 8) * 0x10);
                m = (f32 *)((u8 *)s3 + 0x34);
                x = vtx[0];
                y = vtx[1];
                z = vtx[2];
                transformedPos[0] = x * m[0] + y * m[1] + z * m[2];
                transformedPos[1] = x * m[3] + y * m[4] + z * m[5];
                transformedPos[2] = x * m[6] + y * m[7] + z * m[8];
                rotation[0] = func_8011B7E0(sqrtf(transformedPos[0] * transformedPos[0] + transformedPos[2] * transformedPos[2]), -transformedPos[1]);
                rotation[1] = func_8011B7E0(-transformedPos[0], -transformedPos[2]);
                rotation[2] = 0.0f;
                spawnPos[0] = gSweepState.position.x;
                spawnPos[1] = gSweepState.position.y;
                spawnPos[2] = gSweepState.position.z;
                spawn_particle_with_rotation(0, spawnPos, rotation, effectObj->f28 * 8.0f + 64.0f);
                if (D_800458F0 == 0) {
                    play_sound_by_index(effectObj, 0x1C);
                }
            }
        }
        effectObj->f30 = 0.0f;
    }
    if (!(effectObj->flags & 4) && contactPhase == 0 && !(level8_current_actor_fx_suppressed() & 0xFF)) {
        vtx = (f32 *)(*(u8 **)((u8 *)contactInfo[0] + 0x1C) + *(u16 *)((u8 *)contactInfo[1] + 8) * 0x10);
        rotation[0] = func_8011B7E0(sqrtf(vtx[0] * vtx[0] + vtx[2] * vtx[2]), -vtx[1]);
        rotation[1] = func_8011B7E0(-vtx[0], -vtx[2]);
        rotation[2] = 0.0f;
        spawnPos[0] = gSweepState.position.x;
        spawnPos[1] = gSweepState.position.y;
        spawnPos[2] = gSweepState.position.z;
        spawn_particle_with_rotation(0, spawnPos, rotation, effectObj->f28 * 8.0f + 64.0f);
        if (D_800458F0 == 0) {
            play_sound_by_index(effectObj, 0x1C);
        }
    }
    effectObj->flags |= 4;
}
