extern void *gBody;
extern f32 gAimOrigin[3];
extern f32 D_8007AFD0[3];
void transformVector(f32, f32, s32, void *, void *);
void func_802403F8(void *, void *, f32, s32);

void trace_aim_probe(f32 a0, f32 a1, s32 a2) {
    f32 *p = gBody;
    gAimOrigin[0] = p[0x24 / 4];
    gAimOrigin[1] = p[0x28 / 4] + a1;
    gAimOrigin[2] = p[0x2C / 4];
    transformVector(a0, 0.0f, a2, D_8007AFD0, (char *)gBody + 0x34);
    D_8007AFD0[1] = gAimOrigin[1];
    D_8007AFD0[0] += gAimOrigin[0];
    D_8007AFD0[2] += gAimOrigin[2];
    func_802403F8(gAimOrigin, D_8007AFD0, 1.0f, 3);
}

