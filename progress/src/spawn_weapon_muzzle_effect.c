typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 pad0[0x40]; f32 (*matrices)[16]; } Skeleton;
typedef struct { u8 pad0[0x40]; u8 owner; u8 pad41[0xCB]; Skeleton *skeleton; } Actor;
typedef struct { u8 pad0[0xC]; Vec dir; s32 bone; f32 angle; s32 weapon; f32 speed; s32 effect; f32 m2C, m30, m34; } Muzzle;
typedef struct { u8 pad0[0xC]; Vec dir; u8 pad18[0xC]; Vec pos; } Player;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x20]; } Weapon;

f64 cos(f64);
void normalizeVec(Vec *);
void transform_motion_point(Skeleton *, s32, Muzzle *, Vec *);
void spawn_spin_particle(Vec *, Vec *, Vec *, s32, f32, f32, u32);
void spawn_effect_at(Vec *, Vec *, Weapon *, s32, s32, s32);
extern Weapon gWeaponSpawnDefs[];
extern Camera *gBody;
extern Player gCamera;
extern Actor *gActor;

static inline void rotate(f32 *out, f32 *in, f32 *m) {
    f32 x = in[0], y = in[1], z = in[2];
    out[0] = x * m[0] + y * m[1] + z * m[2];
    out[1] = x * m[3] + y * m[4] + z * m[5];
    out[2] = x * m[6] + y * m[7] + z * m[8];
}

void spawn_weapon_muzzle_effect(Muzzle *muzzle, Vec *target) {
    Vec pos;
    Vec dir;
    Vec spin;
    Vec delta;
    f32 limit;

    transform_motion_point(gActor->skeleton, muzzle->bone, muzzle, &pos);
    rotate(&dir.x, &muzzle->dir.x, gActor->skeleton->matrices[muzzle->bone]);
    delta.x = target->x - pos.x;
    delta.y = target->y - pos.y;
    delta.z = target->z - pos.z;
    normalizeVec(&delta);
    limit = cos(muzzle->angle * 0.017453294f);
    spin.x = 0.0f;
    spin.y = muzzle->speed;
    spin.z = 0.0f;
    if (muzzle->effect != -1) {
        spawn_spin_particle(&pos, &dir, &spin, muzzle->effect, muzzle->m2C, muzzle->m30, muzzle->m34);
    }
    if (fabs(delta.x * dir.x + delta.y * dir.y + delta.z * dir.z) >= limit) {
        delta.x = gCamera.pos.x - gBody->pos.x;
        delta.y = gCamera.pos.y - (gBody->pos.y + 100.0f);
        delta.z = gCamera.pos.z - gBody->pos.z;
        delta.x += gCamera.dir.x * 20.0f;
        delta.y += gCamera.dir.y * 20.0f;
        delta.z += gCamera.dir.z * 20.0f;
        spawn_effect_at(&pos, &delta, &gWeaponSpawnDefs[muzzle->weapon], 0, 1, gActor->owner);
    } else {
        dir.x = gCamera.pos.x - gBody->pos.x;
        dir.y = gCamera.pos.y - (gBody->pos.y + 100.0f);
        dir.z = gCamera.pos.z - gBody->pos.z;
        dir.x += gCamera.dir.x * 20.0f;
        dir.y += gCamera.dir.y * 20.0f;
        dir.z += gCamera.dir.z * 20.0f;
        spawn_effect_at(&pos, &dir, &gWeaponSpawnDefs[muzzle->weapon], 0, 1, gActor->owner);
    }
}
