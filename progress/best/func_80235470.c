typedef struct { f32 x, y, z; } Vec47;
typedef struct { s16 x, y, z; u16 r; } Sph47;
typedef struct { f32 a, b, c, d; } Pln47;
typedef struct { u8 pad0; u8 flags; u8 pad2[6]; u16 plane; Sph47 s; } Node47;
typedef struct { u8 pad0[0xC]; Sph47 s; Node47 *nodes; u8 pad18[4]; Pln47 *planes; u8 pad20[0x10]; u16 count; } Obj47;
typedef struct { Obj47 *obj; void *owner; Node47 *node; } Hit47;
void func_8023A048(s32, Vec47 *, void *);
extern Hit47 D_8005EA80[];
extern s32 D_8006196C;
extern Obj47 *D_80061A10;

static inline void collect47(Obj47 *obj, void *owner, f32 x, f32 y, f32 z, f32 radius, f32 ext) {
    s32 num = D_8006196C;
    Node47 *node;
    Pln47 *planes;
    Hit47 *out;
    s32 n;
    Obj47 *self;
    f32 rad;

    obj = *(Obj47 **)((u8 *)owner + 0x64);
    D_80061A10 = obj;
    node = obj->nodes;
    n = obj->count;
    planes = obj->planes;
    out = &D_8005EA80[num];
    rad = radius;
    if (--n != -1) {
        self = obj;
        do {
        if (!(node->flags & 1)) {
            Pln47 *pl = &planes[node->plane];
            f32 da = pl->a * x;
            f32 db = pl->b * y;
            f32 dc = pl->c * z;
            if (__builtin_fabsf(pl->d + (da + db + dc)) < rad) {
                f32 rr = (f32)node->s.r * (f32)node->s.r;
                f32 dx = x - node->s.x;
                f32 dy = y - node->s.y;
                f32 dz = z - node->s.z;
                if (dx * dx + dy * dy + dz * dz < rr + ext) {
                    if (num >= 1000) {
                        break;
                    }
                    out->obj = self;
                    out->node = node;
                    out->owner = owner;
                    out++;
                    num++;
                }
            }
        }
        node++;
        } while (--n != -1);
    }
    D_8006196C = num;
}

void func_80235470(s32 arg0, f32 radius, void *owner) {
    Vec47 pos;
    Obj47 *obj;
    Sph47 *s;
    f32 ext, x, y, z, rr, dx, dy, dz;

    func_8023A048(arg0, &pos, (u8 *)owner + 0x34);
    obj = *(Obj47 **)((u8 *)owner + 0x64);
    s = &obj->s;
    ext = radius * radius * *(f32 *)0x2023AC;
    rr = (f32)s->r * (f32)s->r;
    x = pos.x;
    dx = s->x - x;
    y = pos.y;
    dy = s->y - y;
    z = pos.z;
    dz = s->z - z;
    { f32 xy = dx * dx + dy * dy;
    dz = xy + dz * dz;
    if (dz < rr + ext) {
        collect47(obj, owner, x, y, z, radius, ext);
    } }
}


