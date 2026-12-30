typedef struct { f32 x, y, z; } Vec;
typedef struct { s16 x, y, z; } SVec;
typedef struct { s16 id; Vec pos; f32 radius; f32 radiusSq; f32 intensity; u8 r, g, b; u8 pad[0x5C - 0x1F]; } Light;
typedef struct { Vec dir; f32 r, g, b, intensity; } LightOut;
typedef struct { u8 pad0[0xC]; SVec center; } Model;
typedef struct { u8 pad0[0x34]; f32 mtx[12]; Model *model; } Obj;
f32 sqrtf(f32);
void transform_vec3(Vec *, LightOut *, u8 *);
extern u32 gEntityPoolCount;
extern LightOut gVertexPointLights[];
extern u8 gInstanceRotationMatrix[];
extern s32 gVertexPointLightCount;
extern Light *gEntityPool;

static inline void transform(Vec *result, SVec *in, f32 *m) {
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    f32 ox, oy, oz;
    ox = x * m[0] + y * m[1] + z * m[2] + m[9];
    oy = x * m[3] + y * m[4] + z * m[5] + m[10];
    result->y = oy;
    oz = x * m[6] + y * m[7] + z * m[8] + m[11];
    result->x = ox;
    result->z = oz;
}

/**
 * Collects the point lights that can light this instance for per-vertex
 * lighting. Transforms the model center into world space, then for each
 * pool light within range appends a gVertexPointLights entry (up to 8)
 * with the direction to the instance rotated by gInstanceRotationMatrix
 * and its color scaled by squared distance falloff. Called by
 * build_instance_vertex_lights when the instance's light-update flag is set; the list
 * is consumed per-vertex afterwards.
 */
void build_vertex_light_list(Obj *obj) {
    Vec toInstance;
    Vec worldPos;
    LightOut *outLight;
    Light *light;
    u32 i;
    f32 distance;
    f32 invDistance;
    f32 falloff;

    transform(&worldPos, &obj->model->center, obj->mtx);
    outLight = gVertexPointLights;
    light = gEntityPool;
    for (i = 0; i < gEntityPoolCount; i++) {
        if (gVertexPointLightCount < 8) {
            if (light->id != -1) {
                toInstance.x = worldPos.x - light->pos.x;
                toInstance.y = worldPos.y - light->pos.y;
                toInstance.z = worldPos.z - light->pos.z;
                distance = toInstance.x * toInstance.x + toInstance.y * toInstance.y + toInstance.z * toInstance.z;
                if (distance < light->radiusSq) {
                    distance = sqrtf(distance);
                    if (distance == 0.0f) {
                        distance = 1.0f;
                    }
                    invDistance = 1.0f / distance;
                    toInstance.x *= invDistance;
                    toInstance.y *= invDistance;
                    toInstance.z *= invDistance;
                    transform_vec3(&toInstance, outLight, gInstanceRotationMatrix);
                    falloff = 1.0f - distance / light->radius;
                    outLight->r = light->r;
                    outLight->g = light->g;
                    outLight->b = light->b;
                    outLight->intensity = falloff * falloff * light->intensity;
                    gVertexPointLightCount++;
                    outLight++;
                }
            }
            light++;
        }
    }
}
