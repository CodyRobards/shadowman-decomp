typedef struct { u32 w0; u32 w1; } GfxL;
typedef union { struct { u8 col[3]; char pad1; u8 colc[3]; char pad2; s8 dir[3]; char pad3; } l; long long int force[2]; } LightL;
typedef union { struct { u8 col[3]; char pad1; u8 colc[3]; char pad2; } l; long long int force[1]; } AmbientL;
typedef struct { AmbientL a; LightL l[1]; } LightsL;
extern LightsL *gLightBuffer;
extern s32 gLightCount;

#define LIGHTCMD(pkt, adrs, n) { GfxL *_g = (GfxL *)(pkt); _g->w0 = ((u32)0xDC << 24) | (((16 - 1) / 8) << 19) | (((((n) * 24 + 24) / 8) & 0xFF) << 8) | 10; _g->w1 = (u32)(adrs); }

GfxL *func_80238A54(GfxL *gdl, f32 m[4][4]) {
    s32 i;
    f32 v[3];

    if (gLightBuffer == NULL) {
        return NULL;
    }
    {
        GfxL *_g = (GfxL *)(gdl++);
        _g->w0 = 0xDB020000;
        _g->w1 = gLightCount * 24;
    }
    for (i = 0; i < gLightCount; i++) {
        v[0] = gLightBuffer->l[i].l.dir[0];
        v[1] = gLightBuffer->l[i].l.dir[1];
        v[2] = -gLightBuffer->l[i].l.dir[2];
        gLightBuffer->l[i].l.dir[0] = v[0] * m[0][0] + v[1] * m[0][1] + v[2] * m[0][2];
        gLightBuffer->l[i].l.dir[1] = v[0] * m[1][0] + v[1] * m[1][1] + v[2] * m[1][2];
        gLightBuffer->l[i].l.dir[2] = v[0] * m[2][0] + v[1] * m[2][1] + v[2] * m[2][2];
        LIGHTCMD(gdl++, &gLightBuffer->l[i], i + 1);
    }
    LIGHTCMD(gdl++, &gLightBuffer->a, i + 1);
    return gdl;
}
