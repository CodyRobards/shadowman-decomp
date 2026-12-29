/* adapted from similar verified C in func_80288710 in Shadowman (matched), with its names changed by decompdecomp */
extern char gWeaponInfo[];
extern s32 gBody;
extern void *gActor;
s32 func_8026F760(f32);
void playSound();

void func_80282294(void) {
    u8 *__base_D_212078;
    __base_D_212078 = gWeaponInfo;
    if ((func_8026F760(*(f32 *)((((u8 *)gActor)[0x40] * 0x6C) + __base_D_212078 + 0x10)) & 0xFF) == 1) {
        playSound(67, gBody + 0x24, 0);
    }
}
