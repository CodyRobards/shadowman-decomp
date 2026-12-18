#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
typedef struct { f32 x, y, z, w; } Quat;

typedef struct {
    f32 m[12];
    s16 rot[4];
    s16 pos[3];
    s16 pad3E;
} Joint;

typedef struct {
    s32 time;
    Quat q;
    f32 euler[3];
    f32 euler2[3];
    f32 weight;
} Blend;

typedef struct {
    s16 lastKey;
    s16 lastTime;
    u16 pad4;
    u16 stride;
    u8 *rotKeys;
    u8 *posKeys;
    s32 *rotTable;
    s32 *posTable;
    f32 offset[3];
} Track;

typedef struct {
    s32 unk0;
    s32 unk4;
    Track *track;
} TrackRef;

typedef struct {
    u8 pad[0x2C];
    s16 track;
    u8 pad2E[0xA];
} Bone;

typedef struct {
    s16 bone[3];
    s16 frame[3];
    s16 length[3];
    s16 time[3];
    u8 pad18[0x18];
    Bone *bones;
    TrackRef *tracks;
} AnimSet;

typedef struct {
    s32 unk0;
    u16 time;
    u16 pad6;
    u8 pad8[4];
    f32 m[12];
} Frame3C;

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 count;
    u16 unk8;
    u16 first;
} Range;

typedef struct {
    s32 unk0;
    s32 unk4;
    Range *ranges;
    Frame3C *frames;
} Skeleton;

typedef struct { s32 indices[3]; } ChannelOrder;

void func_8022F9D8(TrackRef *);
void func_802398C8(f32 *, f32 *, f32 *);
void func_80239C38(f32 *, f32 *);
void func_8023E928(Quat *, f32 *);
void func_8023EE74(Quat *, f32 *);
void func_8023EF3C(f32 *, Quat *);
void func_8023F364(Quat *, Quat *, Quat *, f32);
void func_8023F678(Quat *, Quat *, f32);
#define PF32(off) (*(const f32 *)(0x200000 + (off)))
extern ChannelOrder D_2025F0;
extern u8 D_8002D444[];
extern s32 D_8006A504;
extern f32 D_80074BC0;

typedef struct { s16 *from; s16 *to; } KeyPair;

void func_8023D030(s32 arg0, AnimSet *arg1, Joint *arg2, Blend *arg3, f32 *arg4, Skeleton *arg5) {
    f32 mtx1[12];
    ChannelOrder order;
    Quat quat;
    KeyPair rk;
    KeyPair pk;
    s16 key[2];
    f32 mtx2[12];
    Quat qa;
    Quat qb;
    Quat qc;
    s32 i;
    s32 ch;
    s32 idx;
    s16 *p;
    s32 frame;
    s32 length;
    s32 time;
    Track *track;
    s32 *tbl;
    s32 base_1;
    s32 base_2;
    u8 *keys;
    s32 w;
    s32 n;
    s32 bit;
    s32 t;
    s32 found;
    s32 *tbl2;
    u8 *keys2;
    s32 tt;
    s32 *kp;
    s32 cur;
    s32 last;
    f32 f;
    s16 *src;
    s16 a;
    s32 m;
    Range *range;
    s32 count;
    Frame3C *fr;

    time = 0;
    frame = 0;
    track = NULL;
    i = 0;
    length = 0;
    order = D_2025F0;
    for (i = 0; i < 3; i++) {
        if (D_8002D444[arg0] != 0) {
            idx = order.indices[i];
        } else {
            idx = i;
        }
        p = &arg1->bone[idx];
        if (p[0] == -1) {
            continue;
        }
        if (arg1->bones[p[0]].track == -1) {
            continue;
        }
        frame = p[3];
        length = p[6];
        time = p[9];
        func_8022F9D8(&arg1->tracks[arg1->bones[p[0]].track]);
        track = arg1->tracks[arg1->bones[p[0]].track].track;
        if (track->rotTable[arg0] != 0) {
            break;
        }
    }
    ch = i;
    tbl = track->rotTable;
    w = tbl[arg0];
    if (w != 0) {
        keys = track->rotKeys;
        i = 0;
        base_1 = w & ~1;
        for (; i < arg0; i++) {
            if (tbl[i] != 0 && !(tbl[i] & 1)) {
                keys += track->stride;
            }
        }
        if (frame == 0) {
            rk.from = NULL;
        } else {
            rk.from = arg2->rot;
        }
        rk.to = NULL;
        if ((track->rotTable[arg0] & 1) || time < 11) {
            if (rk.from == NULL) {
                rk.from = (s16 *)base_1;
            } else {
                rk.to = (s16 *)base_1;
            }
        } else if (time == track->lastKey) {
            n = arg0 + 1;
            if (rk.from == NULL) {
                s32 v;
                do {
                    v = track->rotTable[n & 0xFF] & ~1;
                    n++;
                    rk.from = (s16 *)v;
                } while (v == 0);
                rk.from = (s16 *)(v - 8);
            } else {
                s32 v;
                do {
                    v = track->rotTable[n & 0xFF] & ~1;
                    n++;
                    rk.to = (s16 *)v;
                } while (v == 0);
                rk.to = (s16 *)(v - 8);
            }
        } else if (rk.from == NULL) {
            s32 cur = base_1;
            s32 bit = 1;
            s32 *kp = (s32 *)keys + 1;
            s32 t = 10;
            s16 last = track->lastTime;
            s32 w = *(s32 *)keys;
            s32 found = 0;
            if (last >= 10) {
                s32 tt = time;
                do {
                    if (!found) {
                        if (w & bit) {
                            rk.from = (s16 *)cur;
                            cur += 8;
                            key[0] = t;
                        }
                        if (t >= tt && rk.from != NULL) {
                            found = 1;
                        }
                    } else if (w & bit) {
                        key[1] = t;
                        rk.to = (s16 *)cur;
                        break;
                    }
                    bit *= 2;
                    t += 10;
                    if (bit == 0) {
                        bit = 1;
                        w = *kp++;
                    }
                } while (last >= t);
            }
        } else {
            s32 *kp = (s32 *)keys;
            s32 cur;
            s32 bit;
            s32 w;
            s16 last;
            s32 t;
            cur = base_1;
            bit = 1;
            w = *kp;
            kp++;
            last = track->lastTime;
            t = 10;
            if (last >= 10) {
                s32 tt = time;
                do {
                    if (w & bit) {
                        rk.to = (s16 *)cur;
                        cur += 8;
                    }
                    if (t >= tt) {
                        break;
                    }
                    bit *= 2;
                    t += 10;
                    if (bit == 0) {
                        bit = 1;
                        w = *kp++;
                    }
                } while (last >= t);
            }
        }
        if (rk.to == NULL) {
            src = rk.from;
            quat.x = src[0] * PF32(0x25FC);
            quat.y = src[1] * PF32(0x25FC);
            quat.z = src[2] * PF32(0x25FC);
            quat.w = src[3] * PF32(0x25FC);
        } else {
            if (frame == 0) {
                f = (f32)(time - key[0]) / (f32)(key[1] - key[0]);
            } else {
                f = (f32)(length - frame) / (f32)length;
            }
            qa.x = rk.from[0] * PF32(0x2600);
            qa.y = rk.from[1] * PF32(0x2600);
            qa.z = rk.from[2] * PF32(0x2600);
            qa.w = rk.from[3] * PF32(0x2600);
            qb.x = rk.to[0] * PF32(0x2600);
            qb.y = rk.to[1] * PF32(0x2600);
            qb.z = rk.to[2] * PF32(0x2600);
            qb.w = rk.to[3] * PF32(0x2600);
            func_8023F364(&qa, &qb, &quat, f);
            if (ch == 2 && arg3 != NULL && arg3->time > 0) {
                m = (f32)arg3->time - D_80074BC0 * (f32)(D_8006A504 + 5);
                arg3->time = m;
                if (m > 0) {
                    func_8023F364(&quat, &arg3->q, &quat, m * PF32(0x2604));
                } else {
                    arg3->time = 0;
                }
            }
        }
    } else {
        src = arg2->rot;
        quat.x = src[0] * PF32(0x2608);
        quat.y = src[1] * PF32(0x2608);
        quat.z = src[2] * PF32(0x2608);
        quat.w = src[3] * PF32(0x2608);
    }
    if (frame == 0) {
        src = arg2->rot;
        src[0] = quat.x * PF32(0x260C);
        src[1] = quat.y * PF32(0x260C);
        src[2] = quat.z * PF32(0x260C);
        src[3] = quat.w * PF32(0x260C);
    }
    func_8023EE74(&quat, mtx2);
    mtx2[9] = mtx2[10] = mtx2[11] = 0.0f;
    if (arg3 != NULL) {
        if (ch != 2) {
            arg3->q = quat;
            arg3->time = 80;
        }
        if (arg3->euler[0] != 0.0f || arg3->euler[1] != 0.0f || arg3->euler[2] != 0.0f) {
            func_80239C38(arg3->euler, mtx1);
            func_802398C8(mtx1, mtx2, mtx1);
            mtx1[0] = mtx2[0];
        }
    }

    tbl2 = track->posTable;
    w = tbl2[arg0];
    if (w != 0) {
        keys2 = track->posKeys;
        base_2 = w & ~1;
        for (i = 0; i < arg0; i++) {
            if (tbl2[i] != 0 && !(tbl2[i] & 1)) {
                keys2 += track->stride;
            }
        }
        if (frame == 0) {
            pk.from = NULL;
        } else {
            pk.from = arg2->pos;
        }
        pk.to = NULL;
        if ((track->posTable[arg0] & 1) || time < 11) {
            if (pk.from == NULL) {
                pk.from = (s16 *)base_2;
            } else {
                pk.to = (s16 *)base_2;
            }
        } else if (time == track->lastKey) {
            n = arg0 + 1;
            if (pk.from == NULL) {
                s32 v;
                do {
                    v = track->posTable[n & 0xFF] & ~1;
                    n++;
                    pk.from = (s16 *)v;
                } while (v == 0);
                pk.from = (s16 *)(v - 6);
            } else {
                s32 v;
                do {
                    v = track->posTable[n & 0xFF] & ~1;
                    n++;
                    pk.to = (s16 *)v;
                } while (v == 0);
                pk.to = (s16 *)((u8 *)pk.from - 6);
            }
        } else if (pk.from == NULL) {
            s32 cur = base_2;
            s32 bit = 1;
            s32 *kp = (s32 *)keys2 + 1;
            s32 t = 10;
            s16 last = track->lastTime;
            s32 w = *(s32 *)keys2;
            s32 found = 0;
            if (last >= 10) {
                s32 tt = time;
                do {
                    if (!found) {
                        if (w & bit) {
                            pk.from = (s16 *)cur;
                            cur += 6;
                            key[0] = t;
                        }
                        if (t >= tt && pk.from != NULL) {
                            found = 1;
                        }
                    } else if (w & bit) {
                        key[1] = t;
                        pk.to = (s16 *)cur;
                        break;
                    }
                    bit *= 2;
                    t += 10;
                    if (bit == 0) {
                        bit = 1;
                        w = *kp++;
                    }
                } while (last >= t);
            }
        } else {
            s32 *kp = (s32 *)keys2;
            s32 cur;
            s32 bit;
            s32 w;
            s16 last;
            s32 t;
            cur = base_2;
            bit = 1;
            w = *kp;
            kp++;
            last = track->lastTime;
            t = 10;
            if (last >= 10) {
                s32 tt = time;
                do {
                    if (w & bit) {
                        pk.to = (s16 *)cur;
                        cur += 6;
                    }
                    if (t >= tt) {
                        break;
                    }
                    bit *= 2;
                    t += 10;
                    if (bit == 0) {
                        bit = 1;
                        w = *kp++;
                    }
                } while (last >= t);
            }
        }
        if (pk.to == NULL) {
            mtx2[9] = pk.from[0] * PF32(0x2610);
            mtx2[10] = pk.from[1] * PF32(0x2610);
            mtx2[11] = pk.from[2] * PF32(0x2610);
        } else {
            if (frame == 0) {
                f = (f32)(time - key[0]) / (f32)(key[1] - key[0]);
            } else {
                f = (f32)(length - frame) / (f32)length;
            }
            a = pk.from[0];
            mtx2[9] = (a + (pk.to[0] - a) * f) * PF32(0x2614);
            a = pk.from[1];
            mtx2[10] = (a + (pk.to[1] - a) * f) * PF32(0x2614);
            a = pk.from[2];
            mtx2[11] = (a + (pk.to[2] - a) * f) * PF32(0x2614);
        }
    } else {
        mtx2[9] = arg2->pos[0] * PF32(0x2618);
        mtx2[10] = arg2->pos[1] * PF32(0x2618);
        mtx2[11] = arg2->pos[2] * PF32(0x2618);
    }
    if (frame == 0) {
        arg2->pos[0] = mtx2[9] * PF32(0x261C);
        arg2->pos[1] = mtx2[10] * PF32(0x261C);
        arg2->pos[2] = mtx2[11] * PF32(0x261C);
    }
    if (arg0 == 0) {
        mtx2[9] += track->offset[0];
        mtx2[10] += track->offset[1];
        mtx2[11] += track->offset[2];
    }
    func_802398C8(arg4, mtx2, arg2->m);
    if (arg3 != NULL && arg3->weight != 0.0f) {
        func_8023EF3C(arg2->m, &qa);
        func_8023E928(&qb, arg3->euler2);
        func_8023F364(&qa, &qb, &qc, arg3->weight);
        func_8023EE74(&qc, arg2->m);
    }
    range = &arg5->ranges[arg0];
    count = range->count;
    fr = &arg5->frames[range->first];
    i = 0;
    if (i < count) {
        f32 scale = PF32(0x2620);
        do {
            f = fr->time * scale;
            func_8023F678(&quat, &qa, f);
            func_8023EE74(&qa, mtx2);
            func_802398C8(arg4, mtx2, fr->m);
            i++;
            fr++;
        } while (i < count);
    }
}

