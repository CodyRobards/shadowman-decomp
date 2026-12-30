typedef struct { f32 x, y, z; } V_759FC;
typedef struct { u8 p0[0x16]; s16 a16; u8 p18[2]; s16 a1A; u8 p1C[4]; s16 a20; u8 p22[0x19]; u8 b3B; u8 b3C; u8 p3D[7]; s32 f44; s32 f48; u8 p4C[8]; u8 b54; u8 p55[0x14]; u8 b69; u8 p6A[6]; V_759FC v; } T_759FC;
typedef struct { s32 unk0; V_759FC v; u8 p10[0x24]; } E_759FC;
typedef struct { u8 p0[0x6C]; T_759FC *t; } O_759FC;
extern O_759FC *gBody;
extern T_759FC *gActor;
extern E_759FC *gNodes;
void commit_actor_attack(s32);
void send_actor_to_node(O_759FC *arg0, s32 arg1, s16 arg2) {
    u8 pad[0x50];
    O_759FC *saved = gBody;
    gBody = arg0;
    gActor = arg0->t;
    switch (gActor->b3B) {
    case 0:
    case 13:
    case 14:
        break;
    default:
        if (!(gActor->f48 & 0x800) && gActor->a20 == -1) {
            if (arg2 != 0) {
                E_759FC *e;
                E_759FC *base;
                gActor->f48 |= 0x80000;
                gActor->b69 = 0x64;
                base = gNodes;
                e = (E_759FC *)(arg2 * sizeof(E_759FC) + (s32)base);
                gActor->a16 = arg2;
                gActor->a1A = arg2;
                gActor->a20 = arg2;
                gActor->v.x = e->v.x;
                gActor->v.y = e->v.y;
                gActor->v.z = e->v.z;
                gActor->v.x = e->v.x;
                gActor->v.y = e->v.y;
                gActor->v.z = e->v.z;
                gActor->f44 |= 0x40;
                gActor->f48 |= 0x200;
                gActor->b3C = 3;
                commit_actor_attack(5);
                gActor->b54 = 1;
            }
        }
        gBody = saved;
        break;
    }
}
