extern s32 gObjectTypeTable;
extern void *gActor;
s32 set_current_actor(void);
s32 restore_current_actor(void *);

void setup_current_actor_body(u8 *arg0) {
    u8 *p;
    u8 *g;
    f32 a, b, c;

    set_current_actor();
    g = (u8 *)&gObjectTypeTable;
    p = gActor;
    a = *(f32 *)0x214C24;
    b = *(f32 *)0x214C28;
    c = *(f32 *)0x214C2C;
    do { *(u8 **)(g + 0x30) = arg0;
    *(s32 *)(g + 0x34) = *(s32 *)(p + 0x10C);
    *(s16 *)(p + 0x9C) = 0;
    *(s32 *)(p + 0x44) |= 0x80;
    *(f32 *)(arg0 + 0x24) = a;
    *(f32 *)(arg0 + 0x28) = b;
    *(f32 *)(arg0 + 0x2C) = c;
    *(s32 *)(arg0 + 0x18) = 0;
    *(s32 *)(arg0 + 0x1C) = 0;
    *(s32 *)(arg0 + 0x20) = 0; } while (0);
    restore_current_actor(p);
}

