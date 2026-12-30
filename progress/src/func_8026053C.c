typedef struct S { char pad[8]; char *p8; char pad2[0xA]; s16 s16; } S;
extern s32 playSound(s32, void *, s32);
extern f32 distance_sq_between_points(void *, void *);
extern void retire_actor(void *);
extern void call_effect_channel_handler(s32, s32);
extern u16 gCameraMotionMode;
extern char gCameraPos[];
extern f32 D_20B400;

void func_8026053C(S *arg0) {
    char *p = arg0->p8;
    if (arg0->s16 != 0x10 && !(gCameraMotionMode & 4) && distance_sq_between_points(gCameraPos, p + 0x24) < *(f32 *)0x20B400) {
        playSound(0xE4, gCameraPos, 0);
        retire_actor(arg0);
        call_effect_channel_handler(1, 0x1F4);
    }
}

