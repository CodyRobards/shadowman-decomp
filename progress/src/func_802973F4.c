typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 pad00[0x78]; s32 f78; u8 pad7C[4]; Vec3f f80; s32 f8C; s32 f90; } T_8006A510;
typedef struct { u8 pad00[0x14]; f32 f14; } T_8007DB78;
typedef struct { f32 cx, cy; } Pair;
typedef struct { Vec3f pos; u8 pad0C[0xC]; Vec3f vel; u8 pad24[0x24]; void *f48; u8 pad4C[8]; f32 f54; } Obj;
void func_80235F38(s32);
f32 func_802401D0(Vec3f *, Vec3f *, f32);
s32 func_80296F90(Obj *, s32);
s32 set_active_model(s32, s32, s32);
extern s32 D_8002D2B4;
extern Vec3f D_80036B1C;
extern s32 D_80036C90;
extern s32 gObjectList;
extern s32 gActiveModel;
extern s32 gTraceMode;
extern f32 D_8005EA40;
extern f32 D_8005EA44;
extern f32 D_8005EA48;
extern f32 D_8005EA4C;
extern Vec3f D_8007DB88;
extern T_8006A510 gSweepState;
extern T_8007DB78 gEffectState;

static inline u8 nonzero(Vec3f *v) {
    u8 r = 1;
    if (v->x == 0.0f && v->y == 0.0f && v->z == 0.0f) r = 0;
    return r;
}

s32 func_802973F4(Obj *arg0, f32 arg1)
{
    Vec3f from;
    Vec3f to;
    Vec3f v;
    Vec3f w;
    f32 c, k;
    u8 moving = 1;

    if (arg0->vel.x == 0.0f && arg0->vel.y == 0.0f && arg0->vel.z == 0.0f) {
        moving = 0;
    }
    if (moving) {
        to = arg0->pos;
        from = to;
        to.x += arg0->vel.x * D_8007DB88.y;
        to.y += arg0->vel.y * D_8007DB88.y;
        to.z += arg0->vel.z * D_8007DB88.y;
        if (set_active_model(gObjectList, D_8002D2B4, 0) == 0) {
            return;
        }
        gTraceMode = 1;
        func_802401D0(&from, &to, 4.0f);
        if (gSweepState.f78 == 1) {
            arg0->pos.x = gSweepState.f80.x;
            arg0->pos.y = gSweepState.f80.y;
            arg0->pos.z = gSweepState.f80.z;
            if (to.y <= gSweepState.f80.y) {
                arg0->vel = D_80036B1C;
                return 0;
            }
            gActiveModel = gSweepState.f8C;
            func_80235F38(gSweepState.f90);
            c = D_8005EA44;
            v = arg0->vel;
            k = D_8005EA40;
            w.x = v.x * c + v.z * -D_8005EA4C;
            w.y = v.y * k + (v.x * D_8005EA4C + v.z * c) * -D_8005EA48;
            w.z = v.y * D_8005EA48 + (v.x * D_8005EA4C + v.z * c) * k;
            w.y = -w.y;
            v.x = w.x * c + (w.y * -D_8005EA48 + w.z * k) * D_8005EA4C;
            v.y = w.y * k + w.z * D_8005EA48;
            v.z = w.x * -D_8005EA4C + (w.y * -D_8005EA48 + w.z * k) * c;
            arg0->vel.x = v.x * arg1;
            arg0->vel.y = v.y * arg1;
            arg0->vel.z = v.z * arg1;
            if (arg0->f48 == &D_80036C90) {
                func_80296F90(arg0, 0);
            }
            return 0;
        }
    }
    if (arg0->f54 != 0.0f) {
        arg0->pos.x += arg0->vel.x * D_8007DB88.y;
    }
    arg0->pos.y += arg0->vel.y * gEffectState.f14;
    arg0->pos.z += arg0->vel.z * gEffectState.f14;
    return moving;
}
