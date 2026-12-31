extern struct { s32 field00; s32 *commandLimit; u8 pad08[0x368]; s32 commandIndex; } gScriptQueueState;

/**
 * Script command handler (dispatched through gScriptCommandHandlers by
 * tick_script_commands): copies the command limit (*commandLimit, the
 * pointer at gScriptQueueState+4) into commandIndex (+0x370), so the
 * queue loop ends after its post-handler increment. Consumes one word
 * and returns the next script command (scriptCursor + 4).
 */
s32 script_jump_to_command_limit(s32 scriptCursor) {
    gScriptQueueState.commandIndex = *gScriptQueueState.commandLimit;
    return scriptCursor + 4;
}
