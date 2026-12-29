typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 pad0[0x3B]; u8 flag; u8 pad3C[0x9C - 0x3C]; s16 timer; } Obj;
extern Obj *gActor;
extern s32 randomNext(void);
extern void buildYawMatrix(f32 arg0);

void func_80279730(void) {
    Vec a;
    Vec b;

    if (gActor->flag != 0) {
        if (--gActor->timer <= 0) {
            gActor->timer = (randomNext() % 255) + 0x7F;
            b.x = 0.0f;
            b.y = *(f32 *)0x2143D0;
            b.z = 0.0f;
            a.x = *(f32 *)0x2143D4;
            a.y = *(f32 *)0x2143D8;
            a.z = 0.0f;
            buildYawMatrix(*(f32 *)0x2143DC);
        }
    }
}
