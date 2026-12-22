#include "decompdecomp_sync_fe0aa1772bb8f0f70446.h"
#line 1 "func.c"
extern s32 func_80265490(void);
extern s32 func_80108EEC(void);
extern u32 D_80044E90;
s32 func_80109234(void) {
    s32 index;
    D_80044E90 = 0;
    if (func_80265490()) return 0x138;
    index = (s16)func_80108EEC();
    if (index == -1) return -1;
    switch (index) {
    case 15: return 286;
    case 16: return 273;
    case 17: return 282;
    case 3:
    case 18: return 288;
    case 2: return 283;
    case 4: return 281;
    case 8: return 277;
    case 12: return 272;
    case 11: return 0x11D;
    case 6: return 0x113;
    case 7: return 0x116;
    case 14: return 0x118;
    case 5:
    case 9: return 0x114;
    case 10: return 0x117;
    case 0: return -1;
    case 1:
    case 13:
    default: return 0x112;
    }}
