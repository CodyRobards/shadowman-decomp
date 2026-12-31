typedef struct {
    u8 pad00[0x18];
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 x24, y28, z2C;
    u8 pad30[4];
    u8 m34[4];
} Cam;

typedef struct {
    u8 pad00[4];
    f32 x, y, z;
    u8 pad10[0x34 - 0x10];
} Node;

typedef struct {
    u8 pad00[0x1A];
    s16 node;
    u8 pad1C[0x2C - 0x1C];
    u16 m2C;
    u8 pad2E[0x3B - 0x2E];
    u8 state;
    u8 pad3C[0x40 - 0x3C];
    u8 kind;
    u8 pad41[3];
    u32 flags;
    u8 pad48[0x5A - 0x48];
    s16 m5A;
    u8 pad5C[0x70 - 0x5C];
    f32 x70, y74, z78;
    u8 pad7C[0x90 - 0x7C];
    u16 m90;
    u8 pad92[2];
    u16 m94;
    u16 m96;
    u16 m98;
    u16 m9A;
    u8 pad9C[4];
    s16 mA0;
    u8 padA2[2];
    s16 mA4;
    s16 mA6;
    u8 padA8[2];
    s16 mAA;
    s16 mAC;
    s16 mAE;
    f32 xB0, yB4, zB8;
    f32 mBC;
    u8 padC0[4];
    f32 mC4;
    f32 vC8, vCC, vD0;
    u8 padD4[0x108 - 0xD4];
    s32 m108;
} Obj;

extern Obj *gActor;
extern Cam *gBody;
extern Node *gNodes;
extern S_D_80075568_Layout gCamera;
extern s32 gFixedSpotLightActive;
extern f32 D_8007B0F0;
extern f32 D_8007B0F4;
extern f32 gYawMatrix;
extern f32 D_80031C6C;

s32 randomNext(void);
void push_view_matrix(f32 *);
void pop_view_matrix(f32 *);
void buildYawMatrix(f32);
void buildZRotationMatrix(f32);
void transformVector(f32, f32, f32, f32 *, void *);
void set_actor_state(u8);
void turn_body_yaw(f32);
f32 absolute_yaw_difference(f32, f32);
f32 get_actor_range_or_sentinel(f32);
f32 get_actor_yaw_difference(void);
void handle_anim_state_2_and_start_sound(void);
void trigger_actor_reaction_once(void);
void playSound(s32, void *, s32);
void stop_sound(s32, void *);
u8 refresh_actor_line_of_sight_if_due(void);
f32 distance_within_radius(f32, f32, f32, f32, f32, f32, f32);
void apply_actor_damage(void);
void select_farthest_actor_node(void);
void update_actor_aim_timer(s32, void *);
void integrate_body_velocity(f32, f32, f32, f32);
void spawn_actor_effect_toward_camera(f32, f32, f32);
extern f32 fabsf(f32);
extern f64 fabs(f64);

typedef struct { f32 x, y, z; } Vec3;

void func_80279A60(void) {
    Vec3 pos;
    f32 node[3];
    f32 save[3];
    Obj *p;
    Cam *c;
    Node *n;
    Node *t;
    f32 a;
    f32 k;
    f32 d;
    f32 dx, dy, dz;
    f32 r;
    u8 arg;

    if (gActor->flags & 0x10000000) {
        return;
    }
    apply_actor_damage();
    gFixedSpotLightActive = 0;
    if (gActor->mA6 != 0) {
        gActor->mA6--;
    }
    if (--gActor->mAA <= 0) {
        gActor->mAA = randomNext() % 15 + 15;
        if (gBody->f18 > *(f32 *)0x2143F0) {
            gActor->mBC = *(f32 *)0x2143F4;
        }
        if (gBody->f18 < *(f32 *)0x2143F8) {
            gActor->mBC = *(f32 *)0x2143FC;
        }
    }
    if (!refresh_actor_line_of_sight_if_due()) {
        return;
    }
    if (gActor->m90 == 0) {
        gActor->m90 = 1;
        playSound(-1, &gBody->x24, 0);
    }
    if (gActor->kind == 0x33) {
        gFixedSpotLightActive = 1;
        transformVector(0.0f, 0.0f, 187.0f, &pos.x, gBody->m34);
        pos.x += gBody->x24;
        pos.y += gBody->y28 - *(f32 *)0x214400;
        pos.z += gBody->z2C;
        buildYawMatrix(gBody->f1C + *(f32 *)0x214404);
        buildZRotationMatrix(gBody->f20 + *(f32 *)0x214408);
        push_view_matrix(&gYawMatrix);
        pop_view_matrix(&D_80031C6C);
        *(Vec3 *)((u8 *)&D_80031C6C - 0x1C) = pos;
    }
    if (gActor->state != 0) {
        D_8007B0F0 = get_actor_range_or_sentinel(*(f32 *)0x21440C);
        if (gActor->mA6 < 0x33) {
            if (gActor->mA4 != 0) {
                gActor->mA4 = 0;
                playSound(-1, &gBody->x24, 0);
                gActor->m96 += 0x28;
            }
            if (gActor->m96 != 0) {
                gActor->m96--;
                if (gActor->m96 == 0 && gActor->m98 == 0) {
                    gActor->m98 = 1;
                }
                if (!(gActor->m96 & 3)) {
                    if (gActor->kind == 8) {
                        spawn_actor_effect_toward_camera(*(f32 *)0x214410, *(f32 *)0x214414, -310.0f);
                    } else {
                        spawn_actor_effect_toward_camera(*(f32 *)0x214418, *(f32 *)0x21441C, -187.0f);
                    }
                }
            }
        }
        gBody->f18 += gActor->mBC;
        if (gActor->mAE > 0) {
            if (gActor->mAC < gActor->mA0) {
                gActor->mAC += gActor->mAE;
            } else {
                gActor->mAC = gActor->mA0;
            }
        } else {
            if (gActor->mAC > -gActor->mA0) {
                gActor->mAC += gActor->mAE;
            } else {
                gActor->mAC = -gActor->mA0;
            }
        }
        if (gActor->m94 == 1 || gActor->m94 == 2) {
            a = get_actor_yaw_difference() + *(f32 *)0x214420;
            if (a < 0.0f) {
                a += *(f32 *)0x214424;
            }
            if (*(f32 *)0x214428 < a) {
                a -= *(f32 *)0x214428;
            }
            if (*(f32 *)0x21442C < a && a < *(f32 *)0x214430) {
                gActor->mAC = gActor->mAC * *(f32 *)0x214434;
                gActor->mAE = gActor->mAE * *(f32 *)0x214434;
            }
            turn_body_yaw(gActor->mAC);
        } else if (gActor->mAC != 0) {
            save[0] = gActor->x70;
            save[1] = gActor->y74;
            save[2] = gActor->z78;
            a = gBody->f1C;
            gActor->vD0 = *(f32 *)0x214438;
            d = fabs(gActor->mAC);
            if (d < absolute_yaw_difference(a, gActor->m2C)) {
                turn_body_yaw(gActor->mAC);
                return;
            }
        }
    }
    integrate_body_velocity(gActor->vC8, gActor->vCC, gActor->vD0, 0.93f);
    p = gActor;
    switch (p->state) {
    case 0:
        if (p->m9A == 0) {
            p->m9A = 1;
            node[0] = gNodes[p->node].x;
            node[1] = gNodes[p->node].y;
            node[2] = gNodes[p->node].z;
            p->vC8 = (node[0] - gBody->x24) * *(f32 *)0x21443C;
            p->vCC = (node[1] - gBody->y28) * *(f32 *)0x21443C;
            p->vD0 = (node[2] - gBody->z2C) * *(f32 *)0x21443C;
            stop_sound(p->m108, p);
            handle_anim_state_2_and_start_sound();
        }
        turn_body_yaw((randomNext() & 0xF) + 0xF);
        if (gBody->f18 < *(f32 *)0x214440) {
            gBody->f18 = gBody->f18 + *(f32 *)0x214444;
        }
        c = gBody;
        c->x24 += gActor->vC8;
        c->y28 += gActor->vCC;
        c->z2C += gActor->vD0;
        t = gNodes;
        n = (Node *)(gActor->node * sizeof(Node) + (s32)t);
        dx = n->x - c->x24;
        dy = n->y - c->y28;
        dz = n->z - c->z2C;
        if (fabsf(dx) + fabsf(dz) + fabsf(dy) < *(f32 *)0x214448 || c->y28 < n->y) {
            playSound(0x52, &c->x24, 0);
            trigger_actor_reaction_once();
            set_actor_state(1);
        }
        break;
    case 2:
        update_actor_aim_timer(0x14, p);
        break;
    case 0x14:
        gActor->mA0 = 6;
        gActor->mC4 = *(f32 *)0x21444C;
        select_farthest_actor_node();
        gActor->m94 = 0;
        gActor->vD0 = *(f32 *)0x214450;
        if (gActor->m96 != 0) {
            gActor->vD0 = 0.0f;
            gActor->vC8 = 0.0f;
        }
        gActor->x70 = gActor->xB0;
        gActor->y74 = gActor->yB4;
        gActor->z78 = gActor->zB8;
        r = distance_within_radius(gActor->xB0, gActor->yB4, gActor->zB8, gBody->x24, gBody->y28, gBody->z2C, *(f32 *)0x214454);
        k = *(f32 *)0x214458;
        D_8007B0F4 = r;
        if (r != k) {
                gActor->vD0 = 0.0f;
            gActor->vC8 = 0.0f;
            gActor->x70 = gCamera.pos.x;
            gActor->y74 = gCamera.pos.y;
            gActor->z78 = gCamera.pos.z;
            gActor->m94 = 2;
            gActor->mA0 = 6;
        }
        if (gActor->m94 != 0 || gActor->mA6 != 0) {
            if (gActor->mA6 != 0 || D_8007B0F0 != k) {
                gActor->m94 = 1;
                gActor->vD0 = 0.0f;
                gActor->x70 = gCamera.pos.x;
                gActor->y74 = gCamera.pos.y;
                gActor->z78 = gCamera.pos.z;
                gActor->mA0 = 2;
            }
                if (gActor->mA6 == 0 && (D_8007B0F4 == *(f32 *)0x21445C || D_8007B0F0 == *(f32 *)0x21445C)) {
                gActor->m94 = 0;
                gActor->mA0 = 6;
                gActor->vD0 = *(f32 *)0x214460;
                gActor->x70 = gActor->xB0;
                gActor->y74 = gActor->yB4;
                gActor->z78 = gActor->zB8;
            }
        }
        set_actor_state(2);
        break;
    case 0xE:
        p->m5A = 1;
        p->flags &= ~0x2000;
        set_actor_state(2);
        break;
    }
}
