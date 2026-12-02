f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
s32 func_80299D50(s32, f32 *, f32 *, f32, f32, s32);
void func_802A6448(void *);
void func_802A6808(void);
extern f32 D_8007DB78[];
extern f32 D_8007DB88[];

typedef struct {
    char pad0[0x30];
    f32 m30;
    f32 m34;
    char pad38[0x19];
    s8 m51;
    char pad52[0x2];
    f32 m54;
    s32 m58;
    f32 m5C;
} Rec_func_802AD6AC_arg0;

void func_802AD6AC(void *arg0) {
    f32 sp18;
    s32 sp1C;
    f32 sp20;
    f32 sp28[3];
    f32 fs0;
    f32 fs1;
    f32 fv0;
    s32 i;
    f32 keep[2];

    if (((Rec_func_802AD6AC_arg0 *)arg0)->m51 == 0) {
        func_802A6808();
        fs0 = *(f32 *)0x216678;
        fs1 = *(f32 *)0x21667C;
        sp28[0] = 0.0f;
        sp28[2] = 0.0f;
        for (i = 0; i < 3; i++) {
            sp18 = ((Rec_func_802AD6AC_arg0 *)arg0)->m54;
            sp1C = ((Rec_func_802AD6AC_arg0 *)arg0)->m58;
            sp20 = ((Rec_func_802AD6AC_arg0 *)arg0)->m5C;
            sp18 += func_8022EBE8(fs0);
            sp20 += func_8022EBE8(fs0);
            sp28[1] = func_8022EC3C(fs0);
            func_80299D50(0x2C, &sp18, sp28, func_8022EC3C(*(f32 *)0x216680) + fs1, func_8022EC3C(*(f32 *)0x216684) + fs1, 1);
        }
    }
    if (((Rec_func_802AD6AC_arg0 *)arg0)->m51 != 2) {
        fv0 = ((Rec_func_802AD6AC_arg0 *)arg0)->m30 - D_8007DB78[5];
        ((Rec_func_802AD6AC_arg0 *)arg0)->m30 = fv0;
        if (fv0 <= 0.0f) {
            ((Rec_func_802AD6AC_arg0 *)arg0)->m30 = 0.0f;
        }
        fv0 = ((Rec_func_802AD6AC_arg0 *)arg0)->m34 + D_8007DB78[5] * *(f32 *)0x216688;
        ((Rec_func_802AD6AC_arg0 *)arg0)->m34 = fv0;
        if (*(f32 *)0x21668C < fv0) {
            ((Rec_func_802AD6AC_arg0 *)arg0)->m34 = 0.0f;
        }
    } else {
        ((Rec_func_802AD6AC_arg0 *)arg0)->m30 = ((Rec_func_802AD6AC_arg0 *)arg0)->m30 - D_8007DB88[1] * *(f32 *)0x216690;
    }
    if (((Rec_func_802AD6AC_arg0 *)arg0)->m30 <= 0.0f) {
        if (((Rec_func_802AD6AC_arg0 *)arg0)->m51 != 2) {
            ((Rec_func_802AD6AC_arg0 *)arg0)->m51 = 2;
        }
        func_802A6448(arg0);
    }
}
