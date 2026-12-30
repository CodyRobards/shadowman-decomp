typedef struct { char pad[0x2C]; u16 s2C; char pad2[0xE]; u8 b3B; char pad3[4]; s32 f44; char pad4[0x28]; f32 x70, x74, x78; char pad5[0x1C-0x14+0x0]; } X;
typedef struct { char pad[0x24]; f32 a, b, c; } Y;
typedef struct { char pad[0x1C]; f32 v; } Z;
extern f32 get_actor_yaw_difference();
extern void commit_actor_attack(u8);
extern void absolute_yaw_difference(f32, f32);
extern void turn_body_yaw(f32);
extern Z *gBody;
extern Y gCamera;
extern char *gActor;

void start_attack_turn_if_yaw_off_target(void) {
    f32 t = get_actor_yaw_difference();
    if (t < *(f32 *)0x214260 || *(f32 *)0x214264 < t) {
        char *p = gActor;
        *(s32 *)(p + 0x44) |= 0x40;
        *(f32 *)(p + 0x70) = gCamera.a;
        *(f32 *)(p + 0x74) = gCamera.b;
        *(f32 *)(p + 0x78) = gCamera.c;
        commit_actor_attack(*(u8 *)(p + 0x3B));
        absolute_yaw_difference(gBody->v, (f32)*(u16 *)(gActor + 0x2C));
        turn_body_yaw((f32)*(s8 *)(gActor + 0x5C));
    }
}

