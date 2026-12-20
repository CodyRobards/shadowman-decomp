#include "decompdecomp_sync_2b4ba722e1cf89bcab66.h"
#line 1 "func.c"
extern s32 func_80245684(void *);
extern s32 func_8026E2F4(s32);
extern s32 func_8026E26C(s32);
extern void func_80245614(void *);
s32 func_80245458(void *arg0) {
    s32 v = *(s32 *)((u8 *)arg0 + 8);
    switch ((u32)v) {
    case 1:
        if (func_80245684(arg0)) {
            void *obj = *(void **)((u8 *)arg0 + 0xC);
            void *p = *(void **)((u8 *)obj + 0x6C);
            switch (*((u8 *)p + 0x38)) {
            case 1:
                if (!func_8026E2F4(0x67)) func_8026E26C(0x67);
                break;
            case 2:
                if (!func_8026E2F4(0x68)) func_8026E26C(0x68);
                break;
            case 3:
                if (!func_8026E2F4(0x69)) func_8026E26C(0x69);
                break;
            case 4: *((u16 *)((u8 *)p + 0x96)) = 4; break;
            case 5: *((u16 *)((u8 *)p + 0x96)) = 5; break;
            case 0: break;
            }
            *(s32 *)((u8 *)arg0 + 8) = 3;
        }
        break;
    case 0:
    case 2:
        break;
    case 3:
        func_80245614(arg0);
        break;
    }
    return 1;
}
