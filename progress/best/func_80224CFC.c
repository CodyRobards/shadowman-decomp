typedef struct { s16 x; s16 y; s16 z; } Vert6;
typedef struct { u16 idx; u16 unk2; u16 unk4; } Tri6;
typedef struct { u16 flags; u8 pad2[4]; u16 tri; u8 pad8[10]; } Item18;
typedef struct { u8 pad[0x20]; Tri6 *tris; } Obj20;
extern s32 D_800619D4;
extern s32 D_800619D8;
s32 func_80224CFC(Obj20 *arg0, Item18 *arg1, s32 arg2, s32 arg3, u8 arg4)
{
    s32 sum;
    u8 *fp6;
    sum = 0;
    if (arg3 & 1) {
        if (arg4 != 0) {
            if (arg2 != 0) {
                fp6 = (u8 *)arg1 + 6;
                do {
                    if (!(fp6[-5] & 4)) {
                        Tri6 *tri;
                        Vert6 *points;
                        Vert6 *p0;
                        Vert6 *p1;
                        Vert6 *p2;
                        f32 cross;
                        f32 d1;
                        f32 d2;
                        f32 d3;
                        f32 d4;
                        s32 visible;
                        s32 i0;
                        s32 i1;
                        s32 i2;
                        tri = arg0->tris + *(u16 *)fp6;
                        points = (Vert6 *)D_800619D4;
                        i0 = tri[0].idx;
                        tri++;
                        i1 = tri[0].idx;
                        i2 = tri[1].idx;
                        p0 = points + i0;
                        {
                            f32 x0 = (f32)p0->x;
                            p1 = points + i1;
                            p2 = points + i2;
                            d1 = (f32)p1->x - x0;
                        }
                        d2 = (f32)p2->y - (f32)p1->y;
                        d3 = (f32)p2->x - (f32)p1->x;
                        d4 = (f32)p1->y - (f32)p0->y;
                        cross = d1 * d2 - d3 * d4;
                        visible = (cross >= 0.0f);
                        if (visible != 0) {
                            arg1->flags &= 0xFF7F;
                        } else {
                            s32 mask;
                            s32 i;
                            s32 n;
                            tri = arg0->tris + *(u16 *)fp6;
                            mask = 0xFF;
                            i = 0;
                            n = ((u8 *)arg1)[0];
                            if (n != 0) {
                                do {
                                    mask &= *(s32 *)((char *)D_800619D8 + ((*(u16 *)tri << 4) + 0xC));
                                    i++;
                                    tri++;
                                } while (i < n);
                            }
                            if (mask != 0) {
                                arg1->flags &= 0xFF7F;
                            } else {
                                sum += ((u8 *)arg1)[0];
                                arg1->flags |= 0x80;
                            }
                        }
                    }
                    arg2--;
                    fp6 += 0x12;
                    arg1++;
                } while (arg2 != 0);
            }
        } else {
            if (arg2 != 0) {
                fp6 = (u8 *)arg1 + 6;
                do {
                    if (!(fp6[-5] & 4)) {
                        Tri6 *tri;
                        Vert6 *points;
                        Vert6 *p0;
                        Vert6 *p1;
                        Vert6 *p2;
                        f32 cross;
                        f32 d1;
                        f32 d2;
                        f32 d3;
                        f32 d4;
                        s32 visible;
                        s32 i0;
                        s32 i1;
                        s32 i2;
                        tri = arg0->tris + *(u16 *)fp6;
                        points = (Vert6 *)D_800619D4;
                        i0 = tri[0].idx;
                        tri++;
                        i1 = tri[0].idx;
                        i2 = tri[1].idx;
                        p0 = points + i0;
                        p1 = points + i1;
                        p2 = points + i2;
                        d1 = (f32)p1->x - (f32)p0->x;
                        d2 = (f32)p2->y - (f32)p1->y;
                        d3 = (f32)p2->x - (f32)p1->x;
                        d4 = (f32)p1->y - (f32)p0->y;
                        cross = d1 * d2 - d3 * d4;
                        visible = (cross >= 0.0f);
                        if (visible != 0) {
                            arg1->flags &= 0xFF7F;
                        } else {
                            sum += ((u8 *)arg1)[0];
                            arg1->flags |= 0x80;
                        }
                    }
                    arg2--;
                    arg1++;
                    fp6 += 0x12;
                } while (arg2 != 0);
            }
        }
    } else if ((arg4 & 0xFF) != 0) {
        if (arg2 != 0) {
            fp6 = (u8 *)arg1 + 6;
            do {
                if (!(fp6[-5] & 4)) {
                    Tri6 *tri;
                    s32 mask;
                    s32 i;
                    s32 n;
                    tri = arg0->tris + *(u16 *)fp6;
                    mask = 0xFF;
                    i = 0;
                    n = ((u8 *)arg1)[0];
                    if (n != 0) {
                        do {
                            mask &= *(s32 *)((char *)D_800619D8 + ((*(u16 *)tri << 4) + 0xC));
                            i++;
                            tri++;
                        } while (i < n);
                    }
                    if (mask != 0) {
                        arg1->flags &= 0xFF7F;
                    } else {
                        sum += ((u8 *)arg1)[0];
                        arg1->flags |= 0x80;
                    }
                }
                arg2--;
                arg1++;
                fp6 += 0x12;
            } while (arg2 != 0);
        }
    } else {
        if (arg2 != 0) {
            do {
                arg2--;
                sum += ((u8 *)arg1)[0];
                arg1->flags |= 0x80;
                arg1++;
            } while (arg2 != 0);
        }
    }
    return sum;
}
