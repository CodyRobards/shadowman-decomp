typedef struct { u8 pad[0x60]; s32 unk60; } Obj;
s32 func_802DCA1C(Obj *, u8, u16 *, u8);

s32 func_802DC87C(Obj *obj, u16 *table_in, u8 index, u16 *arg3, u8 arg4, u16 *out, s32 mark) {
  u16 * table;
    u16 id;
    s32 limit;
    s32 r;
    s32 flag;
    u8 i;
  table = table_in;

    id = table[index];
    if (id != 1) {
        limit = 1;
        if (!(id >> 8)) {
            limit = obj->unk60;
        }
    } else {
        limit = 1;
        if (!arg4) {
            limit = obj->unk60;
        }
    }
    if ((id & 0xFF) < limit && id != 1) {
        return 3;
    }
    *out = id;
    if (mark == 1) {
        table[index] = 3;
    }
    flag = arg4;
    r = func_802DCA1C(obj, index, arg3, flag);
    if (r != 0) {
        return r;
    }
    if (id != 1) {
        if (id >= obj->unk60) {
            do {
                i = id;
                id = table[i];
                table[i] = 3;
                r = func_802DCA1C(obj, i, arg3, flag);
                if (r != 0) {
                    return r;
                }
            } while ((id >> 8) == flag && id >= obj->unk60);
            if (id >= obj->unk60 && (id >> 8) == flag) {
                table[id & 0xFF] = 3;
            }
        }
        *out = id;
    }
    return 0;
}
