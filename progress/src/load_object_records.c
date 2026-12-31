typedef struct {
    s32 flags;
    u8 pad4[0x2C];
    s32 type;
    s32 v[7];
} Scratch;

typedef struct { u8 pad[0x14]; s16 id; } Info88;
typedef struct { u8 pad[0x6C]; s32 f6C; u8 pad70[0x18]; Info88 *f88; } Owner;
typedef struct { s32 f0; s32 f4; } Node;

typedef struct {
    s32 kind;
    s32 flags;
    s32 f8;
    Owner *owner;
    Node *node;
    s32 type;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    u8 pad38[0x18];
} Record;

typedef struct {
    u8 pad0[8];
    Record *recs;
    u8 padC[4];
    s32 f10;
    s16 f14;
} Arg0;

s32 open_validated_stream(s32, s16);
s16 stream_read_s16(s32);
void read_stream_record(Scratch *, s32);
void set_mem(void *, s32, s32);
s32 find_nearest_object(Scratch *, Owner **);
void conditionally_activate_actor_flags(s32);
Node *find_matching_zone_trigger(Scratch *);
void create_record_task(Record *);
void close_stream(s32);
void update_record_field_from_previous_plus_constant(void *);
extern s32 gObjectRecordCount;
extern s32 gRecordTypeRemap[];
extern s32 gLevelId;
extern Record gObjectRecordTable[];

/**
 * Opens the validated stream named by desc (f10/f14) and appends its s16 count of object records to
 * gObjectRecordTable. Each streamed record is copied into a zeroed 0x50-byte slot with its nearest
 * owner, matching node, remapped type (gRecordTypeRemap) and v[0..6] fields; specials include type
 * 0x10/owner-id 0x206 forcing fields to 0x1E, level 0 marking orphan nodes 0x7F, kinds 4/5 attaching
 * the node to the owner and clearing it, and a second pass over type-12 records. Sets desc->recs to
 * the table, or leaves it NULL if the stream will not open.
 */
void load_object_records(Arg0 *desc) {
    Scratch streamRecord;
    Record *rec;
    s32 index;
    s32 stream;
    s32 kind;

    desc->recs = 0;
    stream = open_validated_stream(desc->f10, desc->f14);
    if (stream != 0) {
        index = gObjectRecordCount;
        gObjectRecordCount += stream_read_s16(stream);
        for (; index < gObjectRecordCount; index++) {
            read_stream_record(&streamRecord, stream);
            set_mem(&gObjectRecordTable[index], 0, 0x50);
            gObjectRecordTable[index].flags = streamRecord.flags;
            gObjectRecordTable[index].f8 = 0;
            kind = find_nearest_object(&streamRecord, &gObjectRecordTable[index].owner);
            gObjectRecordTable[index].kind = kind;
            if (gObjectRecordTable[index].owner != NULL && kind == 2) {
                conditionally_activate_actor_flags(gObjectRecordTable[index].owner->f6C);
            }
            gObjectRecordTable[index].node = find_matching_zone_trigger(&streamRecord);
            gObjectRecordTable[index].type = gRecordTypeRemap[streamRecord.type];
            gObjectRecordTable[index].f18 = streamRecord.v[0];
            gObjectRecordTable[index].f1c = streamRecord.v[1];
            gObjectRecordTable[index].f20 = streamRecord.v[2];
            gObjectRecordTable[index].f24 = streamRecord.v[3];
            gObjectRecordTable[index].f28 = streamRecord.v[4];
            gObjectRecordTable[index].f2c = streamRecord.v[5];
            gObjectRecordTable[index].f30 = streamRecord.v[6];
            gObjectRecordTable[index].f34 = streamRecord.v[6];
            if (streamRecord.type == 0x10 && gObjectRecordTable[index].owner != NULL && gObjectRecordTable[index].owner->f88->id == 0x206 && gObjectRecordTable[index].f30 != 0x1E) {
                gObjectRecordTable[index].f30 = 0x1E;
                gObjectRecordTable[index].f34 = 0x1E;
            }
            if (gLevelId == 0 && gObjectRecordTable[index].owner == NULL && gObjectRecordTable[index].node != NULL) {
                gObjectRecordTable[index].node->f4 = 0x7F;
            }
            if (gObjectRecordTable[index].node != NULL) {
                switch (gObjectRecordTable[index].kind) {
                case 4:
                    *(Node **)((u8 *)gObjectRecordTable[index].owner + 0x18) = gObjectRecordTable[index].node;
                    gObjectRecordTable[index].owner = NULL;
                    break;
                case 5:
                    *(Node **)((u8 *)gObjectRecordTable[index].owner + 0x14) = gObjectRecordTable[index].node;
                    gObjectRecordTable[index].owner = NULL;
                    break;
                default:
                    if (gObjectRecordTable[index].owner != NULL) {
                        create_record_task(&gObjectRecordTable[index]);
                        if (gObjectRecordTable[index].type == gRecordTypeRemap[13]) {
                            gObjectRecordTable[index].node->f0 |= 0x40;
                            gObjectRecordTable[index].flags |= 2;
                        }
                    }
                    break;
                }
            }
        }
        close_stream(stream);
        for (index = 0; index < gObjectRecordCount; index++) {
            rec = &gObjectRecordTable[index];
            if (rec->type == gRecordTypeRemap[12]) {
                update_record_field_from_previous_plus_constant(&rec->node[2]);
                if (rec->owner == NULL) {
                    rec->node->f4 = 0x7F;
                }
                rec->node->f0 |= 0x10;
            }
        }
        desc->recs = gObjectRecordTable;
    }
}
