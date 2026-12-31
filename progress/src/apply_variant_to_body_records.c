/**
 * Writes the variant byte into every record of the body's model: takes the model pointer at body+0x64,
 * and if the word at model+0x50 is nonzero, walks the 0x12-byte records starting at the table at
 * model+0x14 offset by the u16 at model+0x50, storing variant at each record+2 until the index passes
 * the u16 count at model+0x52. Called by refresh_body_variant with the rolled variant (or 1 to reset).
 */
void apply_variant_to_body_records(void *body, s8 variant) {
    u32 recordIndex;
    void *model;
    s8 *record;

    model = *(void **)((char *)body + 0x64);
    if (*(s32 *)((char *)model + 0x50) != 0) {
        recordIndex = 0;
        record = (s8 *)(*(char **)((char *)model + 0x14) + *(u16 *)((char *)model + 0x50) * 0x12);
        do {
            record[2] = variant;
            recordIndex += 1;
            record += 0x12;
        } while (*(u16 *)(*(char **)((char *)body + 0x64) + 0x52) >= recordIndex);
    }
}

