/**
 * Maps a texture dimension (2,4,8,16,32,64,128) to its log2 value 1..7, defaulting to 6, for
 * load_texture_bank's wlog/hlog bitfields.
 */
s32 texture_size_to_log2(s32 size) {
    switch (size) {
    case 0x2:
        return 1;
    case 0x4:
        return 2;
    case 0x8:
        return 3;
    case 0x10:
        return 4;
    case 0x20:
        return 5;
    case 0x40:
        return 6;
    case 0x80:
        return 7;
    }
    return 6;
}

