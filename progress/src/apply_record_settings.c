/**
 * Configures a record: sets flag bit0 at +0x50, stores the float argument
 * at +0x38 (or the ROM default float at 0x217C8C when it is 0.0f), and
 * stores the three setting bytes at +0x48/+0x49/+0x4A.
 */
void apply_record_settings(S_func_802B6F5C_arg0 *record, f32 value, s8 byte48, s8 byte49, u8 byte4A) {
    record->flags50 = record->flags50 | 1;
    if (value != 0.0f) {
        record->value38 = value;
    } else {
        record->value38 = *(f32 *)0x217C8C;
    }
    record->byte48 = byte48;
    record->byte49 = byte49;
    record->byte4A = byte4A;
}
