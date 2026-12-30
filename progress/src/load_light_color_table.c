typedef struct { s16 radius; s8 r; s8 g; s8 b; s8 pad; } E;
s8 stream_read_u8(s32);
s16 stream_read_s16(s32);
extern u32 gLightColorCount;
extern E gLightColorTable[];

/**
 * Loads `count` light colors from the level stream into gLightColorTable:
 * each entry is a radius (s16) followed by red, green and blue bytes.
 * Called by the level loader with the count it just read from the stream;
 * create_effect later indexes this table by color number to spawn a light.
 */
void load_light_color_table(s32 stream, u32 count) {
    gLightColorCount = 0;
    if (count != 0) {
        do {
            gLightColorTable[gLightColorCount].radius = stream_read_s16(stream);
            gLightColorTable[gLightColorCount].r = stream_read_u8(stream);
            gLightColorTable[gLightColorCount].g = stream_read_u8(stream);
            gLightColorTable[gLightColorCount].b = stream_read_u8(stream);
            gLightColorCount++;
        } while (gLightColorCount < count);
    }
}
