extern char gCameraMatrix[];
typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 pad00[0x8C];
    s32 unk8C;
    s32 unk90;
} S_D_8006A510;

extern S_D_8006A510 gSweepState;
extern s32 gActorSlots[];
extern s32 D_8002DBE8;
extern s32 gFrameTicks;
extern s32 gActiveModel;
extern s32 gInputHeld;
extern u8 D_80075598[];
extern u8 gCameraPos[];
extern u8 gCamera[];
extern u8 gCameraMotion[];

void start_motion();
s32 func_802C9C58();
f32 trace_line_mode1(Vec3 *, Vec3 *, f32);
f32 func_802C880C();
f32 func_802CA45C();

void func_802CA958(void)
{
    volatile f32 sp18[3];
    f32 sp28[3];
    volatile f32 *p;
    f32 temp_ft1f;
    f32 temp_fv1f;
    f32 temp_ft0f;
    u8 *temp_v0;
    u8 *temp_s1;
    u8 *s1;
    f32 temp_ft0;
    f32 temp_ft0_1;
    f32 temp_fv0f;
    f32 temp_fv1f_2;
    f32 temp_fs0;
    S_D_8006A510 *dev;
    s32 i;
    f32 fs1f;
    f32 fs0;
    f32 fs1;
    f32 fs0f;
    f32 tmp;
    f32 cur;
    s32 *db;

    p = sp18;
    temp_ft1f = *(f32 *)0x21864C;
    sp18[0] = 0.0f;
    sp18[1] = temp_ft1f;
    sp18[2] = *(f32 *)0x218650;
    temp_fv1f = p[1];
    temp_ft0f = p[2];
    temp_v0 = ((u8 *)&gCameraMatrix);
    temp_ft0_1 = temp_fv1f * *(f32 *)(temp_v0 + 4) + temp_ft0f * *(f32 *)(temp_v0 + 8);
    temp_fv0f = temp_fv1f * *(f32 *)(temp_v0 + 0x10) + temp_ft0f * *(f32 *)(temp_v0 + 0x14);
    temp_s1 = temp_v0 - 0x34;
    temp_fv1f_2 = temp_fv1f * *(f32 *)(temp_v0 + 0x1C) + temp_ft0f * *(f32 *)(temp_v0 + 0x20);
    sp28[0] = temp_ft0_1;
    sp28[1] = temp_fv0f;
    sp28[2] = temp_fv1f_2;
    temp_fs0 = sp18[0];
    sp28[0] = temp_ft0_1 + *(f32 *)(temp_s1 + 0x24);
    sp28[1] = temp_fv0f + *(f32 *)(temp_s1 + 0x28);
    sp28[2] = temp_fv1f_2 + *(f32 *)(temp_s1 + 0x2C);
    *(Vec3 *)sp18 = *(Vec3 *)(temp_v0 - 0x10);
    ((f32 *)sp18)[1] += temp_ft1f;
    temp_ft0 = trace_line_mode1((Vec3 *)p, (Vec3 *)sp28, 1.0f);
    dev = &gSweepState;
    gActiveModel = dev->unk8C;
    if ((dev->unk90 != 0) && (temp_ft0 != temp_fs0)) {
        i = 0;
        if (gFrameTicks > 0) {
            fs1f = *(f32 *)0x218654;
            fs0 = *(f32 *)0x218658;
            fs1 = *(f32 *)0x21865C;
            fs0f = *(f32 *)0x218660;
            do {
                tmp = func_802C880C(gSweepState.unk90);
                cur = *(f32 *)(temp_s1 + 0x1C);
                tmp -= cur;
                if (fs1f < tmp) {
                    tmp -= fs0;
                }
                if (tmp < fs1) {
                    tmp += fs0;
                }
                i++;
                *(f32 *)(temp_s1 + 0x1C) = cur + tmp * fs0f;
            } while (i < gFrameTicks);
        }
    }
    s1 = gCameraPos;
    if (func_802CA45C(s1) == 0.0f) {
        start_motion(s1 - 0x24, gCameraMotion, 0x1A, 0xA, 0x28, 2);
    }
    if (!(gInputHeld & 4)) {
        start_motion(s1 - 0x24, gCameraMotion, 0x1A, 0xA, 0x28, 2);
    }
    db = gActorSlots;
    if (db[2] != 0 && db[6] != 0) {
        start_motion(s1 - 0x24, gCameraMotion, 0x12, 0xA, 0x28, 2);
    }
    if (db[2] != 0 || D_8002DBE8 != 0) {
        start_motion(gCamera, gCameraMotion, 0x1A, 0xA, 0x28, 2);
    }
    if (func_802C9C58() == 0) {
        start_motion(gCamera, gCameraMotion, 0x12, 0xA, 0x28, 2);
    }
}

