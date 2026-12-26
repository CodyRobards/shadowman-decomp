#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
extern char D_8004B420[];

s32 func_801074D8(void) {
    u8 *__base_D_800639B0;
char *__repair_addr;

    s32 temp_a2;
    s32 var_v0;
    u16 temp_v0;
    u16 temp_v1;
    u8 temp_v0_2;
    u8 temp_v0_3;
    void *temp_v1_2;

    __base_D_800639B0 = D_8004B420;
    temp_v1 = (((Rec_func_80117538_D_800639B0 *) __base_D_800639B0)->m1C74);
    temp_v0 = temp_v1 + 1;
    (((Rec_func_80117538_D_800639B0 *) __base_D_800639B0)->m1C74) = temp_v0;
    if ((s16) temp_v0 >= 0x1F) {
        (((Rec_func_80117538_D_800639B0 *) __base_D_800639B0)->m1C74) = 1U;
    }
    var_v0 = temp_v1 << 0x10;
    temp_a2 = var_v0 >> 0x10;
    temp_v1_2 = (temp_a2 * 4) + __base_D_800639B0;
    temp_v0_2 = (((Rec_func_80117538_temp_v1_2 *) temp_v1_2)->m17CA);
    if (temp_v0_2 != 0xFF) {
__repair_addr = (char *)(((temp_v0_2 * 0x10) + __base_D_800639B0));

        M2C_FIELD(__repair_addr, u8 *, 0x933) = 0xFF;
        (((Rec_func_80117538_temp_v1_2 *) temp_v1_2)->m17CA) = 0xFFU;
    }
    temp_v0_3 = (((Rec_func_80117538_temp_v1_2 *) temp_v1_2)->m17CB);
    if (temp_v0_3 != 0xFF) {
        M2C_FIELD(((temp_v0_3 * 0x10) + __base_D_800639B0), u8 *, 0x933) = 0xFF;
        (((Rec_func_80117538_temp_v1_2 *) temp_v1_2)->m17CB) = 0xFFU;
    }
    return temp_a2;
}
