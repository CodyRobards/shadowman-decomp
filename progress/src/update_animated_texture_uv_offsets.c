typedef struct {
    s16 angle;
    f32 phaseX;
    f32 phaseY;
    u8 mode[4];
} State_421A4;
typedef struct {
    u8 pad0[4];
    u8 ampX;
    u8 ampY;
} Param_421A4;
f32 math_sin(f32);
extern State_421A4 gPaletteAnimState;
extern s32 gFrameTicks;
extern s16 gTextureUvOffsetS, gTextureUvOffsetT;
extern f32 gFrameDelta;

/**
 * Computes the animated UV offsets (gTextureUvOffsetS/T) for one texture slot, for
 * emit_mesh_display_list to add to its vertices' UVs. In mode 0 the offsets are sine of the shared
 * phases scaled by the texture's width/height bytes (ampX/ampY, <<6); in mode 1 the s offset is zero
 * and t grows linearly with the shared angle. It then advances the shared angle by the frame tick
 * count (wrapping at 0x1000) and advances both sine phases by the frame delta.
 */
void update_animated_texture_uv_offsets(u8 textureIndex, Param_421A4 *texture) {
    switch (gPaletteAnimState.mode[textureIndex]) {
    case 0:
        gTextureUvOffsetS = math_sin(gPaletteAnimState.phaseX) * (texture->ampX << 6);
        gTextureUvOffsetT = math_sin(gPaletteAnimState.phaseY) * (texture->ampY << 6);
        break;
    case 1:
        gTextureUvOffsetS = 0;
        gTextureUvOffsetT = gPaletteAnimState.angle * *(f32 *)0x2027B8 * texture->ampY;
        break;
    }
    gPaletteAnimState.angle -= gFrameTicks * 8;
    if (gPaletteAnimState.angle < 0) {
        gPaletteAnimState.angle += 0x1000;
    }
    gPaletteAnimState.phaseX += gFrameDelta * *(f32 *)0x2027BC;
    gPaletteAnimState.phaseY += gFrameDelta * *(f32 *)0x2027C0;
}
