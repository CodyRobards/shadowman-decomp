extern u32 D_8001FE00;
extern u32 D_8001FE08;
extern u8 D_8004E120[];
extern u8 D_8004E630[];
void alUnlink(void *);
void alLink(void *, void *);
void func_80116D80(void *, s32 *, s32);

void func_8010B354(void) {
    s32 sp10;
    u32 var_s0;
    void *temp_s1;
    void *var_s0_2;
    void **base;
    void **base0;

    var_s0 = 0;
    sp10 = 0;
    if (D_8001FE08 != 0) {
        do {
            func_80116D80(D_8004E630, &sp10, 1);
            var_s0 += 1;
        } while (var_s0 < D_8001FE08);
    }
    base0 = (void **)D_8004E120;
    var_s0_2 = base0[1];
    base = base0;
    if (var_s0_2 != NULL) {
        do {
            temp_s1 = *(void **)var_s0_2;
            if ((u32)(*(s32 *)((u8 *)var_s0_2 + 0xC) + 1) < D_8001FE00) {
                if (base[1] == var_s0_2) {
                    base[1] = temp_s1;
                }
                alUnlink(var_s0_2);
                if (base[2] == NULL) {
                    base[2] = var_s0_2;
                    *(void **)var_s0_2 = NULL;
                    *(s32 *)((u8 *)var_s0_2 + 4) = 0;
                    goto block_13;
                }
                alLink(var_s0_2, base[2]);
                var_s0_2 = temp_s1;
            } else {
block_13:
                var_s0_2 = temp_s1;
            }
        } while (var_s0_2 != NULL);
    }
    D_8001FE08 = 0;
    D_8001FE00 += 1;
}
