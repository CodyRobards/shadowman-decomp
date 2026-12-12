typedef struct {
    s32 x, y, z;
} RibbonPoint;

typedef struct {
    RibbonPoint point;
    f32 intensity;
} RibbonEdge;

typedef struct {
    u8 r, g, b, a;
} RibbonColor;

typedef struct {
    u8 pad[0xB];
    u8 paused;
    u8 pad2[8];
    f32 dt;
} RibbonState;

typedef struct { f32 value[4]; } Float4;

extern Float4 D_20E514;
extern RibbonColor D_20E524;
extern RibbonColor D_20E528;
extern u8 *D_8002C1B0;
extern u32 D_80030F74;
extern RibbonEdge D_80075B48[60];
extern RibbonState D_8007DB78;
void *func_8021E37C(s32);
void func_8021E81C(void *, s32, s32, u8, u8, u32 *);
void func_80222BA8(void *, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32, u8 *);
u8 *func_80296738(s32);

void func_8026D250(void)
{
    s32 shade;
    RibbonPoint pts[4];
    RibbonColor cols[4];
    f32 u[4];
    Float4 v;
    RibbonColor start, end;
    s32 ir, ig, ib;
    u32 i;
    u8 done;
    RibbonEdge *edge;
    s32 off;
    f32 tex, red, green, blue, dr, dg, db, du, scale, bias;

    done = 0;
    v = D_20E514;
    start = D_20E524;
    end = D_20E528;
    red = start.r;
    green = start.g;
    blue = start.b;
    tex = 0.0f;
    if (D_80030F74 == 0)
        return;
    D_8002C1B0 = func_80296738(12);
    edge = D_80075B48;
    off = 0x10;
    i = 0;
    du = *(f32 *)0x20E52C;
    scale = *(f32 *)0x20E530;
    bias = *(f32 *)0x20E534;
    dr = (end.r - start.r) * scale;
    dg = (end.g - start.g) * scale;
    db = (end.b - start.b) * scale;
    do {
        if (i >= D_80030F74 - 1) {
            done = 1;
        } else if (!(edge->intensity <= 0.0f)
                   || !(((RibbonEdge *)((u8 *)D_80075B48 + off))->intensity <= 0.0f)) {
            RibbonEdge *next;
            f32 nextTex;
            f32 alpha;
            u8 *output;
            u8 *out;
            u32 j;

            ir = red;
            ig = green;
            ib = blue;
            pts[0] = edge->point;
            pts[1] = edge[30].point;
            next = (RibbonEdge *)((u8 *)D_80075B48 + off);
            pts[2] = next[30].point;
            pts[3] = next->point;
            nextTex = tex + du;
            u[0] = tex;
            u[1] = tex;
            u[2] = nextTex;
            u[3] = nextTex;
            cols[0].r = ((u8 *)&ir)[3];
            cols[0].g = ((u8 *)&ig)[3];
            cols[0].b = ((u8 *)&ib)[3];
            red += dr;
            green += dg;
            blue += db;
            ir = red;
            ig = green;
            ib = blue;
            cols[3].r = ((u8 *)&ir)[3];
            cols[3].g = ((u8 *)&ig)[3];
            cols[3].b = ((u8 *)&ib)[3];
            cols[1] = cols[0];
            cols[2] = cols[3];
            alpha = edge->intensity * *(f32 *)0x20E538;
            if (!(bias <= alpha))
                shade = (s32)alpha;
            else
                shade = (s32)(alpha - bias) | 0x80000000;
            tex = nextTex;
            output = func_8021E37C(4);
            if (output == 0)
                return;
            {
                RibbonPoint *p = pts;
                RibbonColor *c = cols;
                f32 *s = u;
                f32 *t = v.value;
                out = output;
                for (j = 0; j < 4; j++) {
                    func_80222BA8(out, p->x, p->y, p->z, 0, *s++, *t++,
                                  c->r, c->g, c->b, ((u8 *)&shade)[3],
                                  D_8002C1B0 + 0x10);
                    out += 0x10;
                    p++;
                    c++;
                }
            }
            if (D_8002C1B0 != 0)
                func_8021E81C(output, 0, 0, 4, 0, (u32 *)(D_8002C1B0 + 0x10));
            if (D_8007DB78.paused == 0) {
                if (edge->intensity > 0.0f)
                    edge->intensity -= D_8007DB78.dt * *(f32 *)0x20E53C;
                if (edge[30].intensity > 0.0f)
                    edge[30].intensity -= D_8007DB78.dt * *(f32 *)0x20E540;
                if (edge->intensity < 0.0f)
                    edge->intensity = 0.0f;
                if (edge[30].intensity < 0.0f)
                    edge[30].intensity = 0.0f;
            }
        }
        edge++;
        off += 0x10;
        i++;
    } while (done == 0);
}
