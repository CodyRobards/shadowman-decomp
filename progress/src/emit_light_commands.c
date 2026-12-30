typedef struct { u32 w0; u32 w1; } GfxCommand;
typedef union { struct { u8 color[3]; char pad1; u8 colorCopy[3]; char pad2; s8 direction[3]; char pad3; } data; long long int force[2]; } DirectionalLight;
typedef union { struct { u8 color[3]; char pad1; u8 colorCopy[3]; char pad2; } data; long long int force[1]; } AmbientLight;
typedef struct { AmbientLight ambient; DirectionalLight directional[1]; } SceneLights;
extern SceneLights *gLightBuffer;
extern s32 gLightCount;

#define LIGHTCMD(pkt, adrs, n) { GfxCommand *_g = (GfxCommand *)(pkt); _g->w0 = ((u32)0xDC << 24) | (((16 - 1) / 8) << 19) | (((((n) * 24 + 24) / 8) & 0xFF) << 8) | 10; _g->w1 = (u32)(adrs); }

/* Emits the light commands for a model display list, called by
 * build_and_enqueue_model_display_list when the model's light flag is set
 * and lights exist. Returns NULL when there is no light buffer. Otherwise
 * it writes a header command sized gLightCount*24, then for each of the
 * gLightCount directional lights it negates the direction's z, rotates the
 * direction by the upper 3x3 of the combined matrix, stores it back, and
 * emits a 0xDC command pointing at that light's 24-byte record; a final
 * 0xDC command points at the ambient record. Returns the next free slot. */
GfxCommand *emit_light_commands(GfxCommand *displayList, f32 matrix[4][4]) {
    s32 lightIndex;
    f32 direction[3];

    if (gLightBuffer == NULL) {
        return NULL;
    }
    {
        GfxCommand *_g = (GfxCommand *)(displayList++);
        _g->w0 = 0xDB020000;
        _g->w1 = gLightCount * 24;
    }
    for (lightIndex = 0; lightIndex < gLightCount; lightIndex++) {
        direction[0] = gLightBuffer->directional[lightIndex].data.direction[0];
        direction[1] = gLightBuffer->directional[lightIndex].data.direction[1];
        direction[2] = -gLightBuffer->directional[lightIndex].data.direction[2];
        gLightBuffer->directional[lightIndex].data.direction[0] = direction[0] * matrix[0][0] + direction[1] * matrix[0][1] + direction[2] * matrix[0][2];
        gLightBuffer->directional[lightIndex].data.direction[1] = direction[0] * matrix[1][0] + direction[1] * matrix[1][1] + direction[2] * matrix[1][2];
        gLightBuffer->directional[lightIndex].data.direction[2] = direction[0] * matrix[2][0] + direction[1] * matrix[2][1] + direction[2] * matrix[2][2];
        LIGHTCMD(displayList++, &gLightBuffer->directional[lightIndex], lightIndex + 1);
    }
    LIGHTCMD(displayList++, &gLightBuffer->ambient, lightIndex + 1);
    return displayList;
}
