typedef struct { f32 x, y, z; } V3;
typedef struct { u8 w[3]; } Weights80278900;
typedef struct { u8 unk0; u8 unk1; u8 pad2[2]; f32 x; f32 y; f32 z; u8 pad10[0x110]; Weights80278900 *weights; } Obj80278900;
typedef struct { s32 unk0; f32 m[9]; } G80075598;
extern G80075598 D_80075598;
extern char D_800314B0[];
extern char D_800314F4[];
extern char D_80031544[];
extern char D_80031594[];
extern char D_800315E4[];
extern char D_80031634[];
extern char D_80031678[];
extern char D_800316C8[];
extern char D_80031730[];
extern char D_800317F0[];
extern char D_80031840[];
extern char D_80031878[];
s32 is_actor_beyond_weapon_range(void);
s32 randomNext(void);
void append_candidate_entry(void *, char *, u16 *);
char *pick_random_candidate_entry(void *, void *, u16);
void transformVector(f32, f32, f32, void *, void *);

char *func_80278900(Obj80278900 *obj) {
    char *list[20];
    V3 dir;
    u16 count;
    u8 type;
    s32 total;
    u32 r;
    Weights80278900 *p;
    char *result;

    count = 0;
    if (obj->unk1 == 0) {
        return D_800317F0;
    }
    type = is_actor_beyond_weapon_range();
    p = obj->weights;
    total = p->w[0] + p->w[1] + p->w[2];
    r = randomNext() % total;
    if (r < p->w[0]) {
        switch (type) {
        case 0:
            append_candidate_entry(list, D_800314B0, &count);
            append_candidate_entry(list, D_800314F4, &count);
            append_candidate_entry(list, D_80031544, &count);
            append_candidate_entry(list, D_80031634, &count);
            append_candidate_entry(list, D_80031594, &count);
            append_candidate_entry(list, D_800315E4, &count);
            append_candidate_entry(list, D_800316C8, &count);
            break;
        case 1:
            append_candidate_entry(list, D_800316C8, &count);
            transformVector(0.0f, 0.0f, 1.0f, &dir, D_80075598.m);
            if (dir.x * obj->x + dir.z * obj->z < 0.0f || randomNext() % 8 == type) {
                append_candidate_entry(list, D_80031730, &count);
            }
            break;
        }
    } else if (r < p->w[0] + p->w[1]) {
        switch (type) {
        case 0:
            append_candidate_entry(list, D_80031678, &count);
            break;
        case 1:
            append_candidate_entry(list, D_80031678, &count);
            break;
        }
    } else if (r < p->w[0] + p->w[1] + p->w[2]) {
        append_candidate_entry(list, D_80031840, &count);
    }
    result = pick_random_candidate_entry(obj, list, count);
    if (result == NULL) {
        result = D_80031878;
    }
    return result;
}
