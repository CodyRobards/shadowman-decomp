#include "common.h"

typedef struct { u16 type; u8 pri; u8 status; void *retQueue; } IoHdr;
typedef struct { IoHdr hdr; s32 pad[4]; } IoMesg;
typedef struct { s32 active; void *thread; void *cmdQueue; void *evtQueue; void *acsQueue; void *dma; void *edma; } DevMgr;
extern DevMgr D_80027790;
extern u8 D_8004F0F0[];
extern u8 D_8004F320[0x1000];
extern u8 D_80050320[];
extern u8 D_80050340[];
extern IoMesg D_80050360;
extern IoMesg D_80050380;
extern u8 D_116010[];
s32 __osDisableInt(void);
void __osRestoreInt(s32);
void __osTimerServicesInit(void);
void func_80115D60(void);
void func_80116790(void *, s32, void *, void *, void *, s32);
s32 func_80116880(void *);
void func_80116FE0(s32, void *, void *);
void func_80117040(void *, s32);
void func_801171A0(void *);
void osCreateMesgQueue(void *, void *, s32);

void func_80115EA4(s32 pri) {
    u32 savedMask;
    s32 oldPri;
    s32 myPri;

    if (D_80027790.active == 0) {
        __osTimerServicesInit();
        osCreateMesgQueue(D_80050320, D_80050340, 5);
        D_80050360.hdr.type = 13;
        D_80050360.hdr.pri = 0;
        D_80050360.hdr.retQueue = 0;
        D_80050380.hdr.type = 14;
        D_80050380.hdr.pri = 0;
        D_80050380.hdr.retQueue = 0;
        func_80116FE0(7, D_80050320, &D_80050360);
        func_80116FE0(3, D_80050320, &D_80050380);
        oldPri = -1;
        myPri = func_80116880(0);
        if (myPri < pri) {
            oldPri = myPri;
            func_80117040(0, pri);
        }
        savedMask = __osDisableInt();
        D_80027790.active = 1;
        D_80027790.thread = D_8004F0F0;
        D_80027790.cmdQueue = D_80050320;
        D_80027790.evtQueue = D_80050320;
        D_80027790.acsQueue = 0;
        D_80027790.dma = 0;
        D_80027790.edma = 0;
        func_80116790(D_8004F0F0, 0, D_116010, &D_80027790, &D_8004F320[0x1000], pri);
        func_80115D60();
        func_801171A0(D_8004F0F0);
        __osRestoreInt(savedMask);
        if (oldPri != -1) {
            func_80117040(0, oldPri);
        }
    }
}
