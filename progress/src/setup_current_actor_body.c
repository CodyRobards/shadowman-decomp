extern s32 gObjectTypeTable;
extern void *gActor;
s32 set_current_actor(void);
s32 restore_current_actor(void *);

/**
 * Installs the given actor body transform as the current body: set_current_actor (reached with the
 * body still in $a0) saves the previous body/actor and makes the body+0x6C actor current, the body
 * pointer and that actor's field at +0x10C are linked into gObjectTypeTable+0x30/+0x34, the actor's
 * flag bit7 at +0x44 is set and its field at +0x9C cleared, and the body's position (+0x24) is set to
 * the fixed triple at ROM 0x214C24 with its rotation (+0x18) zeroed, before the previous actor is
 * restored.
 */
void setup_current_actor_body(u8 *bodyTransform) {
    u8 *actor;
    u8 *objectTypeTable;
    f32 a, b, c;

    set_current_actor();
    objectTypeTable = (u8 *)&gObjectTypeTable;
    actor = gActor;
    a = *(f32 *)0x214C24;
    b = *(f32 *)0x214C28;
    c = *(f32 *)0x214C2C;
    do { *(u8 **)(objectTypeTable + 0x30) = bodyTransform;
    *(s32 *)(objectTypeTable + 0x34) = *(s32 *)(actor + 0x10C);
    *(s16 *)(actor + 0x9C) = 0;
    *(s32 *)(actor + 0x44) |= 0x80;
    *(f32 *)(bodyTransform + 0x24) = a;
    *(f32 *)(bodyTransform + 0x28) = b;
    *(f32 *)(bodyTransform + 0x2C) = c;
    *(s32 *)(bodyTransform + 0x18) = 0;
    *(s32 *)(bodyTransform + 0x1C) = 0;
    *(s32 *)(bodyTransform + 0x20) = 0; } while (0);
    restore_current_actor(actor);
}

