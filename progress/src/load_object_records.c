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
void setMem(void *, s32, s32);
s32 find_nearest_object(Scratch *, Owner **);
void func_802749F8(s32);
Node *find_matching_node(Scratch *);
void create_record_task(Record *);
void close_stream(s32);
void func_80245D04(void *);
extern s32 gObjectRecordCount;
extern s32 D_8002D4CC[];
extern s32 gLevelId;
extern Record gObjectRecordTable[];

void load_object_records(Arg0 *arg0) {
    Scratch sp;
    Record *rec;
    s32 i;
    s32 h;
    s32 kind;

    arg0->recs = 0;
    h = open_validated_stream(arg0->f10, arg0->f14);
    if (h != 0) {
        i = gObjectRecordCount;
        gObjectRecordCount += stream_read_s16(h);
        for (; i < gObjectRecordCount; i++) {
            read_stream_record(&sp, h);
            setMem(&gObjectRecordTable[i], 0, 0x50);
            gObjectRecordTable[i].flags = sp.flags;
            gObjectRecordTable[i].f8 = 0;
            kind = find_nearest_object(&sp, &gObjectRecordTable[i].owner);
            gObjectRecordTable[i].kind = kind;
            if (gObjectRecordTable[i].owner != NULL && kind == 2) {
                func_802749F8(gObjectRecordTable[i].owner->f6C);
            }
            gObjectRecordTable[i].node = find_matching_node(&sp);
            gObjectRecordTable[i].type = D_8002D4CC[sp.type];
            gObjectRecordTable[i].f18 = sp.v[0];
            gObjectRecordTable[i].f1c = sp.v[1];
            gObjectRecordTable[i].f20 = sp.v[2];
            gObjectRecordTable[i].f24 = sp.v[3];
            gObjectRecordTable[i].f28 = sp.v[4];
            gObjectRecordTable[i].f2c = sp.v[5];
            gObjectRecordTable[i].f30 = sp.v[6];
            gObjectRecordTable[i].f34 = sp.v[6];
            if (sp.type == 0x10 && gObjectRecordTable[i].owner != NULL && gObjectRecordTable[i].owner->f88->id == 0x206 && gObjectRecordTable[i].f30 != 0x1E) {
                gObjectRecordTable[i].f30 = 0x1E;
                gObjectRecordTable[i].f34 = 0x1E;
            }
            if (gLevelId == 0 && gObjectRecordTable[i].owner == NULL && gObjectRecordTable[i].node != NULL) {
                gObjectRecordTable[i].node->f4 = 0x7F;
            }
            if (gObjectRecordTable[i].node != NULL) {
                switch (gObjectRecordTable[i].kind) {
                case 4:
                    *(Node **)((u8 *)gObjectRecordTable[i].owner + 0x18) = gObjectRecordTable[i].node;
                    gObjectRecordTable[i].owner = NULL;
                    break;
                case 5:
                    *(Node **)((u8 *)gObjectRecordTable[i].owner + 0x14) = gObjectRecordTable[i].node;
                    gObjectRecordTable[i].owner = NULL;
                    break;
                default:
                    if (gObjectRecordTable[i].owner != NULL) {
                        create_record_task(&gObjectRecordTable[i]);
                        if (gObjectRecordTable[i].type == D_8002D4CC[13]) {
                            gObjectRecordTable[i].node->f0 |= 0x40;
                            gObjectRecordTable[i].flags |= 2;
                        }
                    }
                    break;
                }
            }
        }
        close_stream(h);
        for (i = 0; i < gObjectRecordCount; i++) {
            rec = &gObjectRecordTable[i];
            if (rec->type == D_8002D4CC[12]) {
                func_80245D04(&rec->node[2]);
                if (rec->owner == NULL) {
                    rec->node->f4 = 0x7F;
                }
                rec->node->f0 |= 0x10;
            }
        }
        arg0->recs = gObjectRecordTable;
    }
}
