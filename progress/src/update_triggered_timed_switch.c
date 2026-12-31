typedef struct {
    u32 state;
    f32 timer;
} Data8025B2F0;

typedef struct {
    u8 pad0[0x24];
    u8 pos[0x44];
    s32 *flag;
    Data8025B2F0 *data;
    u8 pad70[0xA];
    s16 unk7A;
} Obj8025B2F0;

typedef struct {
    u8 pad0[8];
    Obj8025B2F0 *obj;
} Arg8025B2F0;

void play_sound(s32, void *, s32);
extern s32 D_8002D4B4;
extern f32 gFrameDelta;

/**
 * Update a triggered, timed switch object: state 0 drives its output flag low and, on trigger flag 3
 * with D_8002D4B4==1, plays sound -1 and enters state 1; state 1 drives the flag high and, on trigger
 * 3 with D_8002D4B4==0, enters timed state 2; state 2 counts down by gFrameDelta and on expiry plays
 * sound 0x1D2 and returns to state 0.
 */
void update_triggered_timed_switch(Arg8025B2F0 *entry) {
    Obj8025B2F0 *obj = entry->obj;
    Data8025B2F0 *data = obj->data;
    s32 *flag = obj->flag;

    switch (data->state) {
    case 0:
        *flag = 0;
        if (obj->unk7A == 3) {
            obj->unk7A = 0;
            if (D_8002D4B4 == 1) {
                play_sound(-1, obj->pos, 0);
                data->state = 1;
            }
        }
        break;
    case 1:
        *flag = 1;
        if (obj->unk7A == 3) {
            obj->unk7A = 0;
            if (D_8002D4B4 == 0) {
                data->state = 2;
                data->timer = *(f32 *)0x203A04;
            }
        }
        break;
    case 2:
        if (obj->unk7A == 3) {
            obj->unk7A = 0;
            if (D_8002D4B4 == 1) {
                data->state = 1;
            }
        } else {
            data->timer -= gFrameDelta;
            if (data->timer < 0.0f) {
                play_sound(0x1D2, obj->pos, 0);
                data->state = 0;
            }
        }
        break;
    }
}

