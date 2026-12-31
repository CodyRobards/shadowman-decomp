typedef struct { s8 rgb[4]; s32 color; } ColorRecord;
extern s8 stream_read_u8(s32);
extern s32 stream_read_color24(s32);
extern s32 gLevelStream;

/**
 * Reads count 8-byte colour records from the level stream into records:
 * three raw bytes, then a packed 24-bit colour (stream_read_color24)
 * into the following word. Called by the model loaders for the model's
 * colour buffer (model +0x28, count at model +0x3A); the do-while loop
 * always runs at least once.
 */
void load_color_records(ColorRecord *records, s32 count) {
    s32 *levelStream;
    ColorRecord *record = records;
    s32 remaining = count;
    do {
        do {
            remaining -= 1;
            levelStream = &gLevelStream;
            record->rgb[0] = stream_read_u8(*levelStream);
            record->rgb[1] = stream_read_u8(*levelStream);
            record->rgb[2] = stream_read_u8(*levelStream);
            record->color = stream_read_color24(*levelStream);
            record = (ColorRecord *)((s8 *)record + 8);
        } while (0);
    } while (remaining != 0);
}
