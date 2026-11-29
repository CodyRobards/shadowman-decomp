extern s32 D_800459B4;
void func_8023E724(s32 arg0, s32 arg1, void *arg2, void *arg3);
void func_80109318(s32 arg0, void *arg1, s32 arg2);

void func_8028C3F0(void) {
    f32 __repair_fzero = 0.0f;

    f32 sp10[3];
    s32 sp1C;
    

    sp10[2] = __repair_fzero;
    sp10[1] = __repair_fzero;
    sp10[0] = __repair_fzero;
    func_8023E724(D_800459B4, 0, sp10, &sp1C);
    func_80109318(-1, &sp1C, 0);
}
