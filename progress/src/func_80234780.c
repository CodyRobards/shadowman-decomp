void *func_80233CD8(s32, s32);
void func_80234A0C(void *, void *, void *, void *);
void func_8023A154(f32, f32, f32, void *, void *);
extern s32 gActiveModelId;
extern char D_8005E910[];
extern void *gActiveObject;
extern s32 gObjectList;
typedef struct { f32 x, y, z; } V780;
typedef struct { char pad0[0x24]; V780 pos; } O780;
typedef struct {
    V780 pos;
    char padC[0x24];
    V780 d;
    char pad3C[0x30];
    f32 mtx[9];
    char pad90[0x3C];
    f32 unkCC;
    f32 unkD0;
} S780;
extern S780 *gView;

void func_80234780(void) {
    V780 origin, a, b, c, d;
    O780 *obj;
    f32 s;
    f32 t;

    obj = func_80233CD8(gObjectList, gActiveModelId);
    s = 1.0f;
    gActiveObject = obj;
    gView->d.x = gView->pos.x - obj->pos.x;
    gActiveObject = obj;
    gView->d.y = gView->pos.y - obj->pos.y;
    gView->d.z = gView->pos.z - obj->pos.z;
    t = gView->unkD0 / gView->unkCC;
    origin.x = gView->d.x;
    origin.y = gView->d.y;
    origin.z = gView->d.z;
    func_8023A154(s, t, s, &a, gView->mtx);
    a.x += gView->d.x;
    a.y += gView->d.y;
    a.z += gView->d.z;
    func_8023A154(s, -t, s, &b, gView->mtx);
    b.x += gView->d.x;
    b.y += gView->d.y;
    b.z += gView->d.z;
    func_8023A154(-s, -t, s, &c, gView->mtx);
    c.x += gView->d.x;
    c.y += gView->d.y;
    c.z += gView->d.z;
    func_8023A154(-s, t, s, &d, gView->mtx);
    d.x += gView->d.x;
    d.y += gView->d.y;
    d.z += gView->d.z;
    func_80234A0C(&origin, &a, &b, D_8005E910);
    func_80234A0C(&origin, &c, &d, D_8005E910 + 0x28);
    func_80234A0C(&origin, &d, &a, D_8005E910 + 0x50);
    func_80234A0C(&origin, &b, &c, D_8005E910 + 0x78);
}
