typedef struct {
    u32 w0, w1;
} DisplayCommand20B14;

typedef struct {
    s16 x, y;
    s16 texWidth, texHeight;
    s16 width, height;
    s32 texture;
    s32 palette;
    u8 format, paletteType;
    u16 flags;
    u8 r, g, b, a;
} Sprite20B14;

typedef struct SpriteList20B14 {
    struct SpriteList20B14 *next;
    s16 unk04;
    s16 count;
} SpriteList20B14;

extern SpriteList20B14 *D_800569C0;
extern DisplayCommand20B14 *D_80056998;
extern s32 D_800569CC;

DisplayCommand20B14 *func_8021E344(s32);
DisplayCommand20B14 *func_802203FC(DisplayCommand20B14 *, Sprite20B14 *);
DisplayCommand20B14 *func_802206D4(DisplayCommand20B14 *, Sprite20B14 *);
DisplayCommand20B14 *func_80220028(DisplayCommand20B14 *, s32, s32, s32, s32, s32,
                                    f32, f32, f32, f32, f32, f32);

void func_80220B14(void) {
    DisplayCommand20B14 *dl;
    DisplayCommand20B14 *cmd_1;
    DisplayCommand20B14 *cmd_2;
    DisplayCommand20B14 *cmd_2_entry;
DisplayCommand20B14 *__repair_phase_cmd;
    DisplayCommand20B14 *cmd1;
DisplayCommand20B14 *__repair_phase_cmd1;
    DisplayCommand20B14 *cmd2;
DisplayCommand20B14 *__repair_phase_cmd2;
    SpriteList20B14 *list;
    s32 usePalette;
    s32 i;
    u32 temp;
    u32 w_e200;

    if (!D_800569C0) {
        return;
    }
    dl = func_8021E344(D_800569CC);
    if (!dl) {
        return;
    }
    {
        u32 w_e300;
        u32 w_5042;
        do { w_e200 = 0xE200001C; } while (0);
        w_5042 = 0x504240;
        w_e300 = 0xE3000C00;
        usePalette = 0;
        list = D_800569C0;
        cmd_1 = D_80056998++;
        temp = (u32)dl;
        cmd_1->w1 = temp;
        cmd1 = dl++;
        cmd_2_entry = dl++;
        cmd_1->w0 = 0xDE000000;
        cmd2 = dl++;
        cmd1->w0 = 0xE7000000;
        cmd1->w1 = 0;
        cmd_2_entry->w0 = w_e200;
        cmd_2_entry->w1 = w_5042;
        cmd2->w0 = w_e300;
        cmd2->w1 = 0;
    }
    while (list) {
        Sprite20B14 *sprite;
        sprite = (Sprite20B14 *)(list + 1);
        for (i = 0; i < list->count; i++, sprite++) {
            if (sprite->palette) {
                DisplayCommand20B14 *tile;
                DisplayCommand20B14 *load;
                DisplayCommand20B14 *lut;
                DisplayCommand20B14 *sync;
                u32 w_f5;
                if (!usePalette) {
DisplayCommand20B14 *cmd2_a1;
DisplayCommand20B14 *cmd1_a1;
DisplayCommand20B14 *cmd_2_a1;
cmd_2_a1 = dl++; do {
                    cmd1_a1 = dl++;
                    cmd_2_a1->w0 = 0xE7000000;
                    cmd1_a1->w0 = 0xE3001001;
                    cmd2_a1 = dl++;
                    usePalette = 1;
                    cmd_2_a1->w1 = 0;
                    cmd1_a1->w1 = 0x8000;
                    cmd2_a1->w0 = 0xE7000000;
                    cmd2_a1->w1 = 0;
} while (0);
}
                if (!sprite->paletteType) {
                    do { do { cmd1 = dl++; } while (0); } while (0);
                    cmd_2 = dl++;
                    do { do { tile = dl++; } while (0); } while (0);
                    w_f5 = 0xF5000100;
                    do { load = dl++; } while (0);
                    lut = dl++;
                    w_e200 = 0x0703C000;
                } else {
                    do { do { cmd1 = dl++; } while (0); } while (0);
                    cmd_2 = dl++;
                    do { tile = dl++; } while (0);
                    w_f5 = 0xF5000100;
                    load = dl++;
                    lut = dl++;
                    w_e200 = 0x073FC000;
                }
                sync = dl++;
                cmd1->w0 = 0xFD100000;
                cmd1->w1 = sprite->palette;
                cmd_2->w0 = 0xE8000000;
                cmd_2->w1 = 0;
                tile->w1 = 0x07000000;
                tile->w0 = w_f5;
                load->w0 = 0xE6000000;
                load->w1 = 0;
                lut->w0 = 0xF0000000;
                lut->w1 = w_e200;
                sync->w0 = 0xE7000000;
                sync->w1 = 0;
            } else if (usePalette) {
                DisplayCommand20B14 *cmd2_a2;
                DisplayCommand20B14 *cmd1_a2;
                DisplayCommand20B14 *cmd_2_a2;
                cmd_2_a2 = dl++;
                cmd1_a2 = dl++;
                cmd_2_a2->w0 = 0xE7000000;
                cmd_2_a2->w1 = 0;
                cmd1_a2->w0 = 0xE3001001;
                cmd2_a2 = dl++;
                usePalette = 0;
                cmd1_a2->w1 = 0;
                cmd2_a2->w0 = 0xE7000000;
                cmd2_a2->w1 = 0;
            }

            cmd_2 = dl++;
            cmd_2->w0 = 0xFA000000;
            cmd_2->w1 = ((u32)sprite->r << 24) | ((u32)sprite->g << 16) | ((u32)sprite->b << 8) | sprite->a;
            if (sprite->flags & 1) {
                if (sprite->flags & 2) {
                    dl = func_802206D4(dl, sprite);
                } else {
                    dl = func_802203FC(dl, sprite);
                }
            } else if (sprite->flags & 2) {
                s32 width;
                s32 texWidth;
                s32 height;
                s32 texHeight;
                width = sprite->width;
                texWidth = sprite->texWidth;
                height = sprite->height;
                texHeight = sprite->texHeight;
                dl = func_80220028(dl, sprite->paletteType, sprite->format, sprite->texture,
                                   width, sprite->height, (f32)sprite->x, (f32)sprite->y,
                                   (f32)(sprite->x + sprite->texWidth), (f32)(sprite->y + sprite->texHeight),
                                   (f32)width / texWidth, (f32)height / texHeight);
            } else {
                dl = func_80220028(dl, sprite->paletteType, sprite->format, sprite->texture,
                                   sprite->width, sprite->height, (f32)sprite->x, (f32)sprite->y,
                                   (f32)(sprite->x + sprite->width), (f32)(sprite->y + sprite->height),
                                   *(f32 *)0x200128, *(f32 *)0x200128);
            }
        }
        list = list->next;
    }

    if (usePalette) {
        __repair_phase_cmd = dl++;
        __repair_phase_cmd1 = dl++;
        __repair_phase_cmd->w0 = 0xE7000000;
        __repair_phase_cmd->w1 = 0;
        __repair_phase_cmd1->w0 = 0xE3001001;
        __repair_phase_cmd2 = dl++;
        __repair_phase_cmd1->w1 = 0;
        __repair_phase_cmd2->w0 = 0xE7000000;
        __repair_phase_cmd2->w1 = 0;
    }
    { DisplayCommand20B14 *end = dl++;
    end->w0 = 0xDF000000;
    end->w1 = 0; }
}

