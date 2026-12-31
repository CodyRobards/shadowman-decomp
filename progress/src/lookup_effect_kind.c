typedef struct { s32 key; s32 val; s32 pad[4]; } E802BA1A0;
extern E802BA1A0 gActorIndexLookupTable[];
s32 lookup_effect_kind(s32 arg0) {
    s32 i;
    for (i = 0; gActorIndexLookupTable[i].key != -1; i++) {
        if (gActorIndexLookupTable[i].key == arg0) {
            return gActorIndexLookupTable[i].val;
        }
    }
    return -1;
}
