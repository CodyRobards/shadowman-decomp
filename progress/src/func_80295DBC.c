/* identical to init_burst_effect (matched), with its names changed by decompdecomp */
typedef struct { f32 x, y, z; } Vec3f;
typedef struct {
    s32 a[256];
    s32 b[256];
    Vec3f c[256];
    Vec3f d[256];
    Vec3f e;
    s32 pad[2];
    s32 f;
    s32 g;
} Unk;
extern Unk *gBurstEffect2;
extern Vec3f gBurstLines[];
extern Vec3f gBurstLines2[];
extern Vec3f gBurstLinesLevel14[];
extern s32 gLevelId;
extern Vec3f gCamera[];
extern Vec3f D_8007B650;
extern void *allocZeroedBlock(s32, s32, s32);
extern void setMem(void *, s32, s32);
extern s32 randomNext(void);
extern void normalizeVec(void *);
extern void playSound(s32, void *, s32);

void func_80295DBC(void) {
    s32 i;
    if (gBurstEffect2 == NULL) {
        gBurstEffect2 = allocZeroedBlock(0x201C, 2, 0);
        setMem(gBurstEffect2, 0, 0x201C);
        gBurstEffect2->f = 0x100;
        for (i = 0; i < 256; i++) {
            gBurstEffect2->a[i] = randomNext() % 511;
            gBurstEffect2->b[i] = randomNext() % 2 + 1;
        }
        for (i = 0; i < 256; i++) {
            gBurstEffect2->c[i].x = randomNext() % 320 - 160;
            gBurstEffect2->c[i].y = randomNext() % 320 - 160;
            gBurstEffect2->c[i].z = randomNext() % 320 - 160;
            normalizeVec(&gBurstEffect2->c[i]);
            gBurstEffect2->d[i].x = randomNext() % 320;
            gBurstEffect2->d[i].y = randomNext() % 320;
            gBurstEffect2->d[i].z = randomNext() % 320;
        }
        gBurstEffect2->e = gCamera[3];
        D_8007B650 = gCamera[3];
        playSound(0x1AB, &gCamera[3], 0);
        switch (gLevelId) {
        case 9:
            for (i = 0; i < 4; i++) playSound(0x1AA, &gBurstLines[i], 0);
            break;
        case 12:
            for (i = 0; i < 4; i++) playSound(0x1AA, &gBurstLines2[i], 0);
            break;
        case 14:
            for (i = 0; i < 4; i++) playSound(0x1AA, &gBurstLinesLevel14[i], 0);
            break;
        }
    }
}

