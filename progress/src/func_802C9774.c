typedef struct { char pad[0x28]; f32 f; } S;
typedef struct { char pad[8]; s32 a; char pad2[0xC]; s32 b; } T;
typedef struct { s32 x; f32 y; } U;
void start_motion(void *, void *, s32, s32, s32, s32);
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 gInputPressed;
extern T gActorSlots;
extern U D_80045420;
extern f32 D_800458C4;
extern s32 gCameraMotion;
extern S gCamera;

void func_802C9774(void) {
    gCamera.f -= D_800458C4;
    D_80045420.y = gCamera.f;
    if (gInputPressed.value & 0x80) {
        start_motion(&gCamera, &gCameraMotion, 0x58, 0xA, 0x28, 2);
    }
    if (gActorSlots.b != 0 && gActorSlots.a != 0) {
        start_motion(&gCamera, &gCameraMotion, 0x58, 0xA, 0x28, 2);
    }
}

