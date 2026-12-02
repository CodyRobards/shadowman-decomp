s32 func_80237428(void);
extern s32 D_80069738;
extern s32 D_800698A0;
extern void *D_8007BAF4;
extern void *D_8007BD64;

typedef struct { unsigned char pad[48]; int value; } __repair_field_30;
void func_80237884(void) {
    void *s0;
    void *s1;
    void *v1;
    s32 idx;
s32 __repair_result_idx;
    f32 f;
f32 __repair_f_2;
f32 __repair_f_1;

    D_80069738 += 1;
    s0 = D_8007BD64;
    if (s0 != NULL) {
        f = *(f32 *)0x202444;
        while (s0 != NULL) {
            s1 = *(void **)((char *)s0 + 0);
            if (*(u8 *)((char *)s0 + 0x50) & 1) {
                v1 = *(void **)((char *)s0 + 0x18);
                if (v1 == NULL) {
                    __repair_result_idx = func_80237428();
                    if (__repair_result_idx != -1) {
                        v1 = (void *)(D_800698A0 + __repair_result_idx * 0x5C);
                        *(void **)((char *)s0 + 0x18) = v1;
                        *(f32 *)((char *)v1 + 0x20) = f;
                        *(f32 *)((char *)v1 + 0x24) = f;
                        *(f32 *)((char *)v1 + 0x28) = f;
                    }
                }
                if (v1 != NULL) {
                    ((__repair_field_30 *)v1)->value = D_80069738;
                    *(f32 *)((char *)v1 + 0x18) = *(f32 *)0x202448;
                    *(s16 *)((char *)v1 + 0) = 6;
                    *(f32 *)((char *)v1 + 4) = *(f32 *)((char *)s0 + 0x54);
                    *(f32 *)((char *)v1 + 8) = *(f32 *)((char *)s0 + 0x58);
                    *(f32 *)((char *)v1 + 0xC) = *(f32 *)((char *)s0 + 0x5C);
                    __repair_f_1 = *(f32 *)((char *)s0 + 0x38);
                    *(f32 *)((char *)v1 + 0x10) = __repair_f_1;
                    *(f32 *)((char *)v1 + 0x14) = __repair_f_1 * __repair_f_1;
                    *(u8 *)((char *)v1 + 0x1C) = *(u8 *)((char *)s0 + 0x48);
                    *(u8 *)((char *)v1 + 0x1D) = *(u8 *)((char *)s0 + 0x49);
                    *(u8 *)((char *)v1 + 0x1E) = *(u8 *)((char *)s0 + 0x4A);
                }
            }
            s0 = s1;
        }
    }
    s0 = D_8007BAF4;
    if (s0 != NULL) {
        f = *(f32 *)0x20244C;
        while (s0 != NULL) {
            s1 = *(void **)((char *)s0 + 0x3C);
            if (*(u8 *)((char *)s0 + 0x72) & 4) {
                v1 = *(void **)((char *)s0 + 0x64);
                if (v1 == NULL) {
                    idx = func_80237428();
                    if (idx != -1) {
                        v1 = (void *)(D_800698A0 + idx * 0x5C);
                        *(void **)((char *)s0 + 0x64) = v1;
                        *(f32 *)((char *)v1 + 0x20) = f;
                        *(f32 *)((char *)v1 + 0x24) = f;
                        *(f32 *)((char *)v1 + 0x28) = f;
                    }
                }
                if (v1 != NULL) {
                    ((__repair_field_30 *)v1)->value = D_80069738;
                    *(f32 *)((char *)v1 + 0x18) = *(f32 *)0x202450;
                    *(s16 *)((char *)v1 + 0) = 6;
                    *(f32 *)((char *)v1 + 4) = *(f32 *)((char *)s0 + 0);
                    *(f32 *)((char *)v1 + 8) = *(f32 *)((char *)s0 + 4);
                    *(f32 *)((char *)v1 + 0xC) = *(f32 *)((char *)s0 + 8);
                    __repair_f_2 = *(f32 *)((char *)s0 + 0x60);
                    *(f32 *)((char *)v1 + 0x10) = __repair_f_2;
                    *(f32 *)((char *)v1 + 0x14) = __repair_f_2 * __repair_f_2;
                    *(u8 *)((char *)v1 + 0x1C) = *(u8 *)((char *)s0 + 0x68);
                    *(u8 *)((char *)v1 + 0x1D) = *(u8 *)((char *)s0 + 0x69);
                    *(u8 *)((char *)v1 + 0x1E) = *(u8 *)((char *)s0 + 0x6A);
                }
            }
            s0 = s1;
        }
    }
}
