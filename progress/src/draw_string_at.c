s32 draw_font_glyph(u8 *, s16, s16, s32, s32, s32, s32, s32);

void draw_string_at(u8 *arg0, u8 *arg1, u16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    u16 sp20;
    s16 var_s0;
    u8 temp_v0;

    sp20 = arg2;
    var_s0 = 0;
    if (*arg1 != 0) {
        do {
            temp_v0 = arg1[var_s0++];
            if (temp_v0 == 0xA) {
                arg2 = sp20;
                arg3 += *arg0 & 0x7F;
            } else {
                temp_v0 = (temp_v0 - 0x20);
                arg2 += draw_font_glyph(arg0, (s16) arg2, arg3, temp_v0, arg4 & 0xFF, arg5 & 0xFF, arg6 & 0xFF, arg7 & 0xFF);
            }
        } while (arg1[var_s0] != 0);
    }
}

