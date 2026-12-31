typedef struct { s32 x; f32 y; s32 z; } PlatformVec3;
typedef struct { f32 minX, maxX, minY, maxY, minZ, maxZ; } PlatformBounds;
typedef struct { u32 state; PlatformVec3 pos; f32 targetY; s32 offset; PlatformBounds bounds; } PlatformData;
typedef struct { u8 p0[0x24]; PlatformVec3 pos; u8 p30[0x3C]; PlatformData *data; u8 p70[0xA]; s16 triggered; } PlatformObject;
typedef struct { u8 p0[8]; PlatformObject *obj; } PlatformActor;
typedef struct { u8 p0[0x24]; f32 x; f32 y; f32 z; } CameraPoint;
extern CameraPoint gCamera;
extern void *gCollisionBoxListHead;
extern s32 gLevelId;
extern s32 gCameraPos;
extern PlatformActor *gActiveRisingPlatform;
void func_802534E0(PlatformActor *, PlatformBounds *);
void *create_list_head(void);
void *insert_new_object_node(void *, PlatformBounds *, s32, s32, s32);
s32 play_sound(s16 arg0, s32 arg1, s32 arg2);
s32 point_inside_box(f32, f32, f32, PlatformBounds *);

/**
 * Rising-platform actor update (called through a table).
 *
 * State 0 registers the platform's world bounds (func_802534E0,
 * now compute_object_world_bounds) and attaches its collision
 * object. State 1 records the platform position and arms it
 * (target height = current Y, offset cleared). State 2, when the
 * platform is triggered, chooses rise (3) or fall (4) toward
 * recorded Y + offset (playing sound 0xF0 on level 9). States 3/4
 * move the platform and its bounds by gFrameDelta until the target
 * height, recompute the bounds on arrival, and record this actor in
 * gActiveRisingPlatform while the camera point is inside the bounds.
 */
void update_rising_platform(PlatformActor *platform) {
    PlatformObject *platformObj = platform->obj;
    PlatformData *platformData = platformObj->data;

    switch (platformData->state) {
    case 0:
        func_802534E0(platform, &platformData->bounds);
        if (gCollisionBoxListHead == 0) {
            gCollisionBoxListHead = create_list_head();
        }
        insert_new_object_node(gCollisionBoxListHead, &platformData->bounds, 0, 0, 0);
        platformData->pos = platformObj->pos;
        platformData->state = 1;
        break;
    case 1:
        if (gLevelId != 0xE) {
            platformData->pos = platformObj->pos;
        }
        {
            f32 currentY = platformObj->pos.y;
            platformData->offset = 0;
            platformData->state = 2;
            platformData->targetY = currentY;
        }
        break;
    case 2:
        if (platformObj->triggered == 1) {
            platformData->targetY = platformData->pos.y + (f32)platformData->offset;
            if (platformObj->pos.y != platformData->targetY) {
                platformObj->triggered = 0;
                if (gLevelId != 0xE) {
                    platformData->pos = platformObj->pos;
                    platformData->state = (platformData->targetY > platformObj->pos.y) ? 3 : 4;
                    if (gLevelId == 9) {
                        play_sound(0xF0, (s32)&gCameraPos, 0);
                    }
                } else {
                    if (platformData->targetY > platformData->pos.y) {
                        platformData->state = 3;
                    } else {
                        platformData->state = 4;
                    }
                }
            }
        }
        break;
    case 3:
        platformObj->pos.y += gFrameDelta;
        platformData->bounds.maxY += gFrameDelta;
        if (platformObj->pos.y > platformData->targetY) {
            platformObj->pos.y = platformData->targetY;
            platformData->state = 1;
            func_802534E0(platform, &platformData->bounds);
        }
        if (point_inside_box(gCamera.x, gCamera.y - *(f32 *)0x203394, gCamera.z, &platformData->bounds)) {
            gActiveRisingPlatform = platform;
        }
        break;
    case 4:
        platformObj->pos.y -= gFrameDelta;
        platformData->bounds.maxY -= gFrameDelta;
        if (platformObj->pos.y < platformData->targetY) {
            platformObj->pos.y = platformData->targetY;
            platformData->state = 1;
            func_802534E0(platform, &platformData->bounds);
        }
        if (point_inside_box(gCamera.x, gCamera.y - *(f32 *)0x203394, gCamera.z, &platformData->bounds)) {
            gActiveRisingPlatform = platform;
        }
        break;
    }
}
