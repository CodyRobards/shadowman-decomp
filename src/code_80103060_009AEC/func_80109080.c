#include "decompdecomp_sync_2b4ba722e1cf89bcab66.h"
#line 1 "func.c"
s32 func_80265490(void); s32 func_80113AD0(void); s32 func_80108EEC(void);
s32 func_80109080(void) {
    s32 v;
    if (func_80265490() != 0) return (s16)(func_80113AD0() % 2 + 0x10B);
    v = (s16)func_80108EEC();
    if (v == -1) return -1;
    switch (v) {
    case 3: return 0x143;
    case 15: return 0x13B;
    case 16: return 0xF9;
    case 17: return 0x128;
    case 18: return (s16)(func_80113AD0() % 2 + 0xFE);
    case 2: return (s16)(func_80113AD0() % 2 + 0x12A);
    case 4: return -1;
    case 8: return (s16)(func_80113AD0() % 2 + 0x107);
    case 12: return 0xF6;
    case 11: return 0x134;
    case 6: return (s16)(func_80113AD0() % 2 + 0x101);
    case 7: return 0x109;
    case 14: return 0x126;
    case 5:
    case 9: return 0x105;
    case 10: return (s16)(func_80113AD0() % 2 + 0x122);
    case 0:
    case 1:
    case 13:
    default: return (s16)(func_80113AD0() % 2 + 0xFC);
    }}

