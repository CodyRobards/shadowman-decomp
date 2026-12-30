extern void set_current_actor(void);
extern void restore_current_actor(s32);
extern s32 randomNext(void);
extern char *gActor;

void func_80290950(void) {
    s32 r;
    set_current_actor();
    *(s32 *)(gActor + 0x44) |= 0x4004;
    *(s32 *)(gActor + 0x48) &= ~0x40;
    r = randomNext();
    *(f32 *)(gActor + 0xB0) = (f32)(r % 511);
    restore_current_actor(r / 511);
}
