typedef struct { u8 pad[0x200]; f32 unk200; f32 unk204; u8 pad208[4]; f32 unk20C; f32 unk210; } S_282C;
typedef struct { s32 unk0; f32 unk4; } S_282C_t;
extern S_282C gScriptQueueState;
extern S_282C_t D_80030C68;
f32 fabsf(f32);
#define K(a) (*(f32 *)(a))

void func_802D282C(void)
{
    f32 diff;
    f32 dist;

    do { if (gScriptQueueState.unk20C < 0.0f) {
        gScriptQueueState.unk20C += K(0x218CAC);
    }
    if (gScriptQueueState.unk210 < 0.0f) {
        gScriptQueueState.unk210 += K(0x218CB0);
    }
    diff = gScriptQueueState.unk20C - gScriptQueueState.unk200;
    dist = fabsf(diff); } while (0);
    if (diff >= 0.0f) {
        if (dist > K(0x218CB4)) {
            gScriptQueueState.unk200 -= (K(0x218CB8) - dist) / D_80030C68.unk4;
            if (gScriptQueueState.unk200 < 0.0f) {
                gScriptQueueState.unk200 += K(0x218CB8);
            }
        } else {
            gScriptQueueState.unk200 += dist / D_80030C68.unk4;
        }
    } else {
        if (dist > K(0x218CBC)) {
            gScriptQueueState.unk200 += (K(0x218CC0) - dist) / D_80030C68.unk4;
            if (gScriptQueueState.unk200 > K(0x218CC4)) {
                gScriptQueueState.unk200 -= K(0x218CC0);
            }
        } else {
            gScriptQueueState.unk200 -= dist / D_80030C68.unk4;
        }
    }
    diff = gScriptQueueState.unk210 - gScriptQueueState.unk204;
    dist = fabsf(diff);
    if (diff >= 0.0f) {
        if (dist > K(0x218CC8)) {
            gScriptQueueState.unk204 -= (K(0x218CCC) - dist) / D_80030C68.unk4;
            if (gScriptQueueState.unk204 < 0.0f) {
                gScriptQueueState.unk204 += K(0x218CCC);
            }
        } else {
            gScriptQueueState.unk204 += dist / D_80030C68.unk4;
        }
    } else {
        if (dist > K(0x218CD0)) {
            gScriptQueueState.unk204 += (K(0x218CD4) - dist) / D_80030C68.unk4;
            if (gScriptQueueState.unk204 > K(0x218CD8)) {
                gScriptQueueState.unk204 -= K(0x218CD4);
            }
        } else {
            gScriptQueueState.unk204 -= dist / D_80030C68.unk4;
        }
    }
}
