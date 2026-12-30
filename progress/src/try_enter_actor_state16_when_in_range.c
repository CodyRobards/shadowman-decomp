typedef struct { u8 pad[0x40]; f32 f; u8 pad2[0x28]; } Row;
typedef struct { u8 pad[0x3B]; u8 b3B; u8 b3C; u8 pad3D[3]; u8 b40; u8 pad41[0xC]; s8 b4D; u8 pad4E[6]; u8 b54; } Obj;
extern Obj *gActor;
extern Row D_00212078[];
u8 func_80272198(f32, u8);
u32 randomNext(void);
void set_actor_state(s32);

s32 try_enter_actor_state16_when_in_range(s32 arg0, u32 arg1) {
    if (gActor->b3C != 3) {
        if (func_80272198(D_00212078[gActor->b40].f, gActor->b3B) == 1) {
            if (gActor->b4D-- <= 0) {
                gActor->b4D = randomNext() % arg1;
                gActor->b4D += 0x1F;
                gActor->b54 = 10;
                set_actor_state(0x10);
                return 1;
            }
        } else return 0;
    }
    return 0;
}

