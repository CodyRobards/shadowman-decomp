typedef struct E { s32 a; s16 b; s16 pad; s32 c; } E;
s32 get_anim_track();
void func_80263C5C(E *e) {
    while (e->a != 0) {
        e->c = get_anim_track(e->a, e->b);
        e++;
    }
}

