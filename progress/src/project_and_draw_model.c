void draw_model_with_view_matrix();
void build_transition_display_lists();
void build_and_enqueue_model_display_list();
s32 transform_and_project_vertices();
extern s32 gLoadedObject;
extern u8 *gView;

typedef struct {
    char pad0[0x32];
    u16 m32;
    char pad34[8];
    u32 m3C;
} Rec;
typedef struct {
    char pad0[0x64];
    Rec *m64;
} Obj;

void project_and_draw_model(Obj *arg0, s32 arg1) {
    Rec *r = arg0->m64;
    s16 i;

    s32 res;
    f32 *p;

    if (gLoadedObject != 0) {
        if (r->m3C & 0x7F) {
            build_and_enqueue_model_display_list(arg0, r);
            return;
        }
        if (*(u16 *)((u8 *)r + 0x3C) & 4) {
            draw_model_with_view_matrix(arg0, arg1 & 0xFF);
            return;
        }
        for (i = 0; i < 0xC; i++) {
            p = (f32 *)(gView + i * 4);
            p[0xF] = p[0xF] * *(f32 *)0x200190;
        }
        res = transform_and_project_vertices(r, 0, arg0->m64->m32, arg1 & 0xFF);
        switch ((u32)res) {
        case 0:
            return;
        case 1:
            arg1 = 0;
            break;
        case 2:
            arg1 = 1;
            break;
        }
        build_transition_display_lists(arg0, arg1 & 0xFF);
    }
}

