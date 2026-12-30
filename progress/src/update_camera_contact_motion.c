typedef struct { u8 pad0[0x3A0]; f32 unk3A0; u8 pad3A4[0x68]; s32 unk40C; s32 unk410; u8 pad414[0x11EC]; f32 unk1600; } Anim;
typedef struct { u8 pad0[0x30]; Anim *anim; } Actor;
typedef struct { u8 pad0[0xC]; f32 x, y, z; u8 pad18[0x1C]; f32 m[9]; } Body;
typedef struct { s32 unk0; u8 pad4[0x12]; s16 unk16; u8 pad18[0x368]; f32 unk380; } Ctl;
extern s32 gInputHeld;
extern s32 D_800458AC;
extern Ctl gContacts;
extern Actor gCameraMotion;
extern Body gCamera;
void transform_vector_by_matrix(f32, f32, f32, void *, void *);
void start_motion(void *, void *, s32, s32, s32, s32);

void update_camera_contact_motion(void) {
    f32 out[3];

    if ((gInputHeld & 0x80) && D_800458AC == 0 && gContacts.unk16 != 0 && gContacts.unk0 != 0) {
        gCameraMotion.anim->unk410 = 0;
        gCameraMotion.anim->unk40C = 0;
        transform_vector_by_matrix(gCamera.x, gCamera.y, gCamera.z, out, gCamera.m);
        D_800458AC = 1;
        if (gInputHeld & 1) {
            gCamera.x = 0;
            gCamera.y = 0;
            gCamera.z = 0;
            if (out[2] > *(f32 *)0x218430) {
                out[2] = *(f32 *)0x218430;
            }
            gCameraMotion.anim->unk3A0 = out[2];
            start_motion(&gCamera, &gCameraMotion, 0x22, 0xA, 0xA, 2);
            gContacts.unk380 = *(f32 *)0x218434;
        } else if (gInputHeld & 2) {
            if (out[2] < *(f32 *)0x218438) {
                out[2] = *(f32 *)0x218438;
            }
            gCameraMotion.anim->unk1600 = *(f32 *)0x21843C;
            start_motion(&gCamera, &gCameraMotion, 0x65, 0xA, 0xA, 2);
            gContacts.unk380 = *(f32 *)0x218440;
        } else {
            gCameraMotion.anim->unk3A0 = 0.0f;
            start_motion(&gCamera, &gCameraMotion, 0xF, 0xA, 0x14, 2);
            gContacts.unk380 = *(f32 *)0x218444;
        }
    }
}

