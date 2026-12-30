typedef struct { s8 a, b, c; } T3;
extern T3 D_2D70E0;
extern u8 menuLanguage;
extern void mark_object_finished(void *);
extern s32 get_selected_index(s32);

void func_802DAB7C(void *arg0) {
    T3 buf = D_2D70E0;
    u8 i = get_selected_index(*(s32 *)((u8 *)arg0 + 0x28)) - 1;
    menuLanguage = ((s8 *)&buf)[i];
    mark_object_finished(arg0);
}

