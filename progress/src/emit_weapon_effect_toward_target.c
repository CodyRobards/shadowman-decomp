typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    Vec3 pos;
    Vec3 dir;
    s32 bone;
    f32 angle;
    s32 type;
    f32 len;
    s32 fx;
    f32 spinScale;
    f32 spinDrag;
    f32 life;
} Emitter;
typedef struct { f32 m[3][3]; u8 pad24[0x1C]; } Bone;
typedef struct { u8 pad0[0x40]; Bone *bones; } Model;
typedef struct { u8 pad0[0x40]; u8 unk40; u8 pad41[0xCB]; Model *model; } Player;
f64 cos(f64);
void normalize_vec(Vec3 *);
void transform_motion_point(Model *, s32, Vec3 *, Vec3 *);
void spawn_spin_particle(Vec3 *, Vec3 *, Vec3 *, s32, f32, f32, u32);
void spawn_effect_at(Vec3 *, Vec3 *, void *, s32, s32, s32);
extern u8 gWeaponSpawnDefs[][0x20];
extern Player *gActor;

/**
 * Spawns a weapon effect from the emitter bone. The emitter's local offset is
 * transformed into world space and its direction rotated by the bone matrix;
 * the effect is aimed at the target when the target direction lies inside the
 * emitter's angle cone (cosine test), otherwise along the bone axis. A
 * spinning particle is also spawned when the emitter has an effect index.
 */
void emit_weapon_effect_toward_target(Emitter *emitter, Vec3 *target) {
    Vec3 spawnPos;
    Vec3 boneAxis;
    Vec3 spinVel;
    Vec3 toTarget;
    Vec3 *localDir;
    f32 (*boneMatrix)[3];
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    f32 m00;
    f32 m01;
    f32 m02;
    f32 axisXTerm;
    f32 oy;
    f32 oz;

    transform_motion_point(gActor->model, emitter->bone, &emitter->pos, &spawnPos);
    localDir = &emitter->dir;
    boneMatrix = ((Bone *)(emitter->bone * sizeof(Bone) + (s32)gActor->model->bones))->m;
    dirX = localDir->x;
    dirY = localDir->y;
    dirZ = localDir->z;
    m00 = boneMatrix[0][0]; m01 = boneMatrix[0][1]; m02 = boneMatrix[0][2];axisXTerm = dirX * m00; boneAxis.y = dirX * boneMatrix[1][0] + dirY * boneMatrix[1][1] + dirZ * boneMatrix[1][2]; boneAxis.z = dirX * boneMatrix[2][0] + dirY * boneMatrix[2][1] + dirZ * boneMatrix[2][2];
    toTarget.x = target->x - spawnPos.x;
    toTarget.y = target->y - spawnPos.y;
    toTarget.z = target->z - spawnPos.z;
    boneAxis.x = axisXTerm + dirY * m01 + dirZ * m02;
    normalize_vec(&toTarget);
    if ((f32)cos(emitter->angle * 0.017453294f) <= fabs(toTarget.x * boneAxis.x + toTarget.y * boneAxis.y + toTarget.z * boneAxis.z)) {
        spawn_effect_at(&spawnPos, &toTarget, gWeaponSpawnDefs[emitter->type], 0, 1, gActor->unk40);
    } else {
        spawn_effect_at(&spawnPos, &boneAxis, gWeaponSpawnDefs[emitter->type], 0, 1, gActor->unk40);
    }
    spinVel.x = 0.0f;
    spinVel.y = emitter->len;
    spinVel.z = 0.0f;
    if (emitter->fx != -1) {
        spawn_spin_particle(&spawnPos, &boneAxis, &spinVel, emitter->fx, emitter->spinScale, emitter->spinDrag, (u32)emitter->life);
    }
}
