s32 point_inside_box(f32, f32, f32, void *);
void start_level_entry(s32);
extern s32 D_800458F0;
extern s32 gNextLevelId;
extern u16 gCameraMotionMode;
extern s8 D_8007C328;
extern u8 D_8007DB9B;

typedef struct {
    char pad0[0x8];
    void *m8;
} Rec_func_802D2A48_arg0;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_802D2A48_temp_s0;
typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_802D2A48_D_80075568;
extern Rec_func_802D2A48_D_80075568 gCamera;

void func_802D2A48(void *arg0) {
    void *temp_s0;
    s32 temp_s1;

    if ((D_8007DB9B == 0) && (gNextLevelId == -1) && !(gCameraMotionMode & 4)) {
        if (D_800458F0 == 0) {
            temp_s0 = (((Rec_func_802D2A48_arg0 *) arg0)->m8);
            if (((((Rec_func_802D2A48_temp_s0 *) temp_s0)->m4) == 0) && (point_inside_box(gCamera.m24, gCamera.m28 - *(f32 *)0x219B44, gCamera.m2C, temp_s0 + 8) != 0)) {
                start_level_entry((((Rec_func_802D2A48_temp_s0 *) temp_s0)->m0));
            }
        } else {
            temp_s0 = (((Rec_func_802D2A48_arg0 *) arg0)->m8);
            temp_s1 = (((Rec_func_802D2A48_temp_s0 *) temp_s0)->m4);
            if ((temp_s1 == 1) && (point_inside_box(gCamera.m24, gCamera.m28 - *(f32 *)0x219B48, gCamera.m2C, temp_s0 + 8) != 0)) {
                D_8007C328 = (s8) temp_s1;
            }
        }
    }
}
