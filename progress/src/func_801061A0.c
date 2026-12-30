s32 init_thread_control_block(void *, s32, s32 *, s32, void *, s32);
s32 resume_thread(void *);
s32 setMem(s32 *, s32, s32);
s32 osCreateMesgQueue(void *, void *, s32);
extern s32 D_10635C;
extern s32 D_8004AF40;
void func_801061A0(void) {
    s32 *base = &D_8004AF40;
    base[0x4B8 / 4] = 0x96;
    base[0x100 / 4] = 0xDEADBEEF;
    osCreateMesgQueue((s8 *)base + 0x338, (s8 *)base + 0x350, 0x5A);
    setMem(base, 0xC9, 0x100);
    init_thread_control_block((s8 *)base + 0x108, 0x63, &D_10635C, 0, (s32 *)((s8 *)base + 0x100), 0x7D);
    resume_thread((s8 *)base + 0x108);
}
