typedef struct { s16 unk0[2]; s16 unk4; s16 count; s16 vtx; u16 first; } Row8023EB4C;
typedef struct { s16 unk0[3]; s16 unk6; s16 vtx; s16 unkA; u8 mtx[0x30]; } Child8023EB4C;
typedef struct { s32 unk0[2]; Row8023EB4C *rows; Child8023EB4C *children; } Model8023EB4C;
typedef struct { u8 b[0x40]; } Mtx8023EB4C;
typedef struct { u8 b[8]; } Elem8023EB4C;
typedef struct {
    char pad0[0x3E];
    s16 numRows;
    Mtx8023EB4C *mtx;
    s32 unk44;
    Model8023EB4C *model;
    Elem8023EB4C *src;
} Obj8023EB4C;
typedef struct { char pad0[0x28]; Elem8023EB4C *dst; } Dest8023EB4C;

void func_8023EA30(void *, void *, s32, void *);

void func_8023EB4C(Dest8023EB4C *arg0, Obj8023EB4C *obj)
{
    Mtx8023EB4C *mtx = obj->mtx;
    Model8023EB4C *model = obj->model;
    Elem8023EB4C *dst = arg0->dst;
    s32 i;
    Row8023EB4C *row = model->rows;

    for (i = 0; i < obj->numRows; i++, mtx++, row++) {
        u8 *child;
        s32 j;
        s32 n;
        s32 n2, v;

        func_8023EA30(&dst[row->vtx], mtx, row->unk4, &obj->src[row->vtx]);
        child = (u8 *)&model->children[row->first] + 0xC;
        n = row->count;
        j = 0;
        if (j < n) {
            u8 *matrix = child;
            loop_0: {
                j++;
                n2 = *(s16 *)(child - 6);
                v = *(s16 *)(child - 4);
                child += 0x3C;
                func_8023EA30(&dst[v], matrix, n2, &obj->src[v]);
                matrix = child;
            } if (j < n) { goto loop_0; }
        }
    }
}
