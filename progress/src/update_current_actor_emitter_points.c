typedef struct { f32 x, y, z; } Vec7484;
typedef struct {
    u8 pad00[0x140];
    Vec7484 pos;
    Vec7484 dir;
    Vec7484 prevPos;
    Vec7484 prevDir;
} Cam7484;
typedef struct { f32 m[3][3]; u8 pad24[0x1C]; } Mtx7484;
typedef struct { u8 pad00[0x40]; Mtx7484 *mtx; } Model7484;
typedef struct { u8 pad00[0x10C]; Model7484 *model; } State7484;
typedef struct { Vec7484 unk00; Vec7484 offset; s32 joint; } Data7484;
void transform_motion_point(Model7484 *, s32, Data7484 *, Vec7484 *);
extern Data7484 gWeaponEmitter;
extern State7484 *gActor;
extern Cam7484 *gCurrentScriptActor;

static __inline__ void rotate7484(Vec7484 *out, Vec7484 *v, Mtx7484 *mtx) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;
    out->x = x * mtx->m[0][0] + y * mtx->m[0][1] + z * mtx->m[0][2];
    out->y = x * mtx->m[1][0] + y * mtx->m[1][1] + z * mtx->m[1][2];
    out->z = x * mtx->m[2][0] + y * mtx->m[2][1] + z * mtx->m[2][2];
}

void update_current_actor_emitter_points(void) {
    f32 scale;

    gCurrentScriptActor->prevDir = gCurrentScriptActor->dir;
    gCurrentScriptActor->prevPos = gCurrentScriptActor->pos;
    transform_motion_point(gActor->model, gWeaponEmitter.joint, &gWeaponEmitter, &gCurrentScriptActor->pos);
    rotate7484(&gCurrentScriptActor->dir, &gWeaponEmitter.offset, &gActor->model->mtx[gWeaponEmitter.joint]);
    scale = *(f32 *)0x214FF8;
    gCurrentScriptActor->dir.x *= scale;
    gCurrentScriptActor->dir.y *= scale;
    gCurrentScriptActor->dir.z *= scale;
    gCurrentScriptActor->dir.x += gCurrentScriptActor->pos.x;
    gCurrentScriptActor->dir.y += gCurrentScriptActor->pos.y;
    gCurrentScriptActor->dir.z += gCurrentScriptActor->pos.z;
}

