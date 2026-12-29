extern void func_8027003C(void);
extern void func_8027006C(s32);
extern s32 randomNext(void);
extern char *gActor;

void func_80290950(void) {
    s32 r;
    func_8027003C();
    *(s32 *)(gActor + 0x44) |= 0x4004;
    *(s32 *)(gActor + 0x48) &= ~0x40;
    r = randomNext();
    *(f32 *)(gActor + 0xB0) = (f32)(r % 511);
    func_8027006C(r / 511);
}
