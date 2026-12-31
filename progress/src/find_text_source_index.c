s32 text_strcmp();
struct E { int a; int b; };
extern struct E gTextSources[];

/**
 * Returns the index (0..0x4A) of the first entry in the 0x4B-entry gTextSources table whose text
 * pointer (field a of each 8-byte entry) compares equal to the given text with text_strcmp, or -1 (as
 * u32) when no entry matches.
 */
u32 find_text_source_index(s32 text) {
    u32 index;
    u32 result = -1;
    for (index = 0; index < 0x4B; index++) {
        if (result != -1) break;
        if (text_strcmp(gTextSources[index].a, text) == 0) result = index;
    }
    return result;
}

