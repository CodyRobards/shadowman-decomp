void transform_vector(f32, f32, f32, f32 *, void *);
void turn_body_yaw(f32);
void move_actor(f32, f32, f32, s32);
extern void *gBody;
extern void *gActor;
typedef struct {
    u8 pad[12];
    f32 x, y, z;
} BodyHeadingOffsets;
/**
 * Moves the actor along its body heading by the given distance.
 * The direction (0, 0, distance) is transformed by the matrix at
 * gBody+0x34; the resulting x/z offsets are stored into the offsets at
 * gBody+0xC/+0x14 (y is left unchanged) and passed with the existing y to
 * move_actor with anim flags 0x10. If the byte at gActor+0x39 is set after
 * the move, the body yaw is turned by the ROM float constant at 0x2156B0.
 */
void move_actor_along_body_heading(f32 distance)
{
    f32 headingOffset[3];
    BodyHeadingOffsets *bodyOffsets;

    transform_vector(0.0f, 0.0f, distance, headingOffset, (char *)gBody + 0x34);
    bodyOffsets = gBody;
    bodyOffsets->x = headingOffset[0];
    move_actor(bodyOffsets->x, bodyOffsets->y, bodyOffsets->z = headingOffset[2], 0x10);
    if (*(u8 *)((char *)gActor + 0x39)) {
        turn_body_yaw(*(f32 *)(uintptr_t)0x2156B0);
    }
}
