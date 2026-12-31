extern char gSoundTable[];
void set_sound_table_id_remap2(s32 arg0, s32 arg1)
{
    char *base;
    if (((u16)arg0) < 0x1FF) {
        base = gSoundTable;
        *(s32 *)(base + ((s16)arg0) * 12 + 8) = arg1;
    }
}

