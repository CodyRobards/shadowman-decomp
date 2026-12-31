/* One parsed text entry (0x18 bytes in gTextEntries): 0xC-byte header
 * filled by sscanf in parse_text_entries, then its type record, its
 * text pointer (at +0x10), and the text length. */
typedef struct {
    u8 header[0xC];
    void *typeRecord;
    u8 *text;
    s32 textLength;
} ScriptTextEntry;
extern ScriptTextEntry gTextEntries[];

/**
 * Script-command handler (dispatched through a handler table; the table
 * expects the handler to return the next command): the word at
 * command+4 is a text-entry index, and the inline text right after the
 * 8-byte command header (command+8) becomes that entry's text field.
 * Returns command+0x108, the next command after this fixed-size slot.
 */
void *assign_script_text_to_text_entry(u8 *command) {
    gTextEntries[((s32 *)command)[1]].text = command + 8;
    return command + 0x108;
}
