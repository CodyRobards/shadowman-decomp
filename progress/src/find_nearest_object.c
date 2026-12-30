extern void **D_8002D490;
extern void **D_8002D494;
extern void **D_8002D498;
extern void *gDefaultListHead;
extern void ***gObjectListHeads;
extern s32 gTeamListHeads;
extern volatile s32 gHighestModelEntryIndex;

/**
 * Scans the candidate object lists nearest-first around a descriptor position and returns which list
 * matched (0 = none), storing the found object.
 */
s32 find_nearest_object(void *scratch, void **ownerOut) {
    void **listSlot;
    f32 dx;
    f32 distSq;
    f32 tol;
    f32 tol2;
    f32 dz;
    f32 tol4;
    f32 tol5;
    f32 tol6;
    f32 dy;
    f32 bestDist;
    f64 tolWide;
    s32 objType;
    s32 listIndex;
    void *obj;
    
    
    void *probe;
    void *probe2;
    void *probe4;
    void *best;
    void *node;

    bestDist = 0.0f;
    if (D_8002D494 != NULL) {
        node = *D_8002D494;
        if (node != NULL) {
            tol = *(f32 *)0x202948;
loop_3:
            probe = *(void **)((s8 *)node + 8);
            do { if ((probe != NULL) && (fabsf(*(f32 *)((s8 *)probe + 0) - *(f32 *)((s8 *)scratch + 0x20)) < tol) && (fabsf(*(f32 *)((s8 *)probe + 4) - *(f32 *)((s8 *)scratch + 0x24)) < tol)) {
                if (fabsf(*(f32 *)((s8 *)probe + 8) - *(f32 *)((s8 *)scratch + 0x28)) < tol) {
                    *ownerOut = probe;
                    return 4;
                }
            }
            node = *(void **)node; } while (0);
            if (node != NULL) {
                goto loop_3;
            }
        }
    }
    best = NULL;
    if (D_8002D498 != NULL) {
        node = *D_8002D498;
        if (node != NULL) {
            tol2 = *(f32 *)0x20294C;
do {
            probe2 = *(void **)((s8 *)node + 8);
            if ((probe2 != NULL) && (fabsf(*(f32 *)((s8 *)probe2 + 0) - *(f32 *)((s8 *)scratch + 0x20)) < tol2) && (fabsf(*(f32 *)((s8 *)probe2 + 4) - *(f32 *)((s8 *)scratch + 0x24)) < tol2)) {
                if (fabsf(*(f32 *)((s8 *)probe2 + 8) - *(f32 *)((s8 *)scratch + 0x28)) < tol2) {
                    *ownerOut = probe2;
                    return 5;
                }
            }
            node = *(void **)node;
            if (node == NULL) {
                best = NULL;
                break;
            }
            } while (1);
        }
    }
    listIndex = (s32)best;
    if (gHighestModelEntryIndex >= 0) {
        tolWide = *(f64 *)0x202950;
        listSlot = (void **)gObjectListHeads;
        do {
            node = *listSlot;
            do {
                node = *(void **)node;
                if (node == NULL)
                    break;
                objType = *(s32 *)((s8 *)node + 0x18);
                obj = *(void **)((s8 *)node + 8);
                if (((objType == 2) || (objType == 0x20000) || (objType == 0x2000)) && (obj != NULL)) {
                    dx = *(f32 *)((s8 *)obj + 0x24) - *(f32 *)((s8 *)scratch + 0x20);
                    dy = *(f32 *)((s8 *)obj + 0x28) - *(f32 *)((s8 *)scratch + 0x24);
                    dz = *(f32 *)((s8 *)obj + 0x2C) - *(f32 *)((s8 *)scratch + 0x28);
                    if ((fabs((f64) dx) < tolWide) && (fabs((f64) dy) < tolWide) && (fabs((f64) dz) < tolWide) && ((distSq = (dx * dx) + (dy * dy) + (dz * dz), (best == NULL)) || (distSq < bestDist))) {
                        best = obj;
                        bestDist = distSq;
                    }
                }
            } while (1);
            if (gHighestModelEntryIndex < ++listIndex)
                break;
            listSlot += 1;
        } while (1);
    }
    if (best != NULL) {
        *ownerOut = best;
        return 1;
    }
    node = ((void ***)gTeamListHeads)[*(s32 *)((s8 *)scratch + 0x2C)][0];
    if (node != NULL) {
        tol4 = *(f32 *)0x202958;
do {
        obj = *(void **)((s8 *)node + 8);
        if ((obj != NULL) && (fabsf(*(f32 *)((s8 *)obj + 0x24) - *(f32 *)((s8 *)scratch + 0x20)) < tol4) && (fabsf(*(f32 *)((s8 *)obj + 0x28) - *(f32 *)((s8 *)scratch + 0x24)) < tol4)) {
            if (fabsf(*(f32 *)((s8 *)obj + 0x2C) - *(f32 *)((s8 *)scratch + 0x28)) < tol4) {
                *ownerOut = obj;
                return 2;
            }
        }
        node = *(void **)node;
        } while (node != NULL);
    }
    if (D_8002D490 != NULL) {
        node = *D_8002D490;
        if (node != NULL) {
            tol5 = *(f32 *)0x20295C;
do {
            probe4 = *(void **)((s8 *)node + 8);
            if ((probe4 != NULL) && (fabsf(*(f32 *)((s8 *)probe4 + 0) - *(f32 *)((s8 *)scratch + 0x20)) < tol5) && (fabsf(*(f32 *)((s8 *)probe4 + 4) - *(f32 *)((s8 *)scratch + 0x24)) < tol5)) {
                if (fabsf(*(f32 *)((s8 *)probe4 + 8) - *(f32 *)((s8 *)scratch + 0x28)) < tol5) {
                    *ownerOut = probe4;
                    return 3;
                }
            }
            node = *(void **)node;
            } while (node != NULL);
        }
    }
    node = gDefaultListHead;
    if (node != NULL) {
        tol6 = *(f32 *)0x202960;
do {
        obj = *(void **)((s8 *)node + 8);
        if ((obj != NULL) && (fabsf(*(f32 *)((s8 *)obj + 0x24) - *(f32 *)((s8 *)scratch + 0x20)) < tol6) && (fabsf(*(f32 *)((s8 *)obj + 0x28) - *(f32 *)((s8 *)scratch + 0x24)) < tol6)) {
            if (fabsf(*(f32 *)((s8 *)obj + 0x2C) - *(f32 *)((s8 *)scratch + 0x28)) < tol6) {
                *ownerOut = obj;
                return 1;
            }
        }
        node = *(void **)node;
        } while (node != NULL);
    }
    return 0;
}


