typedef struct { s16 unk0; s16 unk2; s16 unk4; } E45640;
typedef struct { u8 pad[0x80]; s32 unk80; } S75568;
extern s32 gCameraEventFlags;
extern s32 gCameraViewIndex;
extern E45640 gCameraViewTable[];
extern u8 D_8004566C[];
extern s16 D_80044EA0[];
extern S75568 gCamera;
s32 load_texture_bank(s16, s32, s32);
s32 flag_is_set(s32);
void func_802965A0(void);
void func_80295D78(void);

void update_camera_texture(u8 arg0) {
    s16 flags;
    u16 i;

    flags = flag_is_set(0x40) != 0;
    if (flag_is_set(0x41)) {
        flags |= 2;
    }
    if (flag_is_set(0x42)) {
        flags |= 4;
    }
    if (flag_is_set(0x43)) {
        flags |= 8;
    }
    if (arg0 || (flags != gCameraEventFlags && gCameraViewTable[gCameraViewIndex].unk4 == -1)) {
        for (i = 0; i < 8; i++) {
            if (D_8004566C[(s16)i] == flags) {
                break;
            }
        }
        gCamera.unk80 = load_texture_bank(D_80044EA0[(s16)i], gCamera.unk80, 0);
    }
    gCameraEventFlags = flags;
    func_802965A0();
    func_80295D78();
}

