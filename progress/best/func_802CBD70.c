typedef struct { f32 x, y, z, w; } Vt;
typedef struct { u8 pad0[0x1C]; Vt *verts; } Mdl;
typedef struct { u8 pad0[0x34]; f32 m[3][3]; u8 pad58[0x30]; s32 unk88; } Obj;
typedef struct { u8 pad0[8]; u16 idx; } Pt;
typedef struct { Mdl *mdl; Obj *obj; Pt *pt; } Ent;
struct S_D_80044EB0 { u8 pad0[0x16]; s16 unk16; u8 pad18[4]; Ent ent[5]; };
extern S_D_80044EB0 D_80044EB0;
extern Mdl *D_80061A10;
extern s16 D_80075546;
void func_802CBBA8(void);

void func_802CBD70(void) {
    S_D_80044EB0 *s = &D_80044EB0;
    f32 vec[3];
    f32 h;
    s32 i;
    Mdl *mdl;
    Pt *pt;
    Obj *obj;
    Vt *v;
    s32 temp;

    if (s->unk16 != 0 && D_80075546 >= 0x29) {
        func_802CBBA8();
    }
    for (i = 0; i < 5; i++) {
        mdl = s->ent[i].mdl;
        if (mdl == (Mdl *)-1) {
            break;
        }
        pt = s->ent[i].pt;
        if (pt == NULL) {
            continue;
        }
        obj = s->ent[i].obj;
        temp = obj->unk88;
        if (obj == NULL) {
            continue;
        }
        if (temp == 0) {
do {
            h = mdl->verts[pt->idx].y;
            D_80061A10 = mdl;
} while (0);
} else {
            v = &mdl->verts[pt->idx];
            D_80061A10 = mdl;
            if (v == NULL) {
                continue;
            }
            {
                f32 *m = &s->ent[i].obj->m[0][0];
                f32 x = v->x, y = v->y, z = v->z;
                vec[0] = x * m[0] + y * m[1] + z * m[2];
                vec[1] = x * m[3] + y * m[4] + z * m[5];
                vec[2] = x * m[6] + y * m[7] + z * m[8];
            }
            h = vec[1];
        }
        if (h < *(f32 *)0x2186E4) {
            func_802CBBA8();
            break;
        }
    }
}
