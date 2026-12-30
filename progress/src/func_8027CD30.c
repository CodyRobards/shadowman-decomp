extern s32 randomNext();
extern void set_current_actor();
extern void restore_current_actor(void *);
extern s32 force_play_actor_anim(s32, s32);
typedef struct { u8 pad0[0x1C]; f32 f1C; } A;
extern A *gBody;
extern u8 *gActor;

void func_8027CD30(void) {
    s32 r;
    f32 a, b;
    set_current_actor();
    r = randomNext();
    a = *(f32 *)0x2146D4;
    b = *(f32 *)0x2146D8;
    gBody->f1C = (f32)(r % 360);
    *(f32 *)(gActor + 0xB0) = a;
    *(f32 *)(gActor + 0xBC) = b;
    *(s16 *)(gActor + 0xA8) = 0x96;
    *(s16 *)(gActor + 0xAC) = 2;
    force_play_actor_anim(0, 0);
    *(s16 *)(gActor + 0x90) = 0;
    *(s16 *)(gActor + 0x9E) = 5;
    *(u32 *)(gActor + 0x44) |= 0x20004;
    restore_current_actor(gActor);
}

