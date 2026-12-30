typedef struct { char pad[0x16]; s16 a; s32 b; } S;
s32 move_node_to_list_tail();
extern s32 D_80074BA0;
extern s32 D_80074BA8;

void retire_actor(S *arg0) {
    s32 v;
    arg0->a = 0x10;
    if (arg0->b == 1) {
        v = D_80074BA0;
    } else {
        v = D_80074BA8;
    }
    move_node_to_list_tail(arg0, v);
}

