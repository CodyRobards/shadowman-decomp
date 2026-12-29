typedef struct { char pad[0x8]; s32 b; char pad2[0xA]; s16 a; } S;
extern char gCameraPos;
s32 playSound(s32, void *, s32);
f32 func_8023B800(void *, s32);
void retire_actor(void *);
s32 func_80268E6C(s32, s32);

void func_80260740(S *arg0) {
    s32 b = arg0->b;
    if (arg0->a != 0x10 && func_8023B800(&gCameraPos, b + 0x24) < *(f32 *)0x20B40C && func_80268E6C(6, 0xC) != 0) {
        playSound(0xD0, &gCameraPos, 0);
        retire_actor(arg0);
    }
}

