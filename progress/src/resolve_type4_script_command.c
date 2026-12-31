struct P { int a; int b; };
struct Q { int x; int i; int j; int y; int z; };
extern int D_80045EE0[];
extern struct P *D_80045F30[];
extern int D_8007DA70[];

/**
 * Resolves one type-4 level-script command during load_level_script_asset's pre-walk: using the
 * command's index field (+4) it picks a row of (value,next) entry pairs, takes the pair at the
 * command's cursor (+8), advances the cursor to that pair's next field, and sets the command's result
 * field (+0x10) to the pair's value when it differs from D_80045EE0[index] (also remembering the value
 * in D_8007DA70[index] when that is 0 or already equal), otherwise to D_80045EE0[index].
 */
void resolve_type4_script_command(struct Q *command) {
    int tableIndex = command->i;
    struct P *entryRow = D_80045F30[tableIndex];
    struct P *entry = (struct P *)((s32)command->j * 8 + (s32)entryRow);
    command->j = entry->b;
    if (D_80045EE0[tableIndex] != entry->a) {
        command->z = entry->a;
        if (D_8007DA70[tableIndex] == 0 || D_8007DA70[tableIndex] == entry->a) {
            do { do { do { D_8007DA70[tableIndex] = entry->a; } while (0); } while (0); } while (0);
        }
    } else {
        command->z = D_80045EE0[tableIndex];
    }
    return;
    if (D_8007DA70[tableIndex] == 0 || D_8007DA70[tableIndex] == entry->a) {
        do { D_8007DA70[tableIndex] = entry->a; } while (0);
    }
}
