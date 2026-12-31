extern s32 stream_read_u8(s32);
/**
 * Reads a packed 24-bit colour from a level stream: reads three bytes with stream_read_u8 and packs
 * the first into bits 24-31, the second into bits 16-23 and the third into bits 8-15, with the low
 * byte set to 0xFF. Used by load_color_records and the effect/lighting record loaders to fill the
 * colour word after each record's raw rgb bytes.
 */
s32 stream_read_color24(s32 stream)
{
    s32 color;
    s32 byteValue;

    color |= 0xFF;
    byteValue = stream_read_u8(stream);
    color &= 0xFFFFFF;
    color |= byteValue << 24;
    byteValue = stream_read_u8(stream);
    color &= 0xFF00FFFF;
    color |= (byteValue & 0xFF) << 16;
    byteValue = stream_read_u8(stream);
    color &= 0xFFFF00FF;
    return color | ((byteValue & 0xFF) << 8);
}
