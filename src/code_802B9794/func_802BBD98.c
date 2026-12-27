#include "common_code_802B9794.h"

typedef struct { f32 x, y, z; } Vec3_BD98;
typedef struct { u8 pad0[0x18]; u16 flags; } ModelInfo_BD98;
typedef struct { u8 pad0[0xC]; ModelInfo_BD98 *info; } Model_BD98;
typedef struct {
    u8 pad00[0xC];
    Vec3_BD98 motion;
    u8 pad18[4];
    f32 yaw;
    u8 pad20[4];
    Vec3_BD98 position;
    u8 pad30[0x58];
    Model_BD98 *model;
} Actor_BD98;
typedef struct { Actor_BD98 *actor; s32 active; s32 extra; } ActorSlot_BD98;
typedef struct { s32 enabled; u8 pad4[0x12]; s16 count; u8 pad18[8]; ActorSlot_BD98 slots[5]; } SlotList_BD98;
typedef struct { u8 pad0[0x370]; SlotList_BD98 list; } World_BD98;
typedef struct { u8 pad0[8]; s32 unk8; u8 padC[0xC]; s32 unk18; } Mode_BD98;
typedef struct { u8 pad0[0x78]; s32 hit; u8 pad7C[0x1C]; Model_BD98 *model; } Trace_BD98;
typedef struct { u8 pad0[0x22]; s16 unk22; } Anim_BD98;
typedef struct { f32 x, y; } Pair_BD98;

extern World_BD98 D_80044EB0;
extern s32 D_80044E90;
extern Mode_BD98 D_8002DBD0;
extern Trace_BD98 D_8006A510;
extern Anim_BD98 D_80075518;
extern Actor_BD98 D_80075568;
extern f32 D_8007BD94;
extern Vec3_BD98 D_8007BE08;
extern s32 D_8007BE30;
extern Actor_BD98 *D_8007BE7C;
void func_8023DF7C(void *, void *, s32, s32, s32, s32);
void func_802403D4(Vec3_BD98 *, Vec3_BD98 *, f32);
void func_802C8DBC(void);
double sqrt(double);
#define SQ(x) ((x) * (x))

void func_802BBD98(void)
{
    Vec3_BD98 oldPos;
    Vec3_BD98 testPos;
    Vec3_BD98 oldMotion;
    Actor_BD98 *player;
    Actor_BD98 *actor;
    SlotList_BD98 *list;
    s32 i;
    f32 dist;
    f32 moved;
    f32 angle;
    f32 yaw;

    if (!D_80044EB0.list.enabled || !D_80044EB0.list.count || D_80044E90) {
        return;
    }
    player = &D_80075568;
    list = &D_80044EB0.list;
    for (i = 0; i < 5; i++) {
        if (!list->slots[i].active) {
            return;
        }
        if (list->slots[i].actor == NULL) {
            continue;
        }
        actor = list->slots[i].actor;
        if (actor->model->info->flags & 2) {
            oldMotion = player->motion;
            player->motion.x = 0;
            player->motion.y = 0;
            player->motion.z = 0;
            if (D_8002DBD0.unk8 == 0) {
                if (D_8002DBD0.unk18 == 0) {
                    func_8023DF7C(player, &D_80075518, 0x53, 0xA, 0x19, 2);
                } else {
                    func_8023DF7C(player, &D_80075518, 0x55, 0xA, 0x19, 2);
                }
            } else if (D_8002DBD0.unk18 == 0) {
                func_8023DF7C(player, &D_80075518, 0x54, 0xA, 0x19, 2);
            }
            dist = sqrt(SQ(player->position.x - actor->position.x) + SQ(player->position.y - actor->position.y) + SQ(player->position.z - actor->position.z));
            yaw = actor->yaw;
            angle = player->yaw - yaw;
            while (angle < 0.0f) {
                angle += 360.0f;
            }
            while (angle >= 360.0f) {
                angle -= 360.0f;
            }
            if (angle > 90.0f && angle < 270.0f) {
                D_8007BE30 = -1;
                player->yaw = actor->yaw + 180.0f;
            } else {
                D_8007BE30 = 1;
                player->yaw = actor->yaw;
            }
            D_8007BD94 = dist;
            D_8007BE7C = actor;
            oldPos = player->position;
            func_802C8DBC();
            D_8007BE08.x = player->position.x - oldPos.x;
            D_8007BE08.y = player->position.y - oldPos.y;
            D_8007BE08.z = player->position.z - oldPos.z;
            moved = SQ(D_8007BE08.x) + SQ(D_8007BE08.z);
            if (moved > 10000.0f) {
                D_8007BD94 = -dist;
                D_8007BE7C = actor;
                func_802C8DBC();
                D_8007BE08.x = player->position.x - oldPos.x;
                D_8007BE08.y = player->position.y - oldPos.y;
                D_8007BE08.z = player->position.z - oldPos.z;
                if (moved < SQ(D_8007BE08.x) + SQ(D_8007BE08.z)) {
                    D_8007BD94 = dist;
                    D_8007BE7C = actor;
                    func_802C8DBC();
                    D_8007BE08.x = player->position.x - oldPos.x;
                    D_8007BE08.y = player->position.y - oldPos.y;
                    D_8007BE08.z = player->position.z - oldPos.z;
                }
                if (SQ(D_8007BE08.x) + SQ(D_8007BE08.z) > 250000.0f) {
                    D_8007BE7C = NULL;
                    func_8023DF7C(player, &D_80075518, 0x12, 0xA, 0x19, 2);
                    D_80075518.unk22 = 0x4A;
                    player->position = oldPos;
                    player->motion = oldMotion;
                    return;
                }
            }
            func_802403D4(&oldPos, &D_80075568.position, 1.0f);
            if (D_8006A510.hit) {
                D_8007BE7C = NULL;
                func_8023DF7C(&D_80075568, &D_80075518, 0x12, 0xA, 0x19, 2);
                D_80075518.unk22 = 0x4A;
                D_80075568.position = oldPos;
                return;
            }
            testPos = D_80075568.position;
{ f32 y = testPos.y + 127.0f; testPos.x += 2.0f; testPos.z += 2.0f; testPos.y = y + 150.0f; }
            func_802403D4(&D_80075568.position, &testPos, 5.0f);
            if (!D_8006A510.hit || D_8006A510.model != D_8007BE7C->model) {
                D_8007BE7C = NULL;
                func_8023DF7C(player, &D_80075518, 0x12, 0xA, 0x19, 2);
                D_80075518.unk22 = 0x4A;
                D_80075568.position = oldPos;
            }
            return;
        }
    }
}
