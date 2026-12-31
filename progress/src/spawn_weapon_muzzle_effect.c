typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 pad0[0x40]; f32 (*matrices)[16]; } Skeleton;
typedef struct { u8 pad0[0x40]; u8 ownerId; u8 pad41[0xCB]; Skeleton *skeleton; } Actor;
typedef struct {
    u8 pad0[0xC];
    Vec dir;
    s32 bone;
    f32 angle;
    s32 weapon;
    f32 speed;
    s32 effect;
    f32 particleScale, particleDrag, particleParam;
} Muzzle;
typedef struct { u8 pad0[0xC]; Vec dir; u8 pad18[0xC]; Vec pos; } Player;
typedef struct { u8 pad0[0x24]; Vec pos; } Camera;
typedef struct { u8 pad0[0x20]; } WeaponDef;

f64 cos(f64);
void normalize_vec(Vec *);
void transform_motion_point(Skeleton *, s32, Muzzle *, Vec *);
void spawn_spin_particle(Vec *, Vec *, Vec *, s32, f32, f32, u32);
void spawn_effect_at(Vec *, Vec *, WeaponDef *, s32, s32, s32);
extern WeaponDef gWeaponSpawnDefs[];
extern Camera *gBody;
extern Player gCamera;
extern Actor *gActor;

static inline void rotate(f32 *out, f32 *in, f32 *m) {
    f32 x = in[0], y = in[1], z = in[2];
    out[0] = x * m[0] + y * m[1] + z * m[2];
    out[1] = x * m[3] + y * m[4] + z * m[5];
    out[2] = x * m[6] + y * m[7] + z * m[8];
}

/* Fires the visual side of a weapon shot from a muzzle point: transforms
 * the muzzle position and direction into world space through the firing
 * actor's bone matrix, spawns the spinning particle for the muzzle's
 * effect (when it has one), then spawns the weapon's muzzle effect there.
 * The effect direction is the camera/body offset vector (body position
 * raised 100 units, plus 20 units along the camera direction); which local
 * it is built in depends on whether the shot direction falls inside the
 * muzzle's angle cone around the target. */
void spawn_weapon_muzzle_effect(Muzzle *muzzle, Vec *target) {
    Vec muzzlePos;
    Vec muzzleDir;
    Vec spinVec;
    Vec aimDelta;
    f32 coneCosLimit;

    transform_motion_point(gActor->skeleton, muzzle->bone, muzzle, &muzzlePos);
    rotate(&muzzleDir.x, &muzzle->dir.x, gActor->skeleton->matrices[muzzle->bone]);
    aimDelta.x = target->x - muzzlePos.x;
    aimDelta.y = target->y - muzzlePos.y;
    aimDelta.z = target->z - muzzlePos.z;
    normalize_vec(&aimDelta);
    coneCosLimit = cos(muzzle->angle * 0.017453294f);
    spinVec.x = 0.0f;
    spinVec.y = muzzle->speed;
    spinVec.z = 0.0f;
    if (muzzle->effect != -1) {
        spawn_spin_particle(&muzzlePos, &muzzleDir, &spinVec, muzzle->effect, muzzle->particleScale, muzzle->particleDrag, muzzle->particleParam);
    }
    if (fabs(aimDelta.x * muzzleDir.x + aimDelta.y * muzzleDir.y + aimDelta.z * muzzleDir.z) >= coneCosLimit) {
        aimDelta.x = gCamera.pos.x - gBody->pos.x;
        aimDelta.y = gCamera.pos.y - (gBody->pos.y + 100.0f);
        aimDelta.z = gCamera.pos.z - gBody->pos.z;
        aimDelta.x += gCamera.dir.x * 20.0f;
        aimDelta.y += gCamera.dir.y * 20.0f;
        aimDelta.z += gCamera.dir.z * 20.0f;
        spawn_effect_at(&muzzlePos, &aimDelta, &gWeaponSpawnDefs[muzzle->weapon], 0, 1, gActor->ownerId);
    } else {
        muzzleDir.x = gCamera.pos.x - gBody->pos.x;
        muzzleDir.y = gCamera.pos.y - (gBody->pos.y + 100.0f);
        muzzleDir.z = gCamera.pos.z - gBody->pos.z;
        muzzleDir.x += gCamera.dir.x * 20.0f;
        muzzleDir.y += gCamera.dir.y * 20.0f;
        muzzleDir.z += gCamera.dir.z * 20.0f;
        spawn_effect_at(&muzzlePos, &muzzleDir, &gWeaponSpawnDefs[muzzle->weapon], 0, 1, gActor->ownerId);
    }
}
