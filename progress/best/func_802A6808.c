typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
M2C_UNK func_80239480(M2C_UNK *);
M2C_UNK func_8023959C(M2C_UNK *);
f32 func_8025DA38(f32, f32, f32);
M2C_UNK func_80267F78();
M2C_UNK func_802A1FCC(f32, M2C_UNK *, s32, M2C_UNK);
M2C_UNK func_802A64B0(void *, M2C_UNK);
M2C_UNK func_802A6DF4(void *);
M2C_UNK func_802A73A8(void *);
M2C_UNK func_802A75E4(void *, M2C_UNK *);
M2C_UNK func_802A7A58();
s32 func_802A7C3C(void *);
extern M2C_UNK D_2A706C;
extern M2C_UNK D_2A793C;
extern M2C_UNK D_2A7B60;
extern u32 D_80036E08;
extern M2C_UNK D_80075518;
extern M2C_UNK D_8007BBD0;
extern s32 D_8007BD3C;
extern void *D_8007BD48;
extern M2C_UNK D_8007BD50;
extern u8 D_8007BD5C;
extern void *D_8007BD6C;
extern s32 *D_8007BD70;
extern M2C_UNK D_8007DB78;

void func_802A6808(void *arg0) {
    D_8007BD6C = arg0;
    D_8007BD5C = 0;
    D_80036E08 = 0;
    D_8007BD70 = *(s32 **)((s8 *)arg0 + 8);
}
