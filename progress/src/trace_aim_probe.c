extern void *gBody;
extern f32 gAimOrigin[3];
extern f32 gAttackAimTarget[3];
void transformVector(f32, f32, s32, void *, void *);
void run_trace_sweep_with_mode(void *, void *, f32, s32);

void trace_aim_probe(f32 a0, f32 a1, s32 a2) {
    f32 *p = gBody;
    gAimOrigin[0] = p[0x24 / 4];
    gAimOrigin[1] = p[0x28 / 4] + a1;
    gAimOrigin[2] = p[0x2C / 4];
    transformVector(a0, 0.0f, a2, gAttackAimTarget, (char *)gBody + 0x34);
    gAttackAimTarget[1] = gAimOrigin[1];
    gAttackAimTarget[0] += gAimOrigin[0];
    gAttackAimTarget[2] += gAimOrigin[2];
    run_trace_sweep_with_mode(gAimOrigin, gAttackAimTarget, 1.0f, 3);
}

