typedef struct { f32 x, y, z; } V3;
typedef struct { s16 kind; u8 pad_2[2]; f32 posX, posY, posZ; f32 param10; f32 param14; f32 param18; u8 colorR; u8 colorG; u8 colorB; u8 pad_1F; f32 prevX, prevY, prevZ; void *owner; s32 lastFrame; u8 pad_34[0x14]; f32 param48; u8 pad_4C[0x10]; } AttachedLight;
typedef struct { s32 state; u8 pad4[0xC]; V3 savedPos; u8 pad1C[0x10]; AttachedLight *lights[3]; } RiserState;
typedef struct { u8 pad0[0x24]; V3 pos; u8 pad30[0x3C]; RiserState *data; u8 pad70; s8 modelId; u8 pad72[8]; s16 triggerFlag; } Obj;
typedef struct { u8 pad0[8]; Obj *obj; } Actor;
s32 playSound(s32, void *, s32);
s32 find_free_entity_slot();
extern s32 gActiveModelId;
extern V3 gAttachedLightOffsets[];
extern char D_8002E008[];
extern void *gCurrentLevel;
extern s32 gFrameCount;
extern s32 gEntityPool;

/**
 * Actor-table update for a rising object and its three attached lights.
 * State 0 saves the object position; state 1 waits for triggerFlag, then
 * restores the saved position, plays a sound and enters state 2, which
 * rises along +Z until it passes the saved Z by a limit, then re-arms.
 * While in state 2 the three pool lights in data->lights are allocated on
 * demand, positioned at the object position plus their fixed offsets,
 * and stamped with the current frame.
 */
void update_rising_object_lights(Actor *actor) {
    Obj *obj = actor->obj;
    RiserState *data = obj->data;
    AttachedLight *light;
    s32 i;
    s32 freeSlot;
    f32 lightParam;

    switch (data->state) {
    case 0:
        data->savedPos = obj->pos;
        data->state = 1;
        obj->triggerFlag = 0;
        break;
    case 1:
        if (obj->triggerFlag == 1) {
            obj->pos = data->savedPos;
            data->state = 2;
            playSound(0x174, D_8002E008, 0);
        }
        break;
    case 2:
        obj->pos.z += gFrameDelta * *(f32 *)0x203914;
        if (*(f32 *)0x203918 < obj->pos.z - data->savedPos.z) {
            obj->triggerFlag = 0;
            data->state = 1;
        }
        break;
    }
    if (data->state == 2) {
        i = 0;
        (void)&lightParam;
        lightParam = *(f32 *)0x20391C;
        do {
            light = data->lights[i];
            if (obj->modelId == gActiveModelId && gEntityPool == *(s32 *)((u8 *)gCurrentLevel + 0x10)) {
                if (light == NULL || light->owner != actor) {
                    freeSlot = find_free_entity_slot();
                    if (freeSlot != -1) {
                        light = (AttachedLight *)(gEntityPool + freeSlot * 0x5C);
                        data->lights[i] = light;
                        light->owner = actor;
                        light->param48 = light->param18 = lightParam;
                        light->kind = 6;
                        light->param10 = *(f32 *)0x203920;
                        light->param14 = *(f32 *)0x203924;
                        light->colorR = 0xFF;
                        light->colorG = 0xFF;
                        light->colorB = 0xFF;
                        light->prevX = light->posX;
                        light->prevY = light->posY;
                        light->prevZ = light->posZ;
                    }
                }
                if (light != NULL) {
                    light->posX = obj->pos.x + gAttachedLightOffsets[i].x;
                    light->posY = obj->pos.y + gAttachedLightOffsets[i].y;
                    light->posZ = obj->pos.z + gAttachedLightOffsets[i].z;
                }
            }
            if (light != NULL) {
                light->lastFrame = gFrameCount + 1;
            }
            i++;
        } while (i < 3);
    }
}
