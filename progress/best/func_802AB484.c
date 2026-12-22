typedef struct { f32 x, y, z; } VecAB484;
typedef struct {
    u8 pad00[0x18];
    VecAB484 axis;
    VecAB484 pos;
    f32 scale;
    u8 matrix[0x30];
    s32 image;
    s32 unk68;
    s32 unk6C;
    u8 alpha;
    u8 pad71[0xF];
    u8 *texture;
    u8 pad84[8];
} RenderAB484;
typedef struct {
    u8 pad00[0xC];
    VecAB484 points[5][10];
    u32 count[5];
} LinesAB484;
typedef struct {
    u8 pad00[0xC];
    LinesAB484 *lines;
    u8 pad10[0x18];
    f32 frame, length, elapsed;
    u8 pad34[0x1C];
    u8 flags;
    u8 pad51[3];
    VecAB484 pos;
    u8 pad60[0xC];
    u8 transform[1];
} EffectAB484;
typedef struct { s16 x, y, z, flag, s, t; u8 r, g, b, a; } VertexAB484;

extern VecAB484 D_80036B1C;
extern VecAB484 *D_8005EA2C;
extern u8 *D_8002C1B0, *D_8005E90C;
VertexAB484 *func_8021E37C(s32);
void func_80222D10(VertexAB484 *, u32, s32, u8 *, s32);
void func_8025DD7C(void *, s32, s32, s32);
u8 *func_80296738(s32);
s32 func_802968C0(s32, f32);
void func_802A5D00(void *, void *);
f32 func_802A65D0(void *, f32, f32);
u8 func_802B6E08(void);

#define F_AB484(addr) (*(f32 *)(addr))
#define U_AB484(value, edge, result) \
    if (!(edge <= value)) { result = (s32)value; } \
    else { result = (s32)(value - edge); result |= 0x80000000; }

void func_802AB484(EffectAB484 *effect)
{
  int __repair_record_index___arm;
    int record_index__;
    int unused_choice__;
    int record_index_;
    int unused_choice_;
    int record_index;
    int unused_choice;
    LinesAB484 *lines = effect->lines;
    RenderAB484 render;
    VecAB484 high, low;
    f32 value, edge, factor;
    u32 frame, alpha;
    u32 temp;
    u32 ci;
    s32 red, green, blue;
    f32 temp2;

    if (!func_802B6E08()) {
        D_8002C1B0 = D_8005E90C;
        if (D_8002C1B0) {
            {
                f32 v = effect->frame;
                f32 threshold = F_AB484(0x21650C);
                U_AB484(v, threshold, frame);
            }
            switch (frame) {
                case 0: render.image = func_802968C0(2, 0.0f); break;
                case 1: render.image = func_802968C0(2, 1.0f); break;
                case 2: case 9: render.image = func_802968C0(2, 2.0f); break;
                case 10: render.image = func_802968C0(2, 3.0f); break;
            }
            render.texture = func_80296738(6);
            if (render.texture) {
                render.pos = effect->pos;
                render.axis = D_80036B1C;
                render.unk6C = 0;
                render.unk68 = 0;
                factor = F_AB484(0x216544);
                render.scale = func_802A65D0(effect, effect->frame * F_AB484(0x21653C) + F_AB484(0x216540), factor);
                if (effect->flags & 4) {
                    f32 length = effect->length;
                    do { value = effect->elapsed * F_AB484(0x216548);
                    if (length != 0.0f) {
                        edge = F_AB484(0x21654C);
                        value /= length;
                        if (edge <= value) {
                            value -= edge;
                            goto wide_flags;
                        }
                        goto narrow_flags;
                    } } while (0);
                    edge = F_AB484(0x216550);
                    if (edge > value) {
narrow_flags:
                        alpha = (s32)value;
                    } else {
                        value -= edge;
wide_flags:
                        alpha = (s32)value;
                        alpha |= 0x80000000;
                    }
                    goto save_alpha;
                } else {
                    f32 limit = effect->length * factor;
                    alpha = 0xFE;
                    if (effect->elapsed < limit) {
                        value = effect->elapsed * F_AB484(0x216554);
                        if (limit != 0.0f) {
                            edge = F_AB484(0x216558);
                            value /= limit;
                            if (value >= edge) {
                                value -= edge;
                                goto wide;
                            }
                            goto narrow;
                        }
                        edge = F_AB484(0x21655C);
                        if (edge <= value) {
                            value -= edge;
wide:
                            alpha = (s32)value;
                            alpha |= 0x80000000;
                            render.alpha = alpha;
                        } else {
narrow:
                            render.alpha = (s32)value;
                        }
                    } else {
save_alpha:
                        render.alpha = alpha;
                    }
                }
                func_802A5D00(effect->transform, render.matrix);
                func_8025DD7C(&render, 2, 6, -1);
            }
        }
    }

    loop_goto_1:
    {
 if (!lines) return;
    }
    if (0)
    {
        goto loop_goto_1;
    }
    D_8002C1B0 = func_80296738(0x18);
    if (!D_8002C1B0) return;
    if (func_802B6E08() == 1) {
        red = 0x4A;
        green = 0xF;
        blue = 0x80;
    } else {
        red = 8;
        green = 0xFF;
        blue = 0xD2;
    }
    ci = 0;
    factor = F_AB484(0x216560);
    edge = F_AB484(0x216564);
    do {
        u32 i, n, a0, a1;
        f32 intensity, step;
        f64 countAsDouble;
        VertexAB484 *verts, *out;
        if (lines->count[ci] < 2U) goto advance;
        verts = func_8021E37C((lines->count[ci] - 1) * 4);
        if (!verts) return;
        i = 0;
        low = lines->points[ci][0];
        high = low;
        high.x += factor;
        high.y += factor;
        high.z += factor;
        low.x -= factor;
        low.y -= factor;
        low.z -= factor;
        n = 0;
        do { temp = lines->count[ci] - 1; } while (0);
        if (temp) {
            out = verts;
            loop_1: {
                out[0].x = (s32)(high.x - D_8005EA2C->x);
                out[0].y = (s32)(high.y - D_8005EA2C->y);
                out[0].z = (s32)(high.z - D_8005EA2C->z);
                record_index__ = 1;
                unused_choice__ = effect ? 1 : 2;
                out[record_index__].x = (s32)(low.x - D_8005EA2C->x);
                out[record_index__].y = (s32)(low.y - D_8005EA2C->y);
                i++;
                out[record_index__].z = (s32)(low.z - D_8005EA2C->z);
                low = lines->points[ci][i];
                high = low;
                high.x += factor;
                high.y += factor;
                high.z += factor;
                low.x -= factor;
                low.y -= factor;
                low.z -= factor;
                record_index = 2;
                unused_choice = effect ? 1 : 2;
                out[record_index].x = (s32)(low.x - D_8005EA2C->x);
                out[record_index].y = (s32)(low.y - D_8005EA2C->y);
                out[record_index].z = (s32)(low.z - D_8005EA2C->z);
                record_index_ = 3;
                unused_choice_ = effect ? 1 : 2;
                out[record_index_].x = (s32)(high.x - D_8005EA2C->x);
                out[record_index_].y = (s32)(high.y - D_8005EA2C->y);
                n += 4;
                out[record_index_].z = (s32)(high.z - D_8005EA2C->z);
                out += 4;
            } if (i < lines->count[ci] - 1) { goto loop_1; }
        }
        i = lines->count[ci];
        intensity = (effect->elapsed / effect->length) * F_AB484(0x216568);
        countAsDouble = (s32)i;
        if ((s32)i < 0) countAsDouble += *(f64 *)0x216570;
        a0 = 0;
        a1 = 0xFF;
        step = intensity / (f32)countAsDouble;
        i = 0; if (n != 0) {
do { __repair_record_index___arm = record_index__; } while (0);
            out = verts;
            loop_2: {
                out[0].r = red; out[0].g = green; do {
                out[0].b = blue; } while (0);
                out[0].a = a0;
                out[0].flag = 0;
                out[0].t = 0;
                out[0].s = 0;
                out[__repair_record_index___arm].flag = 0;
                out[__repair_record_index___arm].s = D_8002C1B0[4] << 6;
                out[__repair_record_index___arm].t = 0;
                out[__repair_record_index___arm].r = red;
                out[__repair_record_index___arm].g = green;
                out[__repair_record_index___arm].b = blue;
                out[__repair_record_index___arm].a = a0;
                out[record_index].flag = 0;
                out[record_index].s = D_8002C1B0[4] << 6;
                out[record_index].t = D_8002C1B0[5] << 6;
                out[record_index].r = red;
                out[record_index].g = green;
                out[record_index].b = blue;
                out[record_index].a = a1; do {
                out[record_index_].flag = 0;
                out[record_index_].s = 0;
                out[record_index_].t = D_8002C1B0[5] << 6;
                out[record_index_].r = red;
                out[record_index_].g = green; } while (0);
                out[record_index_].b = blue;
                out[record_index_].a = a1;
                U_AB484(intensity, edge, a0);
                intensity -= step;
                U_AB484(intensity, edge, a1);
                out += 4;
                i += 4;
            } if (i < n) { goto loop_2; }
        }
        func_80222D10(verts, n, 4, D_8002C1B0, 0);
advance:
        ci++;
    } while (ci < 5);
}
