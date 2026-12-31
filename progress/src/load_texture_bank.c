typedef struct {
    u8 type;
    u32 flag : 1;
    u32 unk : 7;
    s16 index;
    u8 width;
    u8 height;
    u32 wflag : 1;
    u32 wlog : 7;
    u32 hflag : 1;
    u32 hlog : 7;
    u8 *palette;
    union {
        s32 offset;
        u8 *data;
    } image;
} ImageEntry;

s32 alloc_zeroed_block(s32, s32, s32);
s32 mem_block_alloc_zeroed(s32, s32, s32);
s32 stream_seek_to(s32 *, s32, s32);
s32 read_stream_bytes(void *, s32, s32, s32 *);
s32 stream_read_byte(s32 *);
s8 *set_mem(s8 *, s8, s32);
s32 texture_size_to_log2(s32);
u16 decode_texture(s32 *, ImageEntry *);
void rotate_indexed_texture_pixels_ccw(u8 *);
void rotate_indexed_texture_pixels_180(u8 *);
void rotate_indexed_texture_pixels_cw(u8 *);
void mirror_indexed_texture_horizontally(u8 *);
void mirror_indexed_texture_vertically(u8 *);
void roll_indexed_texture_pixels_horizontally(ImageEntry *, u8);
void roll_indexed_texture_rows(ImageEntry *, u8);
void rotate_texture_pixels_ccw(u8 *);
void rotate_texture_pixels_180(u8 *);
void rotate_texture_pixels(u8 *);
void mirror_texture_pixels_horizontally(u8 *);
void mirror_texture_pixels_vertically(u8 *);
void free_texture_heap_slots_for_owner(s32);
s32 alloc_zeroed_memory(s32);

extern u32 gTextureBankEntryCount;
extern s32 gTextureBanksLoaded;
extern s32 gTextureBankBytesTotal;
extern s32 *gTextureBankStream;
extern s32 gTexRawBuf;
extern s32 gTextureRollScratch;
extern s32 gRotatedTextureScratch;
extern s32 gTextureRotationScratch;
extern s32 gTexPalBuf;

#define READ_IMAGE_SIZE(entry, stream, temp, widthMask)                  \
    (temp) = stream_read_byte(stream);                                    \
    (entry)->width = (temp) & 0x7F;                         \
    (entry)->wflag = (temp) >> 7;                                      \
    (temp) = stream_read_byte(stream);                                    \
    (entry)->height = (temp) & 0x7F;                        \
    (entry)->hflag = (temp) >> 7

#define READ_INDEXED_LINK(entry, stream, temp, widthMask, withHeader)    \
    fileLink = (entry)->image.offset;                                  \
    stream_seek_to(stream, fileLink, 0);                                 \
    READ_IMAGE_SIZE(entry, stream, temp, widthMask);                    \
    if (withHeader) {                                                  \
        fileLink += 4;                                                 \
        stream_seek_to(stream, fileLink, 0);                             \
    }                                                                 \
    read_stream_bytes(image, ((entry)->width >> 1) *            \
                         (entry)->height, 1, stream);     \
    (entry)->image.data = image;                                       \
    image += ((entry)->width >> 1) *                       \
              (entry)->height

#define READ_RGBA_LINK(entry, stream, temp, widthMask)                  \
    fileLink = (entry)->image.offset;                                  \
    stream_seek_to(stream, fileLink, 0);                                 \
    READ_IMAGE_SIZE(entry, stream, temp, widthMask);                    \
    (entry)->image.data = image;                                       \
    decode_texture(stream, entry);                                      \
    (entry)->palette = image;                                         \
    image += (entry)->width * (entry)->height * 4

/**
 * Loads one texture bank from the bank stream: reads the palette base, entry count and allocation
 * size, allocates the ImageEntry table plus palette/image storage, then decodes each entry by type
 * (inline indexed/RGBA, solid colour, and linked entries with optional rotate/mirror/roll transforms)
 * and finally loads every entry's palette.
 */
ImageEntry *load_texture_bank(s32 bank, ImageEntry *destination, u8 arena) {
    s32 paletteBase;
    s32 fileCursor;
    s32 allocSize = 0;
    u16 paletteIndex;
    s32 fileLink;
    s32 *paletteOffsets;
    u8 *transformArgs;
    s32 *stream;
    u32 count;
    u32 paletteCount;
    u8 *palette;
    u8 *image;
    u32 i, row, col;
    
    u32 tableBytes;
    u32 clearBytes;
    ImageEntry *entries;
    ImageEntry *entry;
    s32 type;
    s32 sizeByte;
    u32 repeat;
    s32 *offset;
    u32 headerMask;
    s32 scratchBase;
    s8 *flags;
    u32 size;

    stream = gTextureBankStream;
    stream_seek_to(stream, 0, 0);
    read_stream_bytes(&paletteBase, 4, 1, stream);
    stream_seek_to(stream, (bank + 1) * 10, 0);
    read_stream_bytes(&fileCursor, 4, 1, stream);
    count = (u8)stream_read_byte(stream);
    if (count == 0) {
        count = 256;
    }
    paletteCount = (u8)stream_read_byte(stream);
    read_stream_bytes(&allocSize, 4, 1, stream);

    if (destination == NULL) {
        if (arena == 1) {
            entries = (ImageEntry *)alloc_zeroed_block(count * 16 + allocSize, 3, 0);
        } else {
            entries = (ImageEntry *)mem_block_alloc_zeroed(count * 16 + allocSize, 3, 0);
        }
    } else {
        entries = destination;
    }

    tableBytes = count * sizeof(ImageEntry);
    palette = (u8 *)entries + tableBytes;
    image = palette + paletteCount * 32;
    scratchBase = alloc_zeroed_memory(0x4E20);
    paletteOffsets = (s32 *)(scratchBase + 0x4000);
    clearBytes = count * 4;
    gTextureRotationScratch = scratchBase;
    gTextureRollScratch = scratchBase;
    gRotatedTextureScratch = scratchBase + 0x2000;
    gTexRawBuf = scratchBase;
    gTexPalBuf = scratchBase + 0x3D00;
    flags = (s8 *)(scratchBase + 0x4400);
    transformArgs = (u8 *)(scratchBase + 0x4800);
    set_mem((s8 *)paletteOffsets, 0, clearBytes);
    set_mem(flags, 0, clearBytes);
    gTextureBanksLoaded++;
    gTextureBankBytesTotal += tableBytes + allocSize;

    for (i = 0; i < count; i++) {
        stream_seek_to(stream, fileCursor, 0);
        type = stream_read_byte(stream);
        switch ((u8)type) {
        case 0:
        case 2:
            entries[i].type = type;
            READ_IMAGE_SIZE((&entries[i]), stream, sizeByte, 0xFFFF7FFF);
            read_stream_bytes(&paletteIndex, 2, 1, stream);
            read_stream_bytes(image, (entries[i].width >> 1) *
                          entries[i].height, 1, stream);
            entries[i].image.data = image;
            size = (entries[i].width >> 1) * entries[i].height;
            paletteOffsets[i] = paletteIndex * 32 + paletteBase;
            entries[i].palette = palette;
            palette += 32;
            image += size;
            fileCursor += 5 + size;
            break;
        case 1:
            entries[i].type = type;
            READ_IMAGE_SIZE((&entries[i]), stream, sizeByte, 0xFFFF7FFF);
            entries[i].image.data = image;
            fileCursor += decode_texture(stream, &entries[i]);
            entries[i].palette = image;
            image += entries[i].width * entries[i].height * 4;
            break;
        case 3:
            entries[i].type = 0;
            goto solidColor;
        case 4:
            entries[i].type = 2;
solidColor:
            entries[i].width = 16;
            entries[i].height = 2;
            read_stream_bytes(&paletteIndex, 2, 1, stream);
            for (col = 0; col < 16; col++) {
                ((u16 *)palette)[col] = paletteIndex;
                image[col] = 0;
            }
            entries[i].palette = palette;
            palette += 32;
            entries[i].image.data = image;
            image += 16;
            fileCursor += 3;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
            entries[i].type = type;
            read_stream_bytes(&paletteIndex, 2, 1, stream);
            read_stream_bytes(&entries[i].image.offset, 4, 1, stream);
            paletteOffsets[i] = paletteIndex * 32 + paletteBase;
            entries[i].palette = palette;
            palette += 32;
            fileCursor += 7;
            break;
        case 11:
        case 12:
        case 28:
        case 29:
            entries[i].type = type;
            transformArgs[i] = stream_read_byte(stream);
            read_stream_bytes(&paletteIndex, 2, 1, stream);
            read_stream_bytes(&entries[i].image.offset, 4, 1, stream);
            paletteOffsets[i] = paletteIndex * 32 + paletteBase;
            entries[i].palette = palette;
            palette += 32;
            fileCursor += 8;
            break;
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            entries[i].type = type;
            read_stream_bytes(&entries[i].image.offset, 4, 1, stream);
            fileCursor += 5;
            break;
        case 19:
        case 20:
            entries[i].type = type;
            transformArgs[i] = stream_read_byte(stream);
            read_stream_bytes(&entries[i].image.offset, 4, 1, stream);
            fileCursor += 6;
            break;
        case 21:
            entries[i].type = 1;
            read_stream_bytes(&fileLink, 4, 1, stream);
            stream_seek_to(stream, fileLink, 0);
            READ_IMAGE_SIZE((&entries[i]), stream, sizeByte, 0xFFFF7FFF);
            entries[i].image.data = image;
            decode_texture(stream, &entries[i]);
            entries[i].palette = image;
            image += entries[i].width * entries[i].height * 4;
            row = 0;
            if (row < entries[i].width)
            {
            do
            {
                for (col = 0; col < entries[i].width; col++) {
                    sizeByte = stream_read_byte(stream);
                    entries[i].image.data[(row * entries[i].width + col) * 4 + 3] = sizeByte;
                }
            next_row:
              row++;
            }
            while (row < entries[i].width);
            }
            fileCursor += 5 + entries[i].width * entries[i].height;
            break;
        case 30:
            col = (u8)stream_read_byte(stream);
            fileCursor += 2;
            set_mem((s8 *)&entries[i], 0, col * 16);
            
            i += col - 1;
            break;
        }
    }

    for (i = 0; i < count; i++) {
        type = entries[i].type;
        switch (type) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            entries[i].type = 0;
            goto indexedWithHeader;
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
            entries[i].type = 2;
indexedWithHeader:
            READ_INDEXED_LINK((&entries[i]), stream, sizeByte, 0xFFFF7FFF, 1);
            switch ((u8)type) {
            case 6:
            case 23: rotate_indexed_texture_pixels_ccw((u8 *)&entries[i]); break;
            case 7:
            case 24: rotate_indexed_texture_pixels_180((u8 *)&entries[i]); break;
            case 8:
            case 25: rotate_indexed_texture_pixels_cw((u8 *)&entries[i]); break;
            case 9:
            case 26: mirror_indexed_texture_horizontally((u8 *)&entries[i]); break;
            case 10:
            case 27: mirror_indexed_texture_vertically((u8 *)&entries[i]); break;
            }
            break;
        case 11:
        case 12:
            entries[i].type = 0;
            goto indexedWithoutHeader;
        case 28:
        case 29:
            entries[i].type = 2;
indexedWithoutHeader:
            READ_INDEXED_LINK((&entries[i]), stream, sizeByte, 0xFFFF7FFF, 0);
            switch ((u8)type) {
            case 11:
            case 28: roll_indexed_texture_pixels_horizontally(&entries[i], transformArgs[i]); break;
            case 12:
            case 29: roll_indexed_texture_rows(&entries[i], transformArgs[i]); break;
            }
            break;
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            entries[i].type = 1;
            READ_RGBA_LINK((&entries[i]), stream, sizeByte, 0xFFFF7FFF);
            switch ((u8)type) {
            case 14: rotate_texture_pixels_ccw((u8 *)&entries[i]); break;
            case 15: rotate_texture_pixels_180((u8 *)&entries[i]); break;
            case 16: rotate_texture_pixels((u8 *)&entries[i]); break;
            case 17: mirror_texture_pixels_horizontally((u8 *)&entries[i]); break;
            case 18: mirror_texture_pixels_vertically((u8 *)&entries[i]); break;
            }
            break;
        case 19:
        case 20:
            entries[i].type = 1;
            READ_RGBA_LINK((&entries[i]), stream, sizeByte, 0xFFFF7FFF);
            break;
        }

        entries[i].index = -1;
        entries[i].unk = 0;
        sizeByte = texture_size_to_log2(entries[i].width);
        entries[i].wlog = sizeByte;
        sizeByte = texture_size_to_log2(entries[i].height);
        entries[i].hlog = sizeByte;
    }

    for (i = 0; i < count; i++) {
        if (paletteOffsets[i] != 0) {
            stream_seek_to(stream, paletteOffsets[i], 0);
            read_stream_bytes(entries[i].palette, 32, 1, stream);
        }
    }
    free_texture_heap_slots_for_owner(gTextureRotationScratch);
    gTextureBankEntryCount = count;
    return entries;
}
