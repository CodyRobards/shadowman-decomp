typedef struct { u16 flagsWord; u8 pad02[0x10]; } ShapeEntity;
typedef struct { u8 pad00[0x14]; ShapeEntity *entities; u8 pad18[0x18]; u16 entityCount; } ShapeEntityList;
typedef struct { u8 pad00[0x64]; ShapeEntityList *shapeList; } ShapeEntityOwner;

/**
 * Activates every shape entity in the owner's shape list (pointed to at
 * owner+0x64: entity table at +0x14, count at +0x30). For each of the
 * 0x12-byte entities it rewrites the first word: the high byte is kept and
 * the low byte becomes (high byte & 0x7F) | 0x10, i.e. the entity's type
 * byte copied down with its active bit (0x10) set. Called from spawn_object
 * (when the record's flag bit 1 is set) and spawn_rotating_object_from_record.
 */
void activate_shape_entities(ShapeEntityOwner *owner) {
    ShapeEntityList *list = owner->shapeList;
    ShapeEntity *entity = list->entities;
    s32 i = 0;
    if (list->entityCount != 0) {
        do {
            i++;
            { u16 activatedByte = ((((u8 *)entity)[1] & 0x7F) | 0x10); u16 preserved = entity->flagsWord & 0xFF80; entity->flagsWord = preserved | activatedByte; }
            entity++;
        } while (i < list->entityCount);
    }
}
