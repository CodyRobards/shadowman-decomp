s32 func_8024319C(void);
extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 D_8002D488;
extern s32 D_800458F0;
extern s32 D_80045C40;
extern s32 gCameraModeIndex;
extern void *D_80075510;
extern s32 gCameraMotion;
extern s32 gUnderwater;
extern u8 D_8007DB9B;

s32 is_camera_motion_button_triggered(void)
{
    s32 r;
    s32 ret;
    u16 *tbl;

    ret = 0;
    r = func_8024319C();
    if (r == 1) {
        if (D_800458F0 != 0) {
            if (D_80045C40 & 0x400) {
                D_80045C40 = D_80045C40 & ~0x400;
                ret = 1;
            }
            return ret;
        }
        if (D_8007DB9B != 0) {
            goto done;
        }
        if (gUnderwater == 0 && gCameraModeIndex != 6) {
            tbl = (u16 *)&gCameraMotion;
            if (!(tbl[0xE] & 4) && D_8002D488 == 0 && !(gInputHeld & 0x8000)
                && *(s16 *)((s8 *)D_80075510 + 0x16) != r
                && (gInputPressed & 0x400)
                && (u32)(tbl[2] - 0x76) >= 3U) {
                ret = 1;
            }
        }
    }
done:
    return ret;
}

