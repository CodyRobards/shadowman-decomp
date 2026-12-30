s32 *memBlockAllocZeroed();
s32 setMem();
void *find_object_by_id();
extern s32 *gExtraObjectListIds;
extern s32 gHighestModelEntryIndex;
extern s32 gObjectList;

s32 *build_extra_object_id_table(void) {
char *out;

    char *base;
    int __repair_literal;
    s32 n;
    s32 j;
    s32 k;
    s32 cnt;
    s32 found;
    void *rec;
    void *tbl;
    s32 off;

    if (gExtraObjectListIds == NULL) {
        n = gHighestModelEntryIndex + 1;
        {
            s32 zero = 0;
            base = (char *)memBlockAllocZeroed(n << 5, 2, zero);
            k = zero;
        }
        gExtraObjectListIds = (s32 *)base;
        if (n > 0) {
            do {
                rec = find_object_by_id(gObjectList, k);
                if (rec == NULL) goto next_record;
                {
                    tbl = *(void **)((char *)rec + 0x6C);
                    setMem(base, -1, 0x20);
                    if (tbl != NULL) {
                        cnt = 0;
                        j = 0;
__repair_literal = 0;

                        if (*(s16 *)((char *)tbl + 0x22) > __repair_literal) {
                            off = 0;
                            out = base;
                            do {
                                s16 *e = (s16 *)(off + *(s32 *)((char *)tbl + 0xC));
                                if (e[0] == 0) {
                                    s32 f;
                                    s32 q;
                                    f = q = 0;
                                    if (cnt > 0) {
                                        s32 value = e[1];
                                        char *p = base;
                                        do {
                                            if (*(s32 *)p == value) {
                                                f = 1;
                                            }
                                            q += 1;
                                            p += 4;
                                        } while (q < cnt);
                                    }
                                    if (f == 0) {
                                        s16 v = *(s16 *)(off + *(s32 *)((char *)tbl + 0xC) + 2);
                                        if (v < n) {
                                            *(s32 *)out = v;
                                            out += 4;
                                            cnt += 1;
                                        }
                                    }
                                }
                                off += 0x1C;
                                j += 1;
                            } while (j < *(s16 *)((char *)tbl + 0x22));
                        }
                    }
                }
next_record:
                k += 1;
                base += 0x20;
            } while (k < n);
        }
    }
    return gExtraObjectListIds;
}

