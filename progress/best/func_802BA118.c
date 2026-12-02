typedef struct {
    s32 key;
    s32 unused;
    s32 values[4];
} LookupEntry;
extern LookupEntry D_80036E30[];
s32 func_802BA118(s32 key, u32 index)
{
    volatile LookupEntry *entry;
    s32 offset;
    s32 id;
    s32 missing;
    char *base;
    s32 temp;
    if (index >= 4)
        return -1;
    do { temp = D_80036E30[0].key; } while (0);
    missing = -1;
    if (temp != missing) {
        base = (char *)D_80036E30;
        { char *__fence_base; do { do { { char *__fence_base; do { __fence_base = base; } while (0); __fence_base = __fence_base; } } while (0); } while (0); entry = (volatile LookupEntry *)__fence_base; }
        offset = 0;
        id = entry->key;
        do {
            if (id == key)
                return *(s32 *)((base + (index * 4 + offset)) + 8);
            ++entry;
            id = entry->key;
            offset += sizeof(*entry);
        } while (id != missing);
    }
    return (-1);
}
