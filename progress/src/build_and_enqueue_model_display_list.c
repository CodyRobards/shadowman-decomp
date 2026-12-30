typedef struct { u32 w0; u32 w1; } Gfx_802245B8;
typedef struct {
    u8 pad_00[0x3C];
    union { u16 half; s32 word; } flags;
    u32 dl40;
    u32 dl44;
    u32 dl48;
    u32 seg4C;
} Obj_802245B8;
extern s32 gView;
extern s32 gLightCount;
extern u32 gLoadedObject;
extern Gfx_802245B8 *gDisplayListPosLayer0;
extern Gfx_802245B8 *gDisplayListPos;
extern Gfx_802245B8 *gDisplayListPosLayer2;
s32 func_802228F0(s32, f32 *);
void *func_8021D4C0(void);
void convert_float_matrix_to_fixed(f32 *, void *);
Gfx_802245B8 *alloc_display_list(s32);
Gfx_802245B8 *func_80238A54(Gfx_802245B8 *, f32 *);
void func_802255D4(u16);
void func_80225660(u16);
void func_802256EC(u16);
void emit_othermode_layer0(u16);
void emit_othermode_layer1(u16);
void emit_othermode_layer2(u16);

#define CMD(pkt, a, b) { Gfx_802245B8 *_g = (pkt); _g->w0 = (a); _g->w1 = (u32)(b); }

void build_and_enqueue_model_display_list(void *unused, Obj_802245B8 *obj) {
    f32 mtx[16];
    s32 a = 0;
    s32 b = 0;
    void *m;
    Gfx_802245B8 *dl;
    Gfx_802245B8 *gfx;

    if (func_802228F0(gView + 0x3C, mtx) == 0) {
        return;
    }
    m = func_8021D4C0();
    if (m == 0) {
        return;
    }
    convert_float_matrix_to_fixed(mtx, m);
    if ((obj->flags.half & 8) && gLightCount != 0) {
        dl = alloc_display_list(gLightCount + 6);
        if (dl == 0) {
            return;
        }
        gfx = func_80238A54(dl, mtx);
        a = 0x38;
    } else {
        dl = alloc_display_list(4);
        if (dl == 0) {
            return;
        }
        gfx = dl;
        b |= 0x38;
    }
    if (obj->flags.half & 1) {
        a |= 7;
    } else {
        b |= 7;
    }
    CMD(gfx++, 0xDB060004, obj->seg4C);
    if (obj->flags.word & 0x80) {
        CMD(gfx++, 0xDB060008, gLoadedObject);
    }
    CMD(gfx++, 0xDA380000, m);
    CMD(gfx++, 0xDF000000, 0);
    if ((obj->flags.word & 0x7F) == 1) {
        if (obj->dl40 != 0) {
            func_802255D4(a);
            emit_othermode_layer0(b);
            CMD(gDisplayListPosLayer0++, 0xDE000000, dl);
            CMD(gDisplayListPosLayer0++, 0xDE000000, obj->dl40);
        }
        if (obj->dl44 != 0) {
            func_80225660(a);
            emit_othermode_layer1(b);
            CMD(gDisplayListPos++, 0xDE000000, dl);
            CMD(gDisplayListPos++, 0xDE000000, obj->dl44);
        }
        if (obj->dl48 != 0) {
            func_802256EC(a);
            emit_othermode_layer2(b);
            CMD(gDisplayListPosLayer2++, 0xDE000000, dl);
            CMD(gDisplayListPosLayer2++, 0xDE000000, obj->dl48);
        }
    }
}

