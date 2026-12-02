extern s16 D_8002D174;
extern u8 D_8002D178[];
void func_80229114(s32 arg0) {
    s32 *__base_D_8002D174;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp;
    f32 temp2;
    if (arg0 >= 0) {
        temp2 = *(f32 *)((char *)(D_8002D178) + 4);
        temp = (f32)arg0 * temp2;
        temp_fv0 = temp;
        __base_D_8002D174 = &D_8002D174;
        temp_fv0f = *(f32 *)0x201D78;
        if (!(temp_fv0f <= temp)) {
            (*(&D_8002D174)) = (s32)temp_fv0;
            return;
        }
        (*__base_D_8002D174) = (s32)(temp_fv0 - temp_fv0f) | 0x80000000;
    }
}
