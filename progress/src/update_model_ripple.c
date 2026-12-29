typedef struct { u16 pos, uv, color; } ModelVert;
typedef struct { s16 x, y, z; } ModelPos;
typedef struct { s16 u, v; } ModelUv;
typedef struct { u8 pad0[4]; u8 r, g, b, a; } ModelColor;
typedef struct {
    u8 pad0[0x18];
    ModelPos *pos;
    u8 pad1C[4];
    ModelVert *verts;
    ModelUv *uvs;
    ModelColor *colors;
    u8 pad2C[0xA];
    u16 count;
} Model;
typedef struct { u8 pad0[0x64]; Model *model; } ModelObj;
f32 math_cos(f32);
f32 math_sin(f32);

/**
 * Animates one frame of a radial ripple over a model: every vertex's texture
 * coordinates are pushed along a sine wave radiating from the model's centre,
 * and its colour is painted from the effect's progress t. alpha is the base
 * opacity and fades with distance from the centre, rotation and phase are
 * angles in degrees, and the vertices within one unit of the centre are
 * flashed solid white.
 */
void update_model_ripple(ModelObj *obj, u8 alpha, f32 rotation, f32 phase, f32 t)
{
    Model *model = obj->model;
    ModelVert *vert = model->verts;
    u32 vertCount = model->count;
    ModelPos *pos = model->pos;
    ModelUv *uvs = model->uvs;
    ModelColor *colors = model->colors;
    u32 i;
    f32 x, z, dist, baseAngle, waveAngle, ampScale, offU, offV, baseSin, waveSin, ampX, ampZ, pushX, pushZ;
    u32 uvIdx, colorIdx;

    for (i = 0; i < vertCount; vert++, i++) {
        x = pos[vert->pos].x;
        z = pos[vert->pos].z;
        colorIdx = vert->color;
        uvIdx = vert->uv;
        dist = -sqrtf(x * x + z * z);
        colors[colorIdx].r = t * 5.0f + 250.0f;
        colors[colorIdx].g = t * 112.0f + 143.0f;
        colors[colorIdx].b = t * 255.0f;
        baseAngle = (phase + rotation) * 0.017453294f;
        ampScale = t + 0.8f;
        baseSin = math_sin(baseAngle) * 0.5f;
        ampX = ampScale * (baseSin * (1.0f - t) + 0.2f) * 0.01f;
        waveAngle = (dist + phase + rotation) * 0.017453294f;
        pushX = x * ampX;
        offU = pushX + math_sin(waveAngle) * 0.5f;
        ampZ = ampScale * (-math_cos(baseAngle) * 0.5f + 0.2f) * 0.01f;
        pushZ = z * ampZ;
        waveSin = math_sin(waveAngle) * 0.5f;
        offV = pushZ + waveSin * (1.0f - t);
        uvs[uvIdx].u = offU * 1024.0f;
        uvs[uvIdx].v = offV * 1024.0f;
        if (dist > -1.0f && dist < 1.0f) {
            colors[colorIdx].a = alpha;
            colors[colorIdx].r = 0xFF;
            colors[colorIdx].g = 0xFF;
            colors[colorIdx].b = 0xFF;
        } else {
            colors[colorIdx].a = (f32) alpha - -dist * (f32) alpha * 0.01f;
        }
    }
}
