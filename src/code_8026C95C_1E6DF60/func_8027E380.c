#include "decompdecomp_sync_fe0aa1772bb8f0f70446.h"
#line 1 "func.c"
extern char *D_8007AFF8;
void func_8027003C(char *arg0);
void func_8027006C(void);
s32 func_8027206C(s32 arg0, s32 arg1);

void func_8027003C(char *); /* matched callee */
void func_8027006C(void); /* matched callee */
s32 func_8027206C(s32, s32); /* matched callee */
extern void *D_8007AFF8;

void func_8027E380(s8 *arg0) {
    func_8027003C(arg0);
    M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) | 0x20080);
    M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) & ~0x40);
    func_8027206C(0x12, 0);
    func_8027006C();
}

