void collect_vertex_point_lights(void *);
void build_instance_lights(void);
void func_80239864(void *, void *);
void buildRotationMatrix(void *, void *);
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

void build_instance_vertex_lights(u8 *arg0) {
    if ((*(s32 *)(*(u8 **)(arg0 + 0x64) + 0x3C) & 0x7F) == 1) {
        build_instance_lights();
        return;
    }
    if (arg0 != (u8 *)&gCamera) {
        buildRotationMatrix(arg0 + 0x18, &gInstanceRotationMatrix);
    } else {
        func_80239864(&D_8002D330, &gInstanceRotationMatrix);
    }
    transform_vector_by_matrix(-gLightDirX, -gLightDirY, -gLightDirZ, &gVertexLightDir, &gInstanceRotationMatrix);
    if (*(u16 *)(arg0 + 0x7E) & 8) {
        u8 *c = &gDirectionalLightColor;
        gVertexDirLightR = c[0];
        gVertexDirLightG = c[1];
        gVertexDirLightB = c[2];
    } else {
        gVertexDirLightR = 0.0f;
        gVertexDirLightG = 0.0f;
        gVertexDirLightB = 0.0f;
    }
    gVertexPointLightCount = 0;
    {
        u8 *d = &gAmbientColor;
        u8 blue;
        s32 update;
        gVertexAmbientR = d[0];
        gVertexAmbientG = d[1];
        blue = d[2];
        update = *(u16 *)(arg0 + 0x7E) & 4;
        gVertexAmbientB = blue;
        if (update) {
            collect_vertex_point_lights(arg0);
        }
    }
}

