void *func_801088D4();
extern int func_80116EB0(int *, void *, int);
extern int D_8004DF20;

typedef struct { int field_0; int field_4; signed char field_8; signed char field_9; signed char field_A; unsigned char pad_B[1]; short field_C; short field_E; float field_10; } Rec;

void func_80108A18(s32 arg0, s32 arg1, s8 arg2, s8 arg3, s32 arg4, f32 arg5) {
    void *temp_v0;
    f32 *p;

    p = &arg5;
    temp_v0 = func_801088D4();
    if (temp_v0 != NULL) {
        ((Rec*)temp_v0)->field_0 = 6;
        do { ((Rec*)temp_v0)->field_4 = 6;
        ((Rec*)temp_v0)->field_10 = *p;
        ((Rec*)temp_v0)->field_8 = arg0;
        ((Rec*)temp_v0)->field_9 = arg2;
        ((Rec*)temp_v0)->field_A = arg3;
        ((Rec*)temp_v0)->field_E = (s16) arg1;
        ((Rec*)temp_v0)->field_C = arg4;
        func_80116EB0(&D_8004DF20, temp_v0, 1); } while (0);
    }
}
