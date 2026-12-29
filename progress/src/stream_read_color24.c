extern s32 stream_read_u8(s32);
s32 stream_read_color24(s32 arg0)
{
    s32 x;
    s32 t;

    x |= 0xFF;
    t = stream_read_u8(arg0);
    x &= 0xFFFFFF;
    x |= t << 24;
    t = stream_read_u8(arg0);
    x &= 0xFF00FFFF;
    x |= (t & 0xFF) << 16;
    t = stream_read_u8(arg0);
    x &= 0xFFFF00FF;
    return x | ((t & 0xFF) << 8);
}
