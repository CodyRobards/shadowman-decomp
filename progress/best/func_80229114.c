extern u32 D_8002D174;
extern f32 D_8002D178[];
void func_80229114(s32 arg0) {
    if (arg0 >= 0) {
        D_8002D174 = (u32)((f32)arg0 * D_8002D178[1]);
    }
}
