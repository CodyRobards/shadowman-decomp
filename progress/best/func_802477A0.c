#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16; typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
M2C_UNK func_80234BEC(f32 *, f32 *, f32 *);
extern f32 D_80073318[3],D_80073350[3]; extern s32 D_80073364; extern f32 D_80074BC0; extern f32 D_80075568[12],D_8007BEB8[3];
void func_802477A0(void) {
    struct { f32 a[4]; f32 b[4]; f32 c[4]; } t;
    f32 q, temp, temp2;
    if (D_80073364) {
        t.a[0]=D_80073350[0] * *(f32*)0x202C74;
        q=*(f32*)0x202C74;
        t.a[1]=D_80073350[1]*q; t.a[2]=D_80073350[2]*q;
        temp=D_80073318[0]; t.b[0]=D_80075568[9]-temp;
        t.b[1]=D_80075568[10]-D_80073318[1];
        temp2=D_80073318[2]; t.b[2]=D_80075568[11]-temp2;
        D_80075568[6]+=D_80073350[0]*D_80074BC0;
        D_80075568[7]+=D_80073350[1]*D_80074BC0;
        D_80075568[8]+=D_80073350[2]*D_80074BC0;
        func_80234BEC(t.a,t.c,t.b);
        D_80073364=0;
        D_8007BEB8[0]=D_80074BC0*t.b[0];
        D_8007BEB8[1]=D_80074BC0*t.b[1];
        D_8007BEB8[2]=D_80074BC0*t.b[2];
    }
}
