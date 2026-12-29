typedef struct { u8 pad0[0x44]; s32 flags; s32 flags2; u8 pad4C[8]; u8 b54; u8 pad55[0x17]; f32 f6C; u8 pad70[0x44]; s32 fB4; s32 fB8; s32 padBC; s32 fC0; s32 padC4; s32 fC8; } P8ABE0;
extern P8ABE0 *gActor;
void turn_body_yaw(f32);
void func_8028ABE0(void) {
 gActor->flags &= ~0x400;
 gActor->fB4 = 0; gActor->fB8 = 0; gActor->fC0 = 0; gActor->fC8 = 0;
 gActor->f6C = -1.0f;
 gActor->b54 = 0;
 gActor->flags |= 0x80;
 gActor->flags &= ~0x10000;
 gActor->flags &= ~0x10;
 gActor->flags |= 0x8000002;
 gActor->flags &= ~0x40000;
 gActor->flags2 |= 0x1000;
 gActor->flags &= ~0x1000000;
 turn_body_yaw(180.0f);
}
