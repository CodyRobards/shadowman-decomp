s32 func_80109318(s32, void *, s32);
f32 func_8022EC3C(f32);
s32 func_80232BD8(s32, s32);
void *func_80296BC0(void *, s32, s32 *);
extern char D_80036D10[];
extern f32 D_8007DB88[];

typedef struct {
    char pad0[0xC];
    f32 mC;
    char pad10[0x44];
    f32 m54;
} Rec_func_802A05C8_arg0;
typedef struct {
    char pad0[0x4C];
    f32 m4C;
    char pad50[0x4];
    f32 m54;
    s32 m58;
    f32 m5C;
} Rec_func_802A05C8_temp_v0;

void func_802A05C8(void *arg0_in) {
  void * arg0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    void *temp_v0;

    temp_fv0 = ((Rec_func_802A05C8_arg0 *)arg0_in)->m54;
  arg0 = arg0_in;
    if (!(temp_fv0 <= D_8007DB88[1])) {
        ((Rec_func_802A05C8_arg0 *)arg0)->m54 = (f32)(temp_fv0 - D_8007DB88[1]);
        return;
    }
    if (func_80232BD8(0x42C80000, 0) == 0) {
        goto tail;
    }
    func_80109318(0x10E, arg0, 0);
    temp_v0 = func_80296BC0(arg0, 0, (s32 *)D_80036D10);
    if (temp_v0 != NULL) {
        temp_fv0_2 = func_8022EC3C(*(f32 *)0x215EA4);
        ((Rec_func_802A05C8_temp_v0 *)temp_v0)->m4C = (f32)(temp_fv0_2 + *(f32 *)0x215EAC);
        ((Rec_func_802A05C8_temp_v0 *)temp_v0)->m54 = *(f32 *)0x215EA8;
        ((Rec_func_802A05C8_temp_v0 *)temp_v0)->m58 = 0;
        ((Rec_func_802A05C8_temp_v0 *)temp_v0)->m5C = *(f32 *)0x215EB0;
    }
tail:
    ((Rec_func_802A05C8_arg0 *)arg0)->m54 = (f32)(((Rec_func_802A05C8_arg0 *)arg0)->mC * (func_8022EC3C(*(f32 *)0x215EB4) + *(f32 *)0x215EB8));
}
