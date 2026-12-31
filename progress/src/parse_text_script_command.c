/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK parse_text_entries(s32);                         /* extern */

/* One 8-byte script command record: the word at +0 selects the command
 * (not read here, the dispatcher already used it), and the word at +4 is
 * this command's first operand. Neighbouring handlers (for example
 * execute_camera_script_command) take the same record and return the next one. */
typedef struct {
    s32 command;
    s32 textSourceIndex;
} TextScriptCommand;

/**
 * Script-command handler that parses the text blob named by the command's
 * textSourceIndex (+4) into the text entries, then returns the next
 * command record (+8 bytes).
 */
TextScriptCommand *parse_text_script_command(TextScriptCommand *cmd) {
    parse_text_entries(cmd->textSourceIndex);
    return cmd + 1;
}
