void func_80118D24(S_func_80118D24_arg0 *arg0, s32 *arg1, u8 type, u8 *out)
{
    s32 a;
    s32 b;
    u8 ch;

    arg0->unk_20 = 0;
    arg0->unk_1C = 0;
    arg0->unk_18 = 0;
    arg0->unk_14 = 0;
    arg0->unk_10 = 0;
    arg0->unk_0C = 0;

    b = (type & 0xFF) - 0x25;
    if ((u32)b >= 0x54) goto dflt;
    goto *jtbl_1026B8[b];

l_25:
    a = (*arg1 + 3) & ~3;
    *arg1 = a + 4;
    b = arg0->unk_0C;
    out[b] = *(u8 *)(a + 3);
    arg0->unk_0C = b + 1;
    goto done;
l_26:
    if (arg0->unk_34 == 0x6C || arg0->unk_34 == 0x4C) {
        a = (*arg1 + 7) & ~7;
        *arg1 = a + 8;
        arg0->unk_00 = *(s32 *)(a + 4);
        arg0->unk_04 = *(s32 *)a;
    } else {
        a = (*arg1 + 3) & ~3;
        *arg1 = a + 4;
        b = *(s32 *)a;
        arg0->unk_00 = b >> 31;
        arg0->unk_04 = b;
    }
    if (arg0->unk_34 == 0x68) {
        b = (s16)(*(u16 *)((u8 *)arg0 + 6));
        arg0->unk_00 = b >> 31;
        arg0->unk_04 = b;
    }
    goto fmt32;
l_27:
    a = (*arg1 + 3) & ~3;
    *arg1 = a + 4;
    b = *(s32 *)a;
    arg0->unk_00 = b >> 31;
    arg0->unk_04 = b;
    if (arg0->unk_34 == 0x68) {
        b = (s16)(*(u16 *)((u8 *)arg0 + 6));
        arg0->unk_00 = b >> 31;
        arg0->unk_04 = b;
    }
    goto fmt32;
l_28:
    if (arg0->unk_34 == 0x6C || arg0->unk_34 == 0x4C) {
        a = (*arg1 + 7) & ~7;
        *arg1 = a + 8;
        arg0->unk_00 = *(s32 *)(a + 4);
        arg0->unk_04 = *(s32 *)a;
    } else {
        a = (*arg1 + 3) & ~3;
        *arg1 = a + 4;
        b = *(s32 *)a;
        arg0->unk_00 = b >> 31;
        arg0->unk_04 = b;
    }
    if (arg0->unk_34 == 0x68) {
        arg0->unk_00 = 0;
        arg0->unk_04 = *(u16 *)((u8 *)arg0 + 6);
    } else if (arg0->unk_34 != 0) {
        goto fmt32;
    } else {
        arg0->unk_00 = 0;
    }
    goto fmt32;
l_29:
    a = (*arg1 + 3) & ~3;
    *arg1 = a + 4;
    b = *(s32 *)a;
    arg0->unk_00 = b >> 31;
    arg0->unk_04 = b;
    goto fmt32;
l_2A:
    a = (*arg1 + 3) & ~3;
    *arg1 = a + 4;
    b = *(s32 *)a;
    arg0->unk_00 = b >> 31;
    arg0->unk_04 = b;
    if (arg0->unk_34 == 0x68) {
        arg0->unk_00 = 0;
        arg0->unk_04 = *(u16 *)((u8 *)arg0 + 6);
    } else if (arg0->unk_34 != 0) {
        goto fmt32;
    } else {
        arg0->unk_00 = 0;
    }
    goto fmt32;
l_2B:
    goto custom;
l_2C:
    a = (*arg1 + 7) & ~7;
    *arg1 = a + 8;
    *(u64 *)arg0 = *(u64 *)a;
    goto fmt16;
l_2D:
    if (arg0->unk_34 == 0x68) {
        a = (*arg1 + 7) & ~7;
        *arg1 = a + 8;
        *(u16 *)*(u16 **)a = *(u16 *)((u8 *)arg0 + 0x2E);
    } else if (arg0->unk_34 == 0x6C || arg0->unk_34 == 0x4C) {
        a = (*arg1 + 3) & ~3;
        *arg1 = a + 4;
        *(s32 *)*(s32 **)a = arg0->unk_2C;
    } else {
        a = (*arg1 + 3) & ~3;
        *arg1 = a + 4;
        b = *(s32 *)a;
        *(s32 *)b = 0;
        *(s32 *)(b + 4) = arg0->unk_2C;
    }
    goto done;
l_2E:
    a = (*arg1 + 3) & ~3;
    *arg1 = a + 4;
    b = *(s32 *)a;
    arg0->unk_00 = b >> 31;
    arg0->unk_04 = b;
    arg0->unk_08 = out + arg0->unk_0C;
    func_80119190(arg0, 0x78);
    goto done;
l_2F:
    a = (*arg1 + 7) & ~7;
    *arg1 = a + 8;
    arg0->unk_08 = (u8 *)a;
    b = str_len((u8 *)a);
    arg0->unk_14 = b;
    if (arg0->unk_24 < 0) goto done;
    if (arg0->unk_24 < b) arg0->unk_14 = arg0->unk_24;
    goto done;
l_30:
    out[arg0->unk_0C++] = 0x25;
    goto done;
l_58:
l_78:
    goto custom;
dflt:
    out[arg0->unk_0C++] = type;
    goto done;

fmt32:
    if (arg0->unk_00 < 0) {
        ch = 0x2D;
    } else if (arg0->unk_30 & 2) {
        ch = (arg0->unk_30 & 1) ? 0x2B : 0x20;
    } else {
        goto call32;
    }
    out[arg0->unk_0C++] = ch;
call32:
    arg0->unk_08 = out + arg0->unk_0C;
    func_80119190(arg0, type);
    goto done;
fmt16:
    if (*(u16 *)arg0 & 0x8000) {
        ch = 0x2D;
    } else if (arg0->unk_30 & 2) {
        ch = (arg0->unk_30 & 1) ? 0x2B : 0x20;
    } else {
        goto call16;
    }
    out[arg0->unk_0C++] = ch;
call16:
    arg0->unk_08 = out + arg0->unk_0C;
    func_80119470(arg0, type);
    goto done;
custom:
    if (arg0->unk_30 & 8) {
        out[arg0->unk_0C++] = 0x30;
        if (type == 0x78 || type == 0x58) {
            out[arg0->unk_0C++] = type;
        }
    }
    arg0->unk_08 = out + arg0->unk_0C;
    func_80119190(arg0, type);
done:
    return;
}
