typedef struct { f32 x, y, z; } Vec;
typedef struct { s16 x, y, z; } SVec;
typedef struct { u8 r, g, b, a; } Color;
typedef struct { f32 m[3][3]; Vec t; } Mtx43;
typedef struct { u8 pad00[0xC]; SVec center; } Model;
typedef struct { u8 pad00[0x34]; Mtx43 m; Model *model; u8 pad68[0x16]; u16 flags; } Instance;
typedef struct { u8 r, g, b, pad3, r2, g2, b2, pad7; s8 x, y, z, padB; u8 padC[4]; } Light;
typedef struct { u8 r, g, b, pad3, r2, g2, b2, pad7; } Ambient;
typedef struct { Ambient ambient; Light lights[6]; } Lights;
typedef struct { s16 id; s16 unk2; Vec pos; f32 unk10; f32 range; f32 unk18; u8 r, g, b, a; u8 pad20[0x3C]; } PointLight;
extern Lights *gLightBuffer;
extern s32 gLightCount;
extern Color gAmbientColor, gDirectionalLightColor;
extern f32 gLightDirX, gLightDirY, gLightDirZ;
extern PointLight *gEntityPool;
extern u32 gEntityPoolCount;
void *alloc_buffer(s32);

/**
 * Rebuilds the frame's dynamic light list for one instance.
 *
 * Resets gLightCount and allocates the Lights buffer, copying the global
 * ambient color into it. When instance flag 8 is set it appends the global
 * directional light; when flag 4 is set it transforms the model's center to
 * world space and appends every point light in gEntityPool whose range covers
 * that position, fading color by distance and pointing the light direction at
 * the instance, until six lights are in use.
 */
void build_instance_lights(Instance *obj)
{
    Vec delta, pos;
    Lights *buf;
    Light *light;
    PointLight *pt;
    u32 i;

    gLightCount = 0;
    buf = gLightBuffer = alloc_buffer(0x68);
    if (buf == NULL) return;
    gLightBuffer->ambient.r = gLightBuffer->ambient.r2 = gAmbientColor.r;
    gLightBuffer->ambient.g = gLightBuffer->ambient.g2 = gAmbientColor.g;
    gLightBuffer->ambient.b = gLightBuffer->ambient.b2 = gAmbientColor.b;
    light = buf->lights;
    if (obj->flags & 8) {
        light->r = light->r2 = gDirectionalLightColor.r;
        light->g = light->g2 = gDirectionalLightColor.g;
        light->b = light->b2 = gDirectionalLightColor.b;
        light->x = -gLightDirX * 127.0f;
        light->y = -gLightDirY * 127.0f;
        light->z = -gLightDirZ * 127.0f;
        light++;
        gLightCount++;
    }
    if (obj->flags & 4) {
        SVec *center = &obj->model->center;
        Mtx43 *mtx = &obj->m;
        f32 vx, vy, vz;
{f32 x,z;
vx = center->x; vy = center->y; vz = center->z;
x = vx * mtx->m[0][0] + vy * mtx->m[0][1] + vz * mtx->m[0][2] + mtx->t.x;
pos.y = vx * mtx->m[1][0] + vy * mtx->m[1][1] + vz * mtx->m[1][2] + mtx->t.y;
z = vx * mtx->m[2][0] + vy * mtx->m[2][1] + vz * mtx->m[2][2] + mtx->t.z;
pos.x = x; pos.z = z;}
        pt = gEntityPool;
        for (i = 0; i < gEntityPoolCount; i++, pt++) {
            f32 dist, fade;
            if (pt->id == -1) continue;
            delta.x = pos.x - pt->pos.x;
            delta.y = pos.y - pt->pos.y;
            delta.z = pos.z - pt->pos.z;
            dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            if (dist < pt->range) {
                fade = 1.0f - dist / pt->range;
                light->r = light->r2 = (u32)(pt->r * fade);
                light->g = light->g2 = (u32)(pt->g * fade);
                light->b = light->b2 = (u32)(pt->b * fade);
                if (dist != 0.0f) dist = 16129.0f / dist;
                else dist = 127.0f;
                light->x = delta.x * dist;
                light->y = delta.y * dist;
                light->z = delta.z * dist;
                light++;
                gLightCount++;
                if (gLightCount >= 6) break;
            }
        }
    }
}
