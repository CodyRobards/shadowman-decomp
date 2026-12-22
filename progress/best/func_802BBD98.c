typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad00[0xC];
    Vec3 savedMotion;
    u8 pad18[4];
    f32 yaw;
    u8 pad20[4];
    Vec3 position;
    u8 pad30[0x58];
    void *model;
} Actor;

typedef struct {
    Actor *actor;
    s32 active;
    s32 extra;
} ActorSlot;

struct S_D_80044EB0 {
    u8 pad00[0x370];
    s32 enabled;
    u8 pad374[0x12];
    s16 count;
    u8 pad388[8];
    ActorSlot slots[5];
};

extern S_D_80044EB0 D_80044EB0;
extern s32 D_80044E90;
extern s32 D_8002DBD0[];
extern u8 D_8006A510[];
extern u8 D_80075518[];
extern Actor D_80075568;
extern Vec3 D_8007558C;
extern f32 D_8007BD94;
extern Vec3 D_8007BE08;
extern s32 D_8007BE30;
extern Actor *D_8007BE7C;

extern void func_8023DF7C(void *, void *, s32, s32, s32, s32);
extern void func_802403D4(Vec3 *, Vec3 *, f32);
extern void func_802C8DBC(void);
extern double sqrt(double);

#define F32(addr) (*(f32 *)(addr))
#define S32(base, offset) (*(s32 *)((u8 *)(base) + (offset)))

void func_802BBD98(void)
{
    u8 *__base_D_8006A510;
Actor * __repair_argument_pointer;
    Vec3 originalPosition;
    Vec3 testPosition;
    Vec3 originalMotion;
    struct SlotCursor { u8 pad[0x20]; ActorSlot slot; } *slot;
    Actor *actor;
    Actor *player;
    u8 *anim;
    s32 *mode;
    s32 i;
    s32 duration;
    s32 flags;
    f32 turn;
    f32 angle;
    f32 radius;
    f32 originalDistance;


    if (!D_80044EB0.enabled || !D_80044EB0.count || D_80044E90) {
        return;
    }

    i = 0;
    mode = D_8002DBD0;
    { do { duration = 0x19; } while (0); }
    flags = 2;
    turn = F32(0x217FF4);
    player = &D_80075568;
    slot = (struct SlotCursor *)((u8 *)&D_80044EB0 + 0x370);
    do {
        if (!((struct SlotCursor *)((u8 *)slot + i * 0xC))->slot.active) {
            return;
        }
        actor = ((struct SlotCursor *)((u8 *)slot + i * 0xC))->slot.actor;
        if (actor != NULL &&
            (*(u16 *)((u8 *)*(void **)((u8 *)actor->model + 0xC) + 0x18) & 2)) {
            originalMotion = player->savedMotion;
            player->savedMotion.x = 0;
            player->savedMotion.y = 0;
            player->savedMotion.z = 0;
            if (mode[2] == 0) {
                if (mode[6] == 0) {
                    func_8023DF7C(player, D_80075518, 0x53, 0xA, duration, flags);
                } else {
                    func_8023DF7C(player, D_80075518, 0x55, 0xA, duration, flags);
                }
            } else if (mode[6] == 0) {
                func_8023DF7C(player, D_80075518, 0x54, 0xA, duration, flags);
            }

            {
            f32 dx, dy, dz;
            dx = player->position.x - actor->position.x;
            dy = player->position.y - actor->position.y;
            dz = player->position.z - actor->position.z;
            angle = player->yaw - actor->yaw;
            radius = (f32)sqrt((f64)(dx * dx + dy * dy + dz * dz));
            }
            while (angle < 0.0f) {
                angle += turn;
            }
            while (angle >= turn) {
                angle -= turn;
            }
            if (F32(0x217FF8) < angle && angle < F32(0x217FFC)) {
do {
                angle = actor->yaw + F32(0x218000);
                D_8007BE30 = -1;
            
player->yaw = angle;
} while (0);
} else {
                angle = actor->yaw;
                D_8007BE30 = 1;
            
player->yaw = angle;
}
            D_8007BD94 = radius;
            D_8007BE7C = actor;
            originalPosition = player->position;
            func_802C8DBC();
            {
            f32 dx, dz;
            dx = player->position.x - originalPosition.x;
            dz = player->position.z - originalPosition.z;
            D_8007BE08.x = dx;
            originalDistance = dx * dx + dz * dz;
            D_8007BE08.z = dz;
            D_8007BE08.y = player->position.y - originalPosition.y;
            }
            if (F32(0x218004) < originalDistance) {
                f32 dx, dz;
                D_8007BD94 = -radius;
                D_8007BE7C = actor;
                func_802C8DBC();
                dx = player->position.x - originalPosition.x;
                dz = player->position.z - originalPosition.z;
                D_8007BE08.x = dx;
                D_8007BE08.z = dz;
                D_8007BE08.y = player->position.y - originalPosition.y;
                if (originalDistance < dx * dx + dz * dz) {
                    D_8007BD94 = radius;
                    D_8007BE7C = actor;
                    func_802C8DBC();
                    D_8007BE08.x = player->position.x - originalPosition.x;
                    D_8007BE08.y = player->position.y - originalPosition.y;
                    D_8007BE08.z = player->position.z - originalPosition.z;
                }
                if (F32(0x218008) < D_8007BE08.x * D_8007BE08.x + D_8007BE08.z * D_8007BE08.z) {
                    D_8007BE7C = NULL;
                    func_8023DF7C(__repair_argument_pointer, D_80075518, 0x12, 0xA, duration, flags);
                    *(s16 *)(D_80075518 + 0x22) = 0x4A;
                    player->position = originalPosition;
                    player->savedMotion = originalMotion;
                    return;
                }
            }
            func_802403D4(&originalPosition, &D_8007558C, 1.0f);
            __base_D_8006A510 = D_8006A510;
            if (S32(__base_D_8006A510, 0x78) != 0) {
                D_8007BE7C = NULL;
                func_8023DF7C((u8 *)&D_8007558C - 0x24, D_80075518, 0x12, 0xA, duration, flags);
                *(s16 *)(D_80075518 + 0x22) = 0x4A;
                D_8007558C = originalPosition;
                return;
            }
            testPosition = D_8007558C;
            testPosition.y += F32(0x21800C);
            testPosition.x += F32(0x218010);
            testPosition.z += F32(0x218010);
            testPosition.y += F32(0x218014);
            func_802403D4(&D_8007558C, &testPosition, 5.0f);
            if (S32(__base_D_8006A510, 0x78) == 0 ||
                *(void **)(__base_D_8006A510 + 0x98) != D_8007BE7C->model) {
                D_8007BE7C = NULL;
                func_8023DF7C(__repair_argument_pointer, D_80075518, 0x12, 0xA, duration, flags);
                *(s16 *)(D_80075518 + 0x22) = 0x4A;
                D_8007558C = originalPosition;
            }
            return;
        }
        i++;
    } while (i < 5);
}
