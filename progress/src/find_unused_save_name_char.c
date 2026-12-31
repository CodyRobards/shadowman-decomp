typedef struct { char pad[0x42]; unsigned char a; char pad2[0x18]; unsigned char b; char pad3[0]; } E;
extern unsigned char gSaveMenuState[];
int encode_pak_char(int);
int convert_save_name_char(int);
/**
 * Finds an unused save-name starting letter: starting from encoded 'A', it scans the 16 save
 * entries (60-byte records in gSaveMenuState, occupied flag at +0x5B, first name char at +0x42);
 * whenever an occupied entry starts with the candidate code it advances the candidate and restarts
 * the scan. Returns the candidate converted back to ASCII.
 */
unsigned char find_unused_save_name_char(void) {
    unsigned char slotIndex = 0;
    int candidateCode = encode_pak_char(0x41);
    while (slotIndex < 16) {
        unsigned char *entry = gSaveMenuState + slotIndex * 60;
        if (entry[0x5B] != 0 && entry[0x42] == (unsigned char)candidateCode) {
            slotIndex++;
            candidateCode++;
            slotIndex = 0;
        } else {
            slotIndex++;
        }
    }
    return convert_save_name_char((unsigned char)candidateCode);
}
