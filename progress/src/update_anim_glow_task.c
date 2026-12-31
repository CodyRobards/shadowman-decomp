typedef struct { f32 x, y, z; } AnimVec;
typedef struct { AnimVec pos; f32 time; f32 speed; s32 track; } AnimEmitter;
typedef struct { u8 pad0[0x18]; AnimVec rot; AnimVec pos; } AnimObj;
typedef struct { u8 pad0[8]; AnimObj *obj; u8 padC[0xA]; s16 state; } AnimTask;
typedef struct { f32 m[12]; } AnimMatrix;
extern AnimEmitter gAnimEmitterA;
extern AnimEmitter gAnimEmitterB;
extern u8 gAnimationArchive[];
s32 get_anim_track(void *, s32);
void advance_anim_player(AnimEmitter *);
void calc_angles_to_target(AnimEmitter *, AnimEmitter *, AnimVec *);
void angles_to_matrix(AnimVec *, AnimMatrix *);
void spawn_glow_particle(AnimVec *, f32, f32, s32, s32, s32);

static inline void facingOffset(AnimVec *out, AnimMatrix *mtx, f32 k) {
    out->x = mtx->m[2] * k;
    out->y = mtx->m[5] * k;
    out->z = mtx->m[8] * k;
}

/**
 * Anim-path glow task, invoked through a table like update_camera_sweep_task.
 * First frame loads shared anim track 0xF0 into both emitters (A time 0, B
 * offset time, same speed) and advances state. Later frames advance both
 * emitters, place the object at emitter A's height-adjusted position, aim
 * it from A toward B, and spawn a white glow particle (size 2, life 600)
 * ahead of it. The forward vector is written but unused for the offset,
 * which is recomputed from the rotation matrix column; kept as in the ROM.
 * Float constants at 0x2031C0..0x2031D0 are genuine ROM rodata.
 */
void update_anim_glow_task(AnimTask *task) {
    AnimObj *obj = task->obj;

    if (task->state == 0) {
        s32 track = get_anim_track(gAnimationArchive, 0xF0);
        gAnimEmitterA.track = track;
        gAnimEmitterB.track = track;
        gAnimEmitterA.time = 0.0f;
        gAnimEmitterB.time = *(f32 *)0x2031C0;
        gAnimEmitterA.speed = *(f32 *)0x2031C4;
        gAnimEmitterB.speed = *(f32 *)0x2031C4;
        task->state++;
    } else {
        AnimMatrix matrix;
        AnimVec forward;
        AnimVec forwardOffset;
        AnimVec glowPos;
        AnimVec aimAngles;
        f32 reach;

        advance_anim_player(&gAnimEmitterA);
        advance_anim_player(&gAnimEmitterB);
        obj->pos.x = gAnimEmitterA.pos.x;
        obj->pos.y = gAnimEmitterA.pos.y - *(f32 *)0x2031C8;
        obj->pos.z = gAnimEmitterA.pos.z;
        calc_angles_to_target(&gAnimEmitterA, &gAnimEmitterB, &obj->rot);
        obj->rot.y -= *(f32 *)0x2031CC;
        aimAngles = obj->rot;
        angles_to_matrix(&aimAngles, &matrix);
        reach = *(f32 *)0x2031D0;
        forward.x = forward.y = 0.0f;
        forward.z = reach;
        facingOffset(&forwardOffset, &matrix, reach);
        glowPos.x = obj->pos.x + forwardOffset.x;
        glowPos.y = obj->pos.y + forwardOffset.y;
        glowPos.z = obj->pos.z + forwardOffset.z;
        spawn_glow_particle(&glowPos, 2.0f, 600.0f, 255, 255, 255);
    }
}
