extern void *D_80072BA0;
s32 func_80109318(int, s32, s32);
void func_80246720(void *arg0, s32 arg1) {
  s32 sentinel_neg0 = -1;
  s32 sentinel_neg1 = -1;
    s32 i; s16 *row; s32 *tbl; s16 *ent; s16 cnt; u8 pad[8];
    if (0) pad[0] = 0;
    i = 0;
    do { row = arg0; } while (0);
    loop_0: {
        if (row[0] != sentinel_neg1) {
            tbl = *(s32 **)((u8 *)arg0 + 0x30 + row[0] * 0x38);
            if (tbl != NULL) {
                ent = (s16 *)(*(u8 **)((u8 *)tbl + 4) + row[0x38/2] * 0xC);
                if (row[0x38/2] < *(s16 *)tbl && row[0x12/2] >= ent[0]) {
                    do { do { D_80072BA0 = ent;
                    if (ent[1] != sentinel_neg0) func_80109318(ent[1], arg1 + 0x24, 0); } while (0);
                    if (*(void **)((u8 *)ent + 4) != NULL) ((void (*)(void))*(void **)((u8 *)ent + 4))(); } while (0);
                    row[0x38/2]++;
                }
            }
        }
        i++;
        row++;
    } if (i < 3) { goto loop_0; }
}
