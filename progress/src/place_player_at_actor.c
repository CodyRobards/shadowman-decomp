typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[3][3]; } Mat33;
typedef struct { Mat33 r; Vec3 t; } Mtx34;
typedef struct { u8 pad0[0xC]; Vec3 rotRate; s32 unk18; void *type; } Anim;
typedef struct { u8 pad0[0xC]; Anim *anim; } Track;
typedef struct { u8 pad0[0x18]; Vec3 rot; Vec3 pos; u8 pad30[4]; Mat33 mtx; u8 pad58[0x88 - 0x58]; Track *track; } Actor;
typedef struct { u8 pad0[0x10]; s32 motionY; u8 pad14[4]; Vec3 rot; Vec3 pos; } Camera;
typedef struct { u8 pad0[0x48]; Vec3 pos; } View;
typedef struct { f32 unk0; f32 dist; } CamDist;
extern f32 gApproachDist;
extern s32 gApproachPlaced;
extern Actor *gApproachActor;
extern u8 D_24D44C[];
extern f32 gFrameDelta;
extern Camera gCamera;
extern f32 gApproachYaw;
extern View gCameraSweep;
extern s32 gApproachYDrop;
void build_euler_rotation_matrix(Vec3 *, Mat33 *);
static inline void mulVec(Vec3 *o, Mat33 *m, Vec3 *v) {
    o->x = v->x * m->m[0][0] + v->y * m->m[0][1] + v->z * m->m[0][2];
    o->y = v->x * m->m[1][0] + v->y * m->m[1][1] + v->z * m->m[1][2];
    o->z = v->x * m->m[2][0] + v->y * m->m[2][1] + v->z * m->m[2][2];
}
static inline void setVec(Vec3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline Vec3 makeVec(f32 x, f32 y, f32 z) { Vec3 r; r.x = x; r.y = y; r.z = z; return r; }
/**
 * Teleports the player (gCamera) to gApproachDist from gApproachActor, along the
 * actor's facing direction, and mirrors the result into gCameraSweep. If the
 * actor's animation is of the special rotational type (its type pointer is the
 * D_24D44C descriptor), the actor rotation is first advanced by the animation's
 * per-frame rotation rates and a fresh rotation matrix built from it; otherwise
 * the actor's own matrix is used. Sets gApproachPlaced (so try_player_approach
 * does not immediately re-trigger), clears the player's vertical motion, and
 * drops the placed Y by gApproachYDrop.
 */
void place_player_at_actor(void) {
    Vec3 offset;
    Vec3 localOffset = { 0.0f, 0.0f, gApproachDist };
    Vec3 animatedRot;
    Mtx34 rotMtx;
    Anim *actorAnim;
    gApproachPlaced = 1;
    actorAnim = gApproachActor->track->anim;
    if (actorAnim->type == D_24D44C) {
        gApproachYaw += actorAnim->rotRate.y * gFrameDelta;
        gCamera.rot.y += actorAnim->rotRate.y * gFrameDelta;
        animatedRot = gApproachActor->rot;
        animatedRot.x += actorAnim->rotRate.x * gFrameDelta;
        animatedRot.y += actorAnim->rotRate.y * gFrameDelta;
        animatedRot.z += actorAnim->rotRate.z * gFrameDelta;
        build_euler_rotation_matrix(&animatedRot, &rotMtx.r);
        localOffset.z = gApproachDist;
        mulVec(&offset, &rotMtx.r, &localOffset);
    } else {
        mulVec(&offset, &gApproachActor->mtx, &localOffset);
    }
    gCameraSweep.pos.x = gCamera.pos.x = gApproachActor->pos.x + offset.x;
    gCameraSweep.pos.y = gCamera.pos.y = gApproachActor->pos.y + offset.y - gApproachYDrop;
    gCamera.motionY = 0;
    gCameraSweep.pos.z = gCamera.pos.z = gApproachActor->pos.z + offset.z;
}
