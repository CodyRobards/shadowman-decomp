typedef struct { s8 n[3]; u8 pad; u32 color; } Vtx387D8;
typedef struct { f32 dir[3]; f32 r, g, b; f32 scale; } Light387D8;
typedef struct { u8 unk0[0x28]; Vtx387D8 *verts; u8 unk2C[0xE]; u16 count; } Model387D8;
typedef struct { u8 unk0[0x64]; Model387D8 *model; } Obj387D8;
void apply_spot_light_to_instance(Obj387D8 *, void *);
extern Light387D8 gVertexPointLights[];
extern f32 gVertexAmbientB;
extern f32 gVertexAmbientG;
extern f32 gVertexLightDir[3];
extern f32 gVertexAmbientR;
extern f32 gVertexDirLightB;
extern f32 gVertexDirLightG;
extern f32 gVertexDirLightR;
extern s32 gVertexPointLightCount;
extern s32 gActorSpotLightActive;
extern s32 gFixedSpotLightActive;
extern s32 D_8002DBF0;
extern s32 D_80031C50;

static inline void dot387D8(s8 *n, f32 *d, f32 *out, f32 k) {
    *out = n[0] * d[0];
    *out += n[1] * d[1];
    *out += n[2] * d[2];
    *out *= k;
}

/**
 * Computes a packed RGBA colour for every vertex of the instance's model: ambient terms
 * (gVertexAmbientR/G/B) plus the directional light term (vertex normal dotted with gVertexLightDir,
 * scaled by the constant at 0x202478 and gVertexDirLightR/G/B) plus each point light in
 * gVertexPointLights (falloff = dot * light scale), each channel clamped to 255. Afterwards applies
 * either active spot light (gActorSpotLightActive / gFixedSpotLightActive) to the instance shades.
 * Called while drawing a model instance.
 */
void apply_vertex_lighting(Obj387D8 *obj) {
    s16 loop_literal0;
    Vtx387D8 *v = obj->model->verts;
    s32 n;
    f32 d0;
    f32 d1;
    f32 r, g, b;
    f32 k;
    s32 i;
    s32 ir, ig, ib;
    Light387D8 *l;

    n = obj->model->count;
    n--;
    if (n != -1) {
        k = *(f32 *)0x202478;
        do {
            r = gVertexAmbientR;
            g = gVertexAmbientG;
            b = gVertexAmbientB;
            dot387D8(v->n, gVertexLightDir, &d0, k);
            do { do { do { if (d0 > 0.0f) {
                r += d0 * gVertexDirLightR;
                g += d0 * gVertexDirLightG;
                b += d0 * gVertexDirLightB;
            } } while (0); } while (0); } while (0);
            i = gVertexPointLightCount;
            l = gVertexPointLights;
            i--;
            if (i != -1) {
                loop_literal0 = -1;
    do {
                    dot387D8(v->n, l->dir, &d1, k);
                    if (d1 > 0.0f) {
                        d1 *= l->scale;
                        r += d1 * l->r;
                        g += d1 * l->g;
                        b += d1 * l->b;
                    }
                    l++;
                } while (--i != loop_literal0);
            }
            ib = b;
            if (ib > 0xFF) {
                ib = 0xFF;
            }
            ig = g;
            if (ig > 0xFF) {
                ig = 0xFF;
            }
            ir = r;
            if (ir > 0xFF) {
                ir = 0xFF;
            }
            v->color = (ir << 24) | ((ig & 0xFF) << 16) | ((ib & 0xFF) << 8) | 0xFF;
            v++;
        } while (--n != -1);
    }
    if (gActorSpotLightActive != 0) {
        apply_spot_light_to_instance(obj, &D_8002DBF0);
    }
    if (gFixedSpotLightActive != 0) {
        apply_spot_light_to_instance(obj, &D_80031C50);
    }
}
