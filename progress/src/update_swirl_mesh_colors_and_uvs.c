typedef struct { s16 x, y, z; } MeshVertexPos;
typedef struct { u16 pos, uv, col; } MeshVertexIndex;
typedef struct { s16 s, t; } MeshVertexUv;
typedef struct { u8 pad0[4]; u8 r, g, b, a; } MeshVertexColor;
typedef struct {
    u8 pad0[0x18];
    MeshVertexPos *pos;
    u8 pad1C[4];
    MeshVertexIndex *idx;
    MeshVertexUv *uv;
    MeshVertexColor *col;
    u8 pad2C[0xA];
    u16 count;
} SwirlMesh;
typedef struct { u8 pad0[0x64]; SwirlMesh *mesh; } SwirlDrawObject;
f32 math_cos(f32);
f32 math_sin(f32);
f32 sqrtf(f32);

/**
 * Swirls a mesh in place before it is drawn (the case-29 effect overlay in
 * update_effect_channel_visuals draws it in scaled layers with advancing phase angles).
 * For each indexed vertex it derives a negative radial distance from x/z,
 * pulses the green channel with a sine of that distance plus the phase,
 * fades alpha with height y, and offsets the UVs with sine/cosine waves
 * so the texture appears to twist as the phase advances.
 */
void update_swirl_mesh_colors_and_uvs(SwirlDrawObject *object, f32 phaseAngle, u8 baseAlpha)
{
    SwirlMesh *mesh = object->mesh;
    MeshVertexPos *positions;
    MeshVertexIndex *indices = mesh->idx;
    s32 vertexCount = mesh->count;
    MeshVertexColor *colors = mesh->col;
    MeshVertexUv *uvs = mesh->uv;
    u32 i;
    f32 x, y, z, radialDist, texS, texT;
    MeshVertexColor *color;
    s32 uvIndex, colorIndex;

    positions = mesh->pos;
    phaseAngle *= 0.5f;
    for (i = 0; i < vertexCount; indices++, i++) {
        x = positions[indices->pos].x;
        colorIndex = indices->col;
        uvIndex = indices->uv;
        y = positions[indices->pos].y;
        z = positions[indices->pos].z;
        radialDist = -sqrtf(x * x + z * z);
        colors[colorIndex].r = 0x14;
        color = &colors[colorIndex];
        color->g = (u32) ((math_sin((phaseAngle * 8.0f + radialDist) * 0.017453294f) * 0.5f + 0.5f) * 64.0f + 64.0f);
        colors[colorIndex].b = 0xFF;
        colors[colorIndex].a = baseAlpha - (u32) (y * baseAlpha * 0.0016750419f);
        texS = x * 0.0034999999f;
        texS += math_sin((radialDist + phaseAngle) * 0.017453294f) * 0.75f;
        texT = y * 0.0005f;
        texT += -math_cos((z * 0.5f + phaseAngle) * 0.017453294f) * 0.75f;
        uvs[uvIndex].s = texS * 1024.0f;
        uvs[uvIndex].t = texT * 1024.0f;
    }
}
