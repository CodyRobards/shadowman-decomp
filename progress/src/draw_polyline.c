typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} PolylinePoint;
typedef struct
{
  u32 count;
  u32 unk4;
  PolylinePoint pts[1];
} PolylinePointList;
typedef struct
{
  u8 pad0[0xC];
  PolylinePointList *list;
  u8 pad10[0x1C];
  f32 lifeTotal;
  f32 lifeRemaining;
  f32 animPhase;
} PolylineRecord;
void draw_line(PolylinePoint *, PolylinePoint *, f32, s32, s32, s32, s32, u8 *);
s32 acquire_object(s32);
extern s32 gLoadedObject;

/**
 * Draws a polyline through the record's point list: one camera-facing
 * quad segment (draw_line) per pair of consecutive points, half-width
 * fading from 0x40 along the list, in a grey colour scaled by
 * lifeRemaining/lifeTotal. The texture frame mode is 0 for the first
 * segment, 3 for the last, and alternates 1/2 (from animPhase + index)
 * in between. Does nothing without a list or if object 0x26 fails to load.
 */
void draw_polyline(PolylineRecord *record)
{
    u8 dead_count_0 = 0;
    u8 dead_count_1 = 0;
    u8 dead_count_2 = 0;
    u8 dead_count_3 = 0;
    u8 dead_count_4 = 0;
    u8 color[4];
    PolylinePointList *list = record->list;
    u32 i;
    f32 temp;

    if (list == NULL) {
        return;
    }
    gLoadedObject = acquire_object(0x26);
    if (gLoadedObject == 0 || list->count == 0) {
        return;
    }
    temp = record->lifeTotal;
    if (temp == 0.0f) {
        color[0] = color[1] = color[2] = color[3] = 0;
    } else {
        f32 v = (record->lifeRemaining / record->lifeTotal) * *(const f32 *)0x21675C;
        f32 limit = *(const f32 *)0x216760;
        u32 converted;
        if (!(limit <= v)) {
            converted = (s32)v;
        } else {
            converted = (s32)(v - limit) | 0x80000000;
        }
        color[0] = color[1] = color[2] = color[3] = converted;
    }

    i = 0;
    if (i < list->count - 1) {
        f32 limit = *(const f32 *)0x216764;
        u32 negBit = 0x80000000;
        do {
            u32 mode;
            if (i == 0) {
                mode = 0;
            } else if (i == list->count - 2) {
                mode = 3;
            } else {
                f32 value = record->animPhase;
                if (!(limit <= value)) {
                    mode = (s32)value;
                    mode += i;
                } else {
                    mode = (s32)(value - limit);
                    mode |= negBit;
                    mode += i;
                }
                mode &= 1;
                mode++;
            }
            {
                PolylinePoint *p0 = &list->pts[i];
                PolylinePoint *p1 = &list->pts[i + 1];
                s32 weight = 0x40 - ((i << 6) / list->count);
                f64 weightDouble = weight;

                if (weight < 0) {
                    weightDouble += *(const f64 *)0x216768;
                } else {
                    dead_count_0++;
                }
                draw_line(p0, p1,
                              (f32)weightDouble, mode, 0xFF, 0x46, 0, color);
            }
            i++;
            dead_count_1++;
            dead_count_2++;
            dead_count_3++;
            dead_count_4++;
        } while (i < list->count - 1);
    }
}
