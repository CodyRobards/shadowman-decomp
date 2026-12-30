typedef struct { u16 id; s16 x; s32 key; } Ent;
extern Ent *gHeapBlockTable;
extern u32 gHeapBlockCount;

void func_80230BF4(s32 arg0) {
    u32 i;
    for (i = 0; i < gHeapBlockCount; i++) {
        if (gHeapBlockTable[i].key == arg0) {
            u16 id = gHeapBlockTable[i].id;
            for (i = 0; i < gHeapBlockCount; i++) {
                if (gHeapBlockTable[i].id == id) {
                    gHeapBlockTable[i].id = 0xFFFF;
                    gHeapBlockTable[i].x = 0;
                }
            }
            return;
        }
    }
}

