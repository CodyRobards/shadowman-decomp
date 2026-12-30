extern u8 *load_archive_entry(AssetArchive *, s16);
extern s32 text_strcmp(u8 *, u8 *);
extern s32 text_delimiter_code(s32);
extern void register_text_source(u8 *, u8 *);
extern u8 gTextSourceEndTag[];

/**
 * Loads the given archive entry as tagged text and registers each entry's body in the text-source
 * table under its tag name. It scans for '<tag>' markers, stops at the end tag named by
 * gTextSourceEndTag, skips to the end of the tag line and past whitespace delimiters, and hands
 * register_text_source the tag and the body text that follows.
 */
void register_text_sources_from_asset(AssetArchive *archive, s16 entryId) {
    u8 tagName[0x50];
    u8 *cursor;
    s32 reachedEndTag;
    s32 tagLen;

    u8 *textBuffer;

    textBuffer = load_archive_entry(archive, entryId);
    if (textBuffer != 0) {
        cursor = textBuffer;
        reachedEndTag = 0;
        do {
            while (*cursor++ != '<') {
            }
            tagLen = 0;
            while (*cursor != '>' && tagLen < 0x50) {
                tagName[tagLen++] = *cursor++;
            }
            tagName[tagLen] = 0;
            if (text_strcmp(tagName, gTextSourceEndTag) == 0) {
                reachedEndTag = 1;
            } else {
                while (*cursor++ != '\n') {
                }
                while (text_delimiter_code(*cursor) != 0) {
                    cursor++;
                }
                register_text_source(tagName, cursor);
            }
        } while (reachedEndTag == 0);
    }
}
