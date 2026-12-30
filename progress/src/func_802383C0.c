void func_80238548(void *);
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
extern s32 D_80069848;
extern f32 D_80069878;
extern f32 D_8006987C;
extern s32 D_80069880;
extern f32 D_8006988C;
extern f32 D_80069890;
extern f32 D_80069894;
extern f32 D_80069898;
extern s32 D_8006989C;
extern s32 gCamera;

void func_802383C0(u8 *arg0) {
    if ((*(s32 *)(*(u8 **)(arg0 + 0x64) + 0x3C) & 0x7F) == 1) {
        build_instance_lights();
        return;
    }
    if (arg0 != (u8 *)&gCamera) {
        buildRotationMatrix(arg0 + 0x18, &D_80069848);
    } else {
        func_80239864(&D_8002D330, &D_80069848);
    }
    transform_vector_by_matrix(-gLightDirX, -gLightDirY, -gLightDirZ, &D_80069880, &D_80069848);
    if (*(u16 *)(arg0 + 0x7E) & 8) {
        u8 *c = &gDirectionalLightColor;
        D_80069898 = c[0];
        D_80069894 = c[1];
        D_80069890 = c[2];
    } else {
        D_80069898 = 0.0f;
        D_80069894 = 0.0f;
        D_80069890 = 0.0f;
    }
    D_8006989C = 0;
    {
        u8 *d = &gAmbientColor;
        u8 blue;
        s32 update;
        D_8006988C = d[0];
        D_8006987C = d[1];
        blue = d[2];
        update = *(u16 *)(arg0 + 0x7E) & 4;
        D_80069878 = blue;
        if (update) {
            func_80238548(arg0);
        }
    }
}

