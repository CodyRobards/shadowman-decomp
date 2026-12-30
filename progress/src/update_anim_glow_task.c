typedef struct { f32 x, y, z; } Vec_80250394;
typedef struct { Vec_80250394 pos; f32 unkC; f32 unk10; s32 unk14; } Emit_80250394;
typedef struct { u8 pad0[0x18]; Vec_80250394 rot; Vec_80250394 pos; } Obj_80250394;
typedef struct { u8 pad0[8]; Obj_80250394 *obj; u8 padC[0xA]; s16 state; } Task_80250394;
typedef struct { f32 m[12]; } Mtx_80250394;
extern Emit_80250394 gAnimEmitterA;
extern Emit_80250394 gAnimEmitterB;
extern u8 D_8004AEA0[];
s32 get_anim_track(void *, s32);
void advance_anim_player(Emit_80250394 *);
void calcAnglesToTarget(Emit_80250394 *, Emit_80250394 *, Vec_80250394 *);
void anglesToMatrix(Vec_80250394 *, Mtx_80250394 *);
void spawn_glow_particle(Vec_80250394 *, f32, f32, s32, s32, s32);

static inline void Column_80250394(Vec_80250394 *out, Mtx_80250394 *mtx, f32 k) {
    out->x = mtx->m[2] * k;
    out->y = mtx->m[5] * k;
    out->z = mtx->m[8] * k;
}

void update_anim_glow_task(Task_80250394 *task) {
    Obj_80250394 *obj = task->obj;

    if (task->state == 0) {
        s32 handle = get_anim_track(D_8004AEA0, 0xF0);
        gAnimEmitterA.unk14 = handle;
        gAnimEmitterB.unk14 = handle;
        gAnimEmitterA.unkC = 0.0f;
        gAnimEmitterB.unkC = *(f32 *)0x2031C0;
        gAnimEmitterA.unk10 = *(f32 *)0x2031C4;
        gAnimEmitterB.unk10 = *(f32 *)0x2031C4;
        task->state++;
    } else {
        Mtx_80250394 mtx;
        Vec_80250394 dir;
        Vec_80250394 offset;
        Vec_80250394 end;
        Vec_80250394 rot;
        f32 k;

        advance_anim_player(&gAnimEmitterA);
        advance_anim_player(&gAnimEmitterB);
        obj->pos.x = gAnimEmitterA.pos.x;
        obj->pos.y = gAnimEmitterA.pos.y - *(f32 *)0x2031C8;
        obj->pos.z = gAnimEmitterA.pos.z;
        calcAnglesToTarget(&gAnimEmitterA, &gAnimEmitterB, &obj->rot);
        obj->rot.y -= *(f32 *)0x2031CC;
        rot = obj->rot;
        anglesToMatrix(&rot, &mtx);
        k = *(f32 *)0x2031D0;
        dir.x = dir.y = 0.0f;
        dir.z = k;
        Column_80250394(&offset, &mtx, k);
        end.x = obj->pos.x + offset.x;
        end.y = obj->pos.y + offset.y;
        end.z = obj->pos.z + offset.z;
        spawn_glow_particle(&end, 2.0f, 600.0f, 255, 255, 255);
    }
}

