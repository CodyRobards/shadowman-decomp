f32 math_cos(f32);
f32 math_sin(f32);
extern f32 gMdctCosTable[];
extern f32 gMdctSinTable[];
extern f32 gMdctPostTableA[];
extern f32 gMdctPostTableB[];
extern f32 gMdctOverlapState[];

/**
 * Initialise the IMDCT audio tables (called by decode_audio_imdct).
 *
 * Fills the first 0x80 entries of the cosine and sine tables at angles
 * ((i * step) + base) * scale and zeroes the overlap state, then fills
 * the two post-rotation tables with cos+sin and sin-cos at angle
 * i * step. The four float constants come from segment-relative
 * addresses, as in the original. The table pointers are load-bearing:
 * the target keeps their bases in callee-saved registers across the
 * math_cos/math_sin calls, so they must not be replaced by direct
 * table indexing.
 */
void init_imdct_tables(void) {
    f32 *cosTable;
    f32 *sinTable;
    f32 *overlapState;
    f32 *postTableA;
    f32 *postTableB;
    f32 angle;
    f32 cosValue;
    f32 sinValue;
    s16 index;
    f32 postStep;
    f32 angleBase;
    f32 angleScale;
    f32 angleStep;

    angleStep = *(f32 *)0x102860;
    angleBase = *(f32 *)0x102864;
    angleScale = *(f32 *)0x102868;
    index = 0;
    cosTable = gMdctCosTable;
    sinTable = gMdctSinTable;
    overlapState = gMdctOverlapState;
    for (index = 0; index < 0x80; index++) {
        angle = (((f32)index * angleStep) + angleBase) * angleScale;
        cosTable[index] = math_cos(angle);
        sinTable[index] = math_sin(angle);
        overlapState[index] = 0;
    }
    index = 0;
    postStep = *(f32 *)0x10286C;
    postTableA = gMdctPostTableA;
    postTableB = gMdctPostTableB;
    for (index = 0; index < 0x80; index++) {
        angle = (f32)index * postStep;
        cosValue = math_cos(angle);
        sinValue = math_sin(angle);
        postTableA[index] = cosValue + sinValue;
        postTableB[index] = sinValue - cosValue;
    }
}
