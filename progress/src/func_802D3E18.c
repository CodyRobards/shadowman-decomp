typedef struct { s16 a; s16 b; s16 c; char pad2[0x2E]; s32 f34; } Q;
typedef struct { char pad[8]; void *p8; Q *pC; s32 f10; } R;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } A;
s32 start_motion(void *, void *, s32, s32, s32, s32);
extern R gObjectTypeTable[];

A *func_802D3E18(A *arg0) {
    gObjectTypeTable[arg0->f4].pC->f34 = arg0->f10;
    gObjectTypeTable[arg0->f4].pC->c = -1;
    gObjectTypeTable[arg0->f4].pC->b = -1;
    gObjectTypeTable[arg0->f4].pC->a = -1;
    start_motion(gObjectTypeTable[arg0->f4].p8, gObjectTypeTable[arg0->f4].pC, arg0->f8, 0xA, arg0->fC, 2);
    return arg0 + 1;
}

