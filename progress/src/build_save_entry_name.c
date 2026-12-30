typedef struct {
    u32 file_size;
    u32 game_code;
    u16 company_code;
    u8 ext_name[4];
    u8 game_name[16];
} SaveEntryState802DA198;

u8 convert_save_name_char(u8);
extern u8 D_2D706C[];

/**
 * Builds the display name for a Controller Pak save slot from its header
 * (SaveEntryState). Each of the 16 game_name codes at +0xE is converted to
 * ASCII with convert_save_name_char (a zero code becomes a space); if a code
 * converts to 0xFF (unmappable), the 11-byte fallback name at D_2D706C is
 * copied over whatever was written and the name ends after its 10th byte.
 * When the extension code ext_name[0] (+0xA) is nonzero, '.' and its
 * conversion are appended. The result in outName is always NUL-terminated.
 * Called by step_save_pak_scan for each occupied Pak slot.
 */
void build_save_entry_name(SaveEntryState802DA198 *state, u8 *outName) {
    u8 *out;
    u8 *outStart;
    u8 *src;
    s32 index;

    out = outName;
    outStart = out;
    src = state->game_name;
    index = 0;
    for (;;) {
        if (*src == 0) {
            *out = 0x20;
            src++;
        } else {
            *out = convert_save_name_char(*src++);
        }
        if (*out++ == 0xFF) {
            __builtin_memcpy(outStart, D_2D706C, 11);
            out = outStart + 0xA;
            break;
        }
        index++;
        if (index >= 16) {
            break;
        }
    }
    if (state->ext_name[0] != 0) {
        *out = 0x2E;
        out++;
        *out = convert_save_name_char(state->ext_name[0]);
        out++;
    }
    *out = 0;
}
