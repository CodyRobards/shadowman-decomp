extern char D_80061A20[];
extern u32 D_80069720;

void func_80236B64(char *arg0) {
  char *__repair_entry_obj;
    char *e;
    s32 n;
    f32 w;
    char *obj;
    s32 r;
    s32 g;
    s32 b;
    char *rec;

    e = *(char **)(arg0 + 0x34);
    n = *(u16 *)(arg0 + 2);
    if (e == NULL) return;
    if (n == 0) return;
    n -= 1;
    while (n != -1) {
        w = *(f32 *)e * *(f32 *)(arg0 + 0x18);
        do { if (D_80069720 < 0xFA0U) {
            __repair_entry_obj = obj;
            obj = *(char **)(e + 4);
            do { if (*(u8 *)(obj + 3) == 0) {
                rec = D_80061A20 + D_80069720 * 8;
                *(char **)rec = obj;
                *(s32 *)(rec + 4) = *(s32 *)(obj + 4);
                D_80069720 += 1;
                *(u8 *)(obj + 3) = 1;
            } } while (0);
            obj = *(char **)(e + 4);
            r = (s32)(w * (f32)*(u8 *)(arg0 + 0x1C)) + *(s32 *)(obj + 4);
            do { b = (s32)(w * (f32)*(u8 *)(arg0 + 0x1E)) + *(u8 *)(__repair_entry_obj + 6); } while (0);
            g = (s32)(w * (f32)*(u8 *)(arg0 + 0x1D)) + *(u8 *)(obj + 5);
            if (r < 0) r = 0; else if (r >= 0x100) r = 0xFF;
            if (g < 0) g = 0; else if (g >= 0x100) g = 0xFF;
            if (b < 0) b = 0; else if (b >= 0x100) b = 0xFF;
            *(s32 *)(obj + 4) = r;
            *(u8 *)(obj + 5) = (u8)g;
            *(u8 *)(obj + 6) = (u8)b;
        } } while (0);
        e += 8;
        n -= 1;
    }
}
