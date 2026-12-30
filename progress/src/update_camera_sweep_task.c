typedef struct { f32 x, y, z; } Vec_80250150;
typedef struct { Vec_80250150 pos; f32 unkC; f32 unk10; s32 unk14; } Emit_80250150;
typedef struct { u8 pad0[0x18]; Vec_80250150 rot; Vec_80250150 pos; } Obj_80250150;
typedef struct { u8 pad0[8]; Obj_80250150 *obj; u8 padC[0xA]; s16 state; } Task_80250150;
typedef struct { u8 pad0[0xC]; Vec_80250150 unkC; Vec_80250150 rot; Vec_80250150 pos; } Cam_80250150;
extern Emit_80250150 gAnimEmitterA;
extern Emit_80250150 gAnimEmitterB;
extern u8 D_8004AEA0[];
extern u8 gYawMatrix[];
extern s32 D_80072C44;
extern Vec_80250150 D_80073370;
extern Vec_80250150 D_80073380;
extern Cam_80250150 gCamera;
s32 play_sound_at(u8 *, s32, s32);
s32 func_80230EC0(void *, s32);
void advance_anim_player(Emit_80250150 *);
void calcAnglesToTarget(Emit_80250150 *, Emit_80250150 *, Vec_80250150 *);
void buildYawMatrix(f32);
void transformVector(f32, f32, f32, Vec_80250150 *, void *);

void update_camera_sweep_task(Task_80250150 *task) {
    Obj_80250150 *obj = task->obj;

    if (task->state == 0) {
        s32 handle = func_80230EC0(D_8004AEA0, 0x135);
        gAnimEmitterA.unk14 = handle;
        gAnimEmitterB.unk14 = handle;
        task->state++;
        D_80072C44 = play_sound_at((u8 *)&obj->pos, 0x7F, 0x145);
    } else {
        Vec_80250150 offset;
        f32 height;
        f32 k;

        advance_anim_player(&gAnimEmitterA);
        advance_anim_player(&gAnimEmitterB);
        obj->pos.x = gAnimEmitterA.pos.x;
        height = *(f32 *)0x2031B0;
        obj->pos.y = gAnimEmitterA.pos.y - *(f32 *)0x2031AC + height;
        obj->pos.z = gAnimEmitterA.pos.z;
        calcAnglesToTarget(&gAnimEmitterA, &gAnimEmitterB, &obj->rot);
        gCamera.rot.x = obj->rot.x;
        gCamera.rot.y = obj->rot.y;
        gCamera.rot.z = obj->rot.z;
        buildYawMatrix(obj->rot.y);
        transformVector(0.0f, *(f32 *)0x2031B4, 170.0f, &offset, gYawMatrix);
        gCamera.pos.x = gAnimEmitterA.pos.x + offset.x;
        gCamera.pos.y = gAnimEmitterA.pos.y + offset.y + height;
        gCamera.pos.z = gAnimEmitterA.pos.z + offset.z;
        k = *(f32 *)0x2031B8;
        transformVector(0.0f, k, k, &offset, gYawMatrix);
        D_80073370.x = gAnimEmitterA.pos.x + offset.x;
        D_80073370.y = gAnimEmitterA.pos.y + offset.y + height;
        D_80073370.z = gAnimEmitterA.pos.z + offset.z;
        obj->rot.y += *(f32 *)0x2031BC;
        D_80073380.x = obj->rot.x;
        D_80073380.y = obj->rot.y;
        D_80073380.z = obj->rot.z;
        gCamera.unkC.x = 0.0f;
        gCamera.unkC.y = 0.0f;
        gCamera.unkC.z = 0.0f;
    }
}

