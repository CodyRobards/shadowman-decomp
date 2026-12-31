extern void set_mem(void *, int, int);
extern void transform_motion_point(int, int, void *, void *);
extern void forward_actor_sound_command(int, int, int);
extern int D_80072BC8;
extern int D_80072BCC;

/**
 * Effect-node update for the f10==0 case: when the node's mode byte at +0x16 is 1, transforms the zero
 * point through the motion object at ownerObject+0x10C using both per-slot transform indices (the
 * result is computed but not stored); otherwise forwards (4, node fields +0/+8) to the sound-node
 * handler.
 */
void update_effect_node_motion_or_sound(void *node, void *ownerObject) {
    int originPoint[4];
    int transformedPoint[4];
    int motionObject;

    if (*(unsigned char *)((char *)node + 0x16) == 1) {
        set_mem(originPoint, 0, 0xC);
        motionObject = *(int *)((char *)ownerObject + 0x10C);
        if (motionObject != 0) {
            transform_motion_point(motionObject, D_80072BC8, originPoint, transformedPoint);
            transform_motion_point(motionObject, D_80072BCC, originPoint, transformedPoint);
        }
    } else {
        forward_actor_sound_command(4, *(int *)((char *)node + 0), *(int *)((char *)node + 8));
    }
}

