void build_vertex_light_list(void *);
void build_instance_lights(void);
void copy_matrix_3x4(void *, void *);
void build_euler_rotation_matrix(void *, void *);
void transform_vector_by_matrix(f32, f32, f32, void *, void *);
extern f32 gLightDirX;
extern f32 gLightDirY;
extern f32 gLightDirZ;
extern s32 D_8002D330;
extern u8 gDirectionalLightColor;
extern u8 gAmbientColor;
extern s32 gInstanceRotationMatrix;
extern f32 gVertexAmbientB;
extern f32 gVertexAmbientG;
extern s32 gVertexLightDir;
extern f32 gVertexAmbientR;
extern f32 gVertexDirLightB;
extern f32 gVertexDirLightG;
extern f32 gVertexDirLightR;
extern s32 gVertexPointLightCount;
extern s32 gCamera;

/**
 * Sets up the per-vertex lighting globals for one model instance. If the
 * instance's model type (& 0x7F) is 1 it instead rebuilds the frame light list
 * with build_instance_lights and returns. Otherwise it builds the instance
 * rotation matrix (copying the default matrix D_8002D330 when the instance is
 * the camera itself), rotates the negated global light direction by it, stores
 * the directional color when instance flag bit 3 is set (black otherwise),
 * stores the ambient color, and collects point lights around the instance when
 * flag bit 2 is set.
 */
void build_instance_vertex_lights(u8 *instance) {
    if ((*(s32 *)(*(u8 **)(instance + 0x64) + 0x3C) & 0x7F) == 1) {
        build_instance_lights();
        return;
    }
    if (instance != (u8 *)&gCamera) {
        build_euler_rotation_matrix(instance + 0x18, &gInstanceRotationMatrix);
    } else {
        copy_matrix_3x4(&D_8002D330, &gInstanceRotationMatrix);
    }
    transform_vector_by_matrix(-gLightDirX, -gLightDirY, -gLightDirZ, &gVertexLightDir, &gInstanceRotationMatrix);
    if (*(u16 *)(instance + 0x7E) & 8) {
        u8 *directionalColor = &gDirectionalLightColor;
        gVertexDirLightR = directionalColor[0];
        gVertexDirLightG = directionalColor[1];
        gVertexDirLightB = directionalColor[2];
    } else {
        gVertexDirLightR = 0.0f;
        gVertexDirLightG = 0.0f;
        gVertexDirLightB = 0.0f;
    }
    gVertexPointLightCount = 0;
    {
        u8 *ambientColor = &gAmbientColor;
        u8 ambientBlue;
        s32 wantsPointLights;
        gVertexAmbientR = ambientColor[0];
        gVertexAmbientG = ambientColor[1];
        ambientBlue = ambientColor[2];
        wantsPointLights = *(u16 *)(instance + 0x7E) & 4;
        gVertexAmbientB = ambientBlue;
        if (wantsPointLights) {
            build_vertex_light_list(instance);
        }
    }
}
