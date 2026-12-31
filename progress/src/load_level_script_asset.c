extern void empty_pre_archive_load_hook(void*,s16);
extern s32 asset_length();
extern s32 alloc_zeroed_memory(s32);
extern void unpack_archive_entry_sync(s16,s32,s32,s32);
extern void reset_text_line_queue(void);
extern void resolve_type4_script_command(void*);
extern void setup_camera_object_and_textures(u8);
typedef struct { s32 size; s32 handler; } ScriptCommandEntry;
typedef struct { s32 *head; s32 *count; } ScriptQueueHead;
extern ScriptCommandEntry gScriptCommandHandlers[];
extern s32 gPendingScriptCommand, gPendingScriptCommandIndex, gEntryUnpackReplyQueue;
extern ScriptQueueHead gScriptQueueState;
/**
 * Loads one level script asset from an archive and publishes it as the
 * script command queue. Returns 0 when assetId is -1 (no asset). Otherwise
 * it calls the empty hook at empty_pre_archive_load_hook, allocates a zeroed buffer of
 * the asset's length, and asks the loader (unpack_archive_entry_sync, a send/wait
 * wrapper over queue_archive_entry_unpack_request) to fill it, using the 24-byte block
 * gEntryUnpackReplyQueue as the completion target. The buffer header is four words:
 * word 1 is the pending command index, word 2 the byte offset of the
 * pending command from the first command (buffer + 4 words), and word 3
 * the command count; word 0 is not read here. The queue state is pointed
 * at the buffer (head) and at its count word, the text line queue is
 * reset, and the commands are pre-walked: type 4 goes through
 * resolve_type4_script_command, types 7/36/44/45/50 set up a camera object with the byte
 * at command offset 7, and each step advances by the command-size stride
 * from gScriptCommandHandlers[type]. Returns 1 on success.
 */
s32 load_level_script_asset(void *archive, s16 assetId) {
    s32 index, commandType;
    s32 *scriptBuffer;
    u8 *command;
    if (assetId == -1) return 0;
    empty_pre_archive_load_hook(archive, assetId);
    scriptBuffer = (s32 *)alloc_zeroed_memory(asset_length(archive, assetId));
    unpack_archive_entry_sync(assetId, (s32)scriptBuffer, (s32)archive, (s32)&gEntryUnpackReplyQueue);
    command = (u8 *)(scriptBuffer + 4);
    reset_text_line_queue();
    index = 0;
    gScriptQueueState.head = scriptBuffer;
    gScriptQueueState.count = scriptBuffer + 3;
    gPendingScriptCommandIndex = scriptBuffer[1];
    gPendingScriptCommand = scriptBuffer[2] + (s32)command;
    if (scriptBuffer[3] > 0) do {
        commandType = *(s32 *)command;
        switch (commandType) {
        case 4:
            resolve_type4_script_command(command);
            break;
        case 7:
        case 36:
        case 44:
        case 45:
        case 50:
            setup_camera_object_and_textures(command[7]);
            break;
        }
        index++;
        command += gScriptCommandHandlers[commandType].size;
    } while (index < *gScriptQueueState.count);
    return 1;
}
