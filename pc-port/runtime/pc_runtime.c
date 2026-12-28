/* Minimal cooperative libultra runtime for the Shadowman 64-bit PC probe. */
#define _GNU_SOURCE
#include <pthread.h>
#include <execinfo.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include <ucontext.h>
#include "pc_low_fixups.h"

static void pc_save_frame(const char *path);

typedef struct PcAlias { unsigned int n64; void *host; } PcAlias;
extern PcAlias pc_aliases[];
extern unsigned char D_800285E0[];
static struct { char pad[4]; int pri; } pc_os_current = { {0}, 0 };

typedef struct PcThread PcThread;
typedef struct {
    void *mq;
    int msgCount;
    int validCount;
    int first;
    uintptr_t *buf;
    int used;
} PcQueue;

enum { T_CREATED, T_READY, T_WAITING, T_STOPPED, T_DONE };
#define MAX_QUEUES 256
#define MAX_EVENTS 32
#define STACK_SIZE (1024 * 1024)

struct PcThread {
    void *os;
    int id;
    int pri;
    int state;
    unsigned long long ready_at;
    void (*entry)(void *);
    uintptr_t raw_entry;
    uintptr_t arg;
    pthread_t host;
    int started;
    pthread_cond_t turn;
    void *waiting_on;
    int block_logged;
    PcThread *next;
};

static pthread_mutex_t pc_lock = PTHREAD_MUTEX_INITIALIZER;
static PcThread *pc_threads;
static PcThread *pc_running;
static _Thread_local PcThread *pc_self;
static unsigned long long pc_ticks;
static PcQueue pc_queues[MAX_QUEUES];
static void *pc_event_queue[MAX_EVENTS];
static uintptr_t pc_event_msg[MAX_EVENTS];
static unsigned int pc_count_clock = 0x100000;

static void *pc_resolve_entry(uintptr_t raw) {
    for (int i = 0; pc_aliases[i].host != NULL; i++)
        if ((uintptr_t)pc_aliases[i].n64 == raw) return pc_aliases[i].host;
    return NULL;
}

static PcThread *pc_find(void *os) {
    for (PcThread *p = pc_threads; p; p = p->next)
        if (p->os == os) return p;
    return NULL;
}

static void pc_make_ready(PcThread *p) {
    p->state = T_READY;
    p->waiting_on = NULL;
    p->ready_at = ++pc_ticks;
}

static void pc_schedule(void) {
    PcThread *best = NULL;
    for (PcThread *p = pc_threads; p; p = p->next)
        if (p->state == T_READY && (!best || p->pri > best->pri ||
            (p->pri == best->pri && p->ready_at < best->ready_at))) best = p;
    pc_running = best;
    pc_os_current.pri = best ? best->pri : 0;
    *(void **)D_800285E0 = &pc_os_current;
    if (best) pthread_cond_signal(&best->turn);
}

static void pc_wait_turn(PcThread *me) {
    while (pc_running != me || me->state != T_READY)
        pthread_cond_wait(&me->turn, &pc_lock);
}

static void pc_after_wake(PcThread *woken) {
    if (pc_self && woken && woken->pri > pc_self->pri) {
        pc_self->ready_at = ++pc_ticks;
        pc_schedule();
        pc_wait_turn(pc_self);
    } else if (!pc_self && woken) {
        if (!pc_running) pc_schedule();
    }
}

static PcThread *pc_wake_one(void *mq) {
    PcThread *best = NULL;
    for (PcThread *p = pc_threads; p; p = p->next)
        if (p->state == T_WAITING && p->waiting_on == mq && (!best || p->pri > best->pri)) best = p;
    if (best) pc_make_ready(best);
    return best;
}

static void *pc_host_entry(void *arg) {
    PcThread *me = (PcThread *)arg;
    pc_self = me;
    pthread_mutex_lock(&pc_lock);
    pc_wait_turn(me);
    pthread_mutex_unlock(&pc_lock);
    if (me->entry) me->entry((void *)me->arg);
    pthread_mutex_lock(&pc_lock);
    me->state = T_DONE;
    pc_self = NULL;
    pc_schedule();
    pthread_mutex_unlock(&pc_lock);
    return NULL;
}

/* ---- threads ---- */
static void pc_create_thread(void *t, int id, uintptr_t entry, uintptr_t arg, uintptr_t sp, int pri) {
    (void)sp;
    pthread_mutex_lock(&pc_lock);
    PcThread *p = pc_find(t);
    if (!p) {
        p = (PcThread *)calloc(1, sizeof(*p));
        pthread_cond_init(&p->turn, NULL);
        p->os = t;
        p->next = pc_threads;
        pc_threads = p;
    }
    p->id = id;
    p->pri = pri;
    p->raw_entry = entry;
    p->entry = NULL;
    p->arg = arg;
    p->state = T_CREATED;
    pthread_mutex_unlock(&pc_lock);
}

static void pc_start_thread(void *t) {
    pthread_mutex_lock(&pc_lock);
    PcThread *p = pc_find(t);
    if (p && (p->state == T_CREATED || p->state == T_STOPPED)) {
        if (!p->entry) {
            void *h = pc_resolve_entry(p->raw_entry);
            if (!h) fprintf(stderr, "[rt] UNRESOLVED thread entry 0x%lx (t=%p)\n", (unsigned long)p->raw_entry, t);
            p->entry = (void (*)(void *))h;
        }
        pc_make_ready(p);
        if (!p->started) {
            p->started = 1;
            pthread_attr_t attr;
            pthread_attr_init(&attr);
            void *stack = mmap(NULL, STACK_SIZE, PROT_READ | PROT_WRITE,
                               MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT | MAP_STACK, -1, 0);
            if (stack != MAP_FAILED) {
                pthread_attr_setstack(&attr, stack, STACK_SIZE);
            } else {
                pthread_attr_setstacksize(&attr, STACK_SIZE);
            }
            pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
            pthread_create(&p->host, &attr, pc_host_entry, p);
            pthread_attr_destroy(&attr);
        }
        pc_after_wake(p);
    }
    pthread_mutex_unlock(&pc_lock);
}

static void pc_set_thread_pri(void *t, int pri) {
    pthread_mutex_lock(&pc_lock);
    PcThread *p = t ? pc_find(t) : pc_self;
    if (p) {
        p->pri = pri;
        if (p == pc_self) { pc_os_current.pri = pri; *(void **)D_800285E0 = &pc_os_current; }
        if (pc_self && pc_self->state == T_READY) {
            pc_self->ready_at = ++pc_ticks;
            pc_schedule();
            pc_wait_turn(pc_self);
        }
    }
    pthread_mutex_unlock(&pc_lock);
}

static int pc_get_thread_pri(void *t) {
    pthread_mutex_lock(&pc_lock);
    PcThread *p = t ? pc_find(t) : pc_self;
    int pri = p ? p->pri : 0;
    pthread_mutex_unlock(&pc_lock);
    return pri;
}

static int pc_get_thread_id(void *t) {
    pthread_mutex_lock(&pc_lock);
    PcThread *p = t ? pc_find(t) : pc_self;
    int id = p ? p->id : 0;
    pthread_mutex_unlock(&pc_lock);
    return id;
}

static void pc_yield_thread(void) {
    pthread_mutex_lock(&pc_lock);
    if (pc_self) {
        pc_self->ready_at = ++pc_ticks;
        pc_schedule();
        pc_wait_turn(pc_self);
    }
    pthread_mutex_unlock(&pc_lock);
}

/* ---- message queues ---- */
static PcQueue *pc_queue(void *mq, int create) {
    for (int i = 0; i < MAX_QUEUES; i++)
        if (pc_queues[i].used && pc_queues[i].mq == mq) return &pc_queues[i];
    if (!create) return NULL;
    for (int i = 0; i < MAX_QUEUES; i++) {
        if (!pc_queues[i].used) {
            PcQueue *q = &pc_queues[i];
            memset(q, 0, sizeof(*q));
            q->used = 1;
            q->mq = mq;
            q->msgCount = 8;
            q->buf = (uintptr_t *)calloc(8, sizeof(uintptr_t));
            return q;
        }
    }
    return NULL;
}

static void pc_create_queue(void *mq, void *buf, int count) {
    (void)buf;
    pthread_mutex_lock(&pc_lock);
    PcQueue *q = pc_queue(mq, 1);
    if (q) {
        if (q->buf) free(q->buf);
        if (count <= 0) count = 1;
        q->msgCount = count;
        q->validCount = 0;
        q->first = 0;
        q->buf = (uintptr_t *)calloc(count, sizeof(uintptr_t));
    }
    pthread_mutex_unlock(&pc_lock);
}

static int pc_mq_ready(PcQueue *q, int want_msg) { return want_msg ? q->validCount > 0 : q->validCount < q->msgCount; }

static int pc_block_on(PcQueue *q, int flag, int want_msg) {
    while (!pc_mq_ready(q, want_msg)) {
        if (flag == 0 || !pc_self) return -1;
        pc_self->state = T_WAITING;
        pc_self->waiting_on = q->mq;
        pc_schedule();
        pc_wait_turn(pc_self);
    }
    return 0;
}

static int pc_send_mesg(void *mq, uintptr_t msg, int flag, int jam) {
    pthread_mutex_lock(&pc_lock);
    PcQueue *q = pc_queue(mq, 1);
    if (!q) { pthread_mutex_unlock(&pc_lock); return -1; }
    /* PC: audio mixer thread is not wired yet; discard audio command-queue
       traffic instead of blocking the game thread forever. */
    if ((uintptr_t)mq == 0x8004DF20UL && !pc_mq_ready(q, 0)) {
        pthread_mutex_unlock(&pc_lock);
        return 0;
    }
    if (pc_block_on(q, flag, 0) < 0) { pthread_mutex_unlock(&pc_lock); return -1; }
    if (jam) {
        q->first = (q->first + q->msgCount - 1) % q->msgCount;
        q->buf[q->first] = msg;
    } else {
        q->buf[(q->first + q->validCount) % q->msgCount] = msg;
    }
    q->validCount++;
    pc_after_wake(pc_wake_one(mq));
    pthread_mutex_unlock(&pc_lock);
    return 0;
}

static int pc_recv_mesg(void *mq, void *msg_out, int flag) {
    pthread_mutex_lock(&pc_lock);
    PcQueue *q = pc_queue(mq, 1);
    if (!q) { pthread_mutex_unlock(&pc_lock); return -1; }
    if (pc_block_on(q, flag, 1) < 0) { pthread_mutex_unlock(&pc_lock); return -1; }
    uintptr_t msg = q->buf[q->first];
    q->first = (q->first + 1) % q->msgCount;
    q->validCount--;
    if (msg_out) *(uint32_t *)msg_out = (uint32_t)msg;
    pc_after_wake(pc_wake_one(mq));
    pthread_mutex_unlock(&pc_lock);
    return 0;
}

static void pc_set_event_mesg(int event, void *mq, uintptr_t msg) {
    if (event < 0 || event >= MAX_EVENTS) return;
    pthread_mutex_lock(&pc_lock);
    pc_event_queue[event] = mq;
    pc_event_msg[event] = msg;
    pthread_mutex_unlock(&pc_lock);
}

void pc_post_event(int event) {
    if (event < 0 || event >= MAX_EVENTS) return;
    pthread_mutex_lock(&pc_lock);
    void *mq = pc_event_queue[event];
    uintptr_t msg = pc_event_msg[event];
    pthread_mutex_unlock(&pc_lock);
    if (mq) pc_send_mesg(mq, msg, 0, 0);
}

static void pc_map_zero(uintptr_t addr, size_t len) {
    void *p = mmap((void *)addr, len, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    if (p == MAP_FAILED) {
        fprintf(stderr, "[rt] mmap 0x%lx len 0x%zx failed\n", (unsigned long)addr, len);
    }
}

static unsigned long pc_sp_tasks;
static void *pc_vi_timer_thread(void *arg) {
    (void)arg;
    struct timespec ts = { 0, 16666667 };
    for (;;) {
        nanosleep(&ts, NULL);
        pthread_mutex_lock(&pc_lock);
        int active = 0;
        for (PcThread *p = pc_threads; p; p = p->next) if (p->state != T_DONE) active++;
        pthread_mutex_unlock(&pc_lock);
        if (active) pc_post_event(7);
    }
    return NULL;
}

static unsigned int pc_be32(const unsigned char *p);
static unsigned short pc_be16(const unsigned char *p);
static int pc_low_tables_fixed;
static int pc_low_records_fixed;
static int pc_low_cmds_fixed;
static void pc_fixup_low_tables(void) {
    if (!pc_low_cmds_fixed) {
        pc_low_cmds_fixed = 1;
        for (int i = 0; i < 52; i++) {
            unsigned char *p = (unsigned char *)0x2188A0UL + i * 8;
            unsigned int sz = pc_be32(p + 0), fn = pc_be32(p + 4);
            *(unsigned int *)(p + 0) = sz;
            *(unsigned int *)(p + 4) = fn;
        }
    }
    if (!pc_low_records_fixed) {
        pc_low_records_fixed = 1;
        for (int i = 0; i < 135; i++) {
            unsigned char *p = (unsigned char *)0x2190B8UL + i * 0x14;
            unsigned int f0 = pc_be32(p + 0), f8 = pc_be32(p + 8), fc = pc_be32(p + 0xC);
            unsigned short f4 = pc_be16(p + 4), f6 = pc_be16(p + 6);
            *(unsigned int *)(p + 0) = f0;
            *(unsigned short *)(p + 4) = f4;
            *(unsigned short *)(p + 6) = f6;
            *(unsigned int *)(p + 8) = f8;
            *(unsigned int *)(p + 0xC) = fc;
        }
        *(unsigned int *)0x219B44UL = pc_be32((unsigned char *)0x219B44UL);
        *(unsigned int *)0x219B48UL = pc_be32((unsigned char *)0x219B48UL);
    }
    if (pc_low_tables_fixed) return;
    pc_low_tables_fixed = 1;
    /* D_200468: 40 resource descriptors (stride 12): u32 ptr, s16 count, s16 pad, u32 ptr. */
    for (int i = 0; i < 40; i++) {
        unsigned char *p = (unsigned char *)0x200468UL + i * 12;
        unsigned int v;
        unsigned short w;
        v = ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) | ((unsigned int)p[2] << 8) | p[3];
        *(unsigned int *)p = v;
        w = (unsigned short)((p[4] << 8) | p[5]);
        *(unsigned short *)(p + 4) = w;
        w = (unsigned short)((p[6] << 8) | p[7]);
        *(unsigned short *)(p + 6) = w;
        v = ((unsigned int)p[8] << 24) | ((unsigned int)p[9] << 16) | ((unsigned int)p[10] << 8) | p[11];
        *(unsigned int *)(p + 8) = v;
    }
    /* D_2021A0/D_2021F4: s16 animation seed lists terminated by -1. */
    {
        static const unsigned int lists[2] = { 0x2021A0UL, 0x2021F4UL };
        for (int l = 0; l < 2; l++) {
            unsigned char *p = (unsigned char *)(uintptr_t)lists[l];
            for (int i = 0; i < 256; i++) {
                unsigned short w = (unsigned short)((p[0] << 8) | p[1]);
                *(unsigned short *)p = w;
                if (w == 0xFFFF) break;
                p += 2;
            }
        }
    }
}

static void pc_fixup_low_data(void) {
    /* Convert selected low-RAM data blocks from the raw big-endian ROM copy
       into the native little-endian values expected by the compiled C. */
    pc_fixup_low_tables();
    for (int i = 0; i < 13; i++) {
        unsigned char *p = (unsigned char *)0x2D6D80UL + i * 4;
        unsigned int v = ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) |
                         ((unsigned int)p[2] << 8) | p[3];
        *(unsigned int *)p = v;
    }
    for (int i = 0; i < 2; i++) {
        unsigned char *d = (unsigned char *)0x201FD0UL + i * 8;
        unsigned int pad = ((unsigned int)d[0] << 24) | ((unsigned int)d[1] << 16) |
                           ((unsigned int)d[2] << 8) | d[3];
        unsigned short w = (unsigned short)((d[4] << 8) | d[5]);
        unsigned short h = (unsigned short)((d[6] << 8) | d[7]);
        *(unsigned int *)(d + 0) = pad;
        *(unsigned short *)(d + 4) = w;
        *(unsigned short *)(d + 6) = h;
    }
    for (int e = 0; e < 22; e++) {
        unsigned char *p = (unsigned char *)(uintptr_t)(0x209890UL + (unsigned long)e * 0x34UL);
        static const int offs32[3] = { 0x0, 0x4, 0xC };
        for (int k = 0; k < 3; k++) {
            unsigned char *q = p + offs32[k];
            unsigned int v = ((unsigned int)q[0] << 24) | ((unsigned int)q[1] << 16) |
                             ((unsigned int)q[2] << 8) | q[3];
            *(unsigned int *)q = v;
        }
        for (int off = 0x10; off < 0x28; off += 2) {
            unsigned char *q = p + off;
            unsigned short v = (unsigned short)((q[0] << 8) | q[1]);
            *(unsigned short *)q = v;
        }
    }
    for (int i = 0; i < PC_LOW_FIXUP_COUNT; i++) {
        unsigned char *p = (unsigned char *)(uintptr_t)pc_low_fixup_addr[i];
        if (pc_low_fixup_size[i] == 4) {
            unsigned int v = ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) |
                             ((unsigned int)p[2] << 8) | p[3];
            *(unsigned int *)p = v;
        } else if (pc_low_fixup_size[i] == 2) {
            unsigned short v = (unsigned short)((p[0] << 8) | p[1]);
            *(unsigned short *)p = v;
        }
    }
}

static void pc_seed_rom_words(unsigned int ram, unsigned int end) {
    for (unsigned int a = ram; a < end; a += 4) {
        const unsigned char *s = (const unsigned char *)(uintptr_t)(0xB0000000UL + (a - 0x7FFFF400UL));
        unsigned int v = ((unsigned int)s[0] << 24) | ((unsigned int)s[1] << 16) |
                         ((unsigned int)s[2] << 8) | s[3];
        *(unsigned int *)(uintptr_t)a = v;
    }
}

static unsigned int pc_be32(const unsigned char *p) {
    return ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) |
           ((unsigned int)p[2] << 8) | (unsigned int)p[3];
}
static unsigned short pc_be16(const unsigned char *p) {
    return (unsigned short)(((unsigned short)p[0] << 8) | (unsigned short)p[1]);
}

static void pc_seed_initial_data(void) {
    /* Animation/track tables live in the boot-loaded 1MB image at
       RAM addr = ROM offset + 0x7FFFF400, but the host is little-endian. */
    {
        /* D_800374B4: 189 track records of 0xC bytes (u32 owner, u16 id, u16 slot, u32 ptr). */
        static const unsigned int off32[2] = { 0, 8 };
        for (int i = 0; i < 189; i++) {
            unsigned char *rom = (unsigned char *)(uintptr_t)(0xB00380B4UL + (unsigned int)i * 12);
            unsigned char *dst = (unsigned char *)0x800374B4UL + i * 12;
            for (int k = 0; k < 2; k++) *(unsigned int *)(dst + off32[k]) = pc_be32(rom + off32[k]);
            *(unsigned short *)(dst + 4) = pc_be16(rom + 4);
            *(unsigned short *)(dst + 6) = pc_be16(rom + 6);
        }
        /* D_80030EE0: 10 function-pointer aliases (low 28-bit code addresses). */
        for (int i = 0; i < 10; i++) {
            unsigned char *rom = (unsigned char *)(uintptr_t)(0xB0031AE0UL + (unsigned int)i * 4);
            *(unsigned int *)((unsigned char *)0x80030EE0UL + i * 4) = pc_be32(rom);
        }
        /* D_80045B64: 22 pointers to low-alias record tables in 0x2190B8..0x219B44. */
        for (int i = 0; i < 22; i++) {
            unsigned char *rom = (unsigned char *)(uintptr_t)(0xB0046764UL + (unsigned int)i * 4);
            *(unsigned int *)((unsigned char *)0x80045B64UL + i * 4) = pc_be32(rom);
        }
        /* D_80045404 points at the first object group state (D_80044EB0). */
        *(unsigned int *)0x80045404UL = pc_be32((unsigned char *)(uintptr_t)0xB0046004UL);
        /* D_80030D00 points at camera FOV state 0x80030C7C; D_80030D38 has 9 camera modes (7 floats each). */
        *(unsigned int *)0x80030D00UL = pc_be32((unsigned char *)(uintptr_t)0xB0031900UL);
        for (int i = 0; i < 9; i++) {
            for (int k = 0; k < 7; k++) {
                unsigned char *rom = (unsigned char *)(uintptr_t)(0xB0031938UL + (unsigned int)i * 28 + (unsigned int)k * 4);
                *(unsigned int *)(0x80030D38UL + (unsigned int)i * 28 + (unsigned int)k * 4) = pc_be32(rom);
            }
        }
        /* D_80045640: 7 scene model-index rows of three s16 values. */
        for (int i = 0; i < 7; i++) {
            unsigned char *rom = (unsigned char *)(uintptr_t)(0xB0046240UL + (unsigned int)i * 6);
            unsigned char *dst = (unsigned char *)0x80045640UL + i * 6;
            for (int k = 0; k < 3; k++) *(unsigned short *)(dst + k * 2) = pc_be16(rom + k * 2);
        }
        /* D_8002C2A0: 77 resource descriptor records of 12 bytes (s32 w0, s32 w4, s16 h8, s16 h10). */
        for (int i = 0; i < 77; i++) {
            unsigned char *rom = (unsigned char *)(uintptr_t)(0xB002CEA0UL + (unsigned int)i * 12);
            unsigned char *dst = (unsigned char *)0x8002C2A0UL + i * 12;
            *(unsigned int *)(dst + 0) = pc_be32(rom + 0);
            *(unsigned int *)(dst + 4) = pc_be32(rom + 4);
            *(unsigned short *)(dst + 8) = pc_be16(rom + 8);
            *(unsigned short *)(dst + 10) = pc_be16(rom + 10);
        }
        /* D_8003A4F4: 303 animation definition records of 0x38 bytes. */
        static const int f32offs[10] = { 0x00, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28 };
        static const int f16offs[6] = { 0x04, 0x06, 0x2C, 0x2E, 0x30, 0x32 };
        for (int i = 0; i < 303; i++) {
            unsigned char *rom = (unsigned char *)(uintptr_t)(0xB003B0F4UL + (unsigned int)i * 0x38);
            unsigned char *dst = (unsigned char *)0x8003A4F4UL + i * 0x38;
            for (int k = 0; k < 10; k++) *(unsigned int *)(dst + f32offs[k]) = pc_be32(rom + f32offs[k]);
            for (int k = 0; k < 6; k++) *(unsigned short *)(dst + f16offs[k]) = pc_be16(rom + f16offs[k]);
            *(unsigned short *)(dst + 0x34) = pc_be16(rom + 0x34);
            *(unsigned short *)(dst + 0x36) = pc_be16(rom + 0x36);
        }
    }
}

static void pc_seed_low_boot(void) {
    /* Low KUSEG alias 0x00100000..0x0010305F mirrors the first overlay's
       read-only data (ROM 0x0C00..0x3C5F): jump tables and float constants
       referenced directly as low addresses. Generated C supplies the code. */
    memcpy((void *)0x00100000UL, (const void *)0xB0000C00UL, 0x3060);
}

static void pc_seed_static_45e00(void) {
    /* Initialized static data 0x80045e00..0x80046374 (ROM 0x46a00..0x46f74):
       mostly 32-bit pointers/floats, but with a 24-byte byte table and one
       mixed-field resource descriptor, so convert each region accordingly. */
    unsigned char *dst;
    const unsigned char *rom;
    pc_seed_rom_words(0x80045e00u, 0x80046008u);
    dst = (unsigned char *)0x80046008UL;
    rom = (const unsigned char *)(uintptr_t)(0xB0000000UL + (0x80046008UL - 0x7FFFF400UL));
    memcpy(dst, rom, 0x18);
    pc_seed_rom_words(0x80046020u, 0x8004635Cu);
    dst = (unsigned char *)0x8004635CUL;
    rom = (const unsigned char *)(uintptr_t)(0xB0000000UL + (0x8004635CUL - 0x7FFFF400UL));
    *(unsigned int *)(dst + 0x00) = pc_be32(rom + 0x00);
    for (int k = 4; k < 0x10; k += 2) *(unsigned short *)(dst + k) = pc_be16(rom + k);
    *(unsigned int *)(dst + 0x10) = pc_be32(rom + 0x10);
    *(unsigned int *)(dst + 0x14) = pc_be32(rom + 0x14);
}

static void pc_seed_n64_static(void) {
    /* Populate numeric KSEG0 addresses the game dereferences directly from
       low data tables. */
    pc_seed_static_45e00();
    /* Viewport (8 s16) and the static RDP setup display list at 0x8002C120. */
    for (unsigned int a = 0x8002C100u; a < 0x8002C110u; a += 2) {
        const unsigned char *s = (const unsigned char *)(uintptr_t)(0xB0000000UL + (a - 0x7FFFF400UL));
        *(unsigned short *)(uintptr_t)a = (unsigned short)((s[0] << 8) | s[1]);
    }
    pc_seed_rom_words(0x8002C120u, 0x8002C1A8u);
    /* OSTask templates at 0x8002C1C0 (two 0x40-byte tasks): type/flags and
       default ucode/stack sizes come from the initial data segment. */
    pc_seed_rom_words(0x8002C1C0u, 0x8002C240u);
}

static void pc_install_trampolines(void) {
    /* N64 overlays in this game run at low virtual addresses 0x0010xxxx..0x002Dxxxx
       (the low 28-bit aliases of the decomp function addresses).  Install an
       absolute-jump trampoline to the host implementation for every alias. */
    for (int i = 0; pc_aliases[i].host != NULL; i++) {
        unsigned int a = pc_aliases[i].n64;
        if (a >= 0x00100000u && a < 0x00300000u) {
            unsigned char *p = (unsigned char *)(uintptr_t)a;
            long long rel = (long long)(uintptr_t)pc_aliases[i].host - (long long)(a + 5u);
            if (rel >= -2147483648LL && rel <= 2147483647LL) {
                int r = (int)rel;
                p[0] = 0xE9;
                p[1] = (unsigned char)(r & 0xFF);
                p[2] = (unsigned char)((r >> 8) & 0xFF);
                p[3] = (unsigned char)((r >> 16) & 0xFF);
                p[4] = (unsigned char)((r >> 24) & 0xFF);
            } else {
                p[0] = 0xFF; p[1] = 0x25; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0;
                *(uintptr_t *)(p + 6) = (uintptr_t)pc_aliases[i].host;
            }
        }
    }
}

static unsigned long pc_frames;
static unsigned long pc_swaps;
void pc_frame_tick(void) { pc_frames++; }
void pc_log(const char *s) { (void)s; }
void pc_fixup_words(void *base, unsigned int size) {
    unsigned char *b = (unsigned char *)base;
    if (!b) return;
    for (unsigned int i = 0; i + 4 <= size; i += 4) {
        unsigned int v = pc_be32(b + i);
        *(unsigned int *)(b + i) = v;
    }
}
void pc_fixup_script(void *base, unsigned int size) {
    unsigned char *b = (unsigned char *)base;
    if (!b || size < 16) return;
    for (int i = 0; i < 4; i++) {
        unsigned int v = pc_be32(b + i * 4);
        *(unsigned int *)(b + i * 4) = v;
    }
    unsigned int qoff = 16;
    int count = *(int *)(b + 12);
    for (int n = 0; n < count && qoff + 4 <= size; n++) {
        unsigned int type = pc_be32(b + qoff);
        if (type >= 52) break;
        unsigned int sz = *(unsigned int *)(uintptr_t)(0x2188A0UL + (unsigned long)type * 8UL);
        if (!sz || qoff + sz > size) break;
        for (unsigned int k = 0; k + 4 <= sz; k += 4) {
            unsigned int v = pc_be32(b + qoff + k);
            *(unsigned int *)(b + qoff + k) = v;
        }
        qoff += sz;
    }
}
void pc_fixup_payload(void *base, unsigned int size) {
    unsigned char *b = (unsigned char *)base;
    unsigned int i, str = size;
    if (!b || size < 8) return;
    for (i = 0; i + 4 <= size; i++) {
        int ok = 1;
        for (int j = 0; j < 4; j++) {
            unsigned char c = b[i + j];
            if (c < 0x20 || c >= 0x7f) { ok = 0; break; }
        }
        if (ok) { str = i; break; }
    }
    str &= ~3u;
    for (i = 0; i + 4 <= str; i += 4) {
        unsigned int v = ((unsigned int)b[i] << 24) | ((unsigned int)b[i + 1] << 16) |
                         ((unsigned int)b[i + 2] << 8) | b[i + 3];
        *(unsigned int *)(b + i) = v;
    }
}

/* ---- public runtime entry points used by generated game C ---- */
void pc_runtime_init(void) {
    /* N64 MMIO windows and low-RDRAM/KSEG0 aliases the decompiled code touches as raw addresses. */
    pc_map_zero(0x00100000, 0x00300000); /* low physical RAM below our 0x400000 executable */
    mprotect((void *)0x00100000UL, 0x00300000, PROT_READ | PROT_WRITE | PROT_EXEC);
    pc_map_zero(0x80000000, 0x00800000); /* KSEG0 RDRAM alias (game data symbols and 0x80600000 resource page) */
    pc_map_zero(0xA4000000, 0x01000000); /* RCP registers: VI/AI/SP/DP/PI/SI/MI */
    {
        int fd = open("/home/d00mnukem/Decomp/shadowman-decomp/baserom.z64", O_RDONLY);
        if (fd >= 0) {
            void *rom = mmap((void *)0xB0000000UL, 0x02000000, PROT_READ | PROT_WRITE,
                             MAP_PRIVATE | MAP_FIXED, fd, 0);
            if (rom == MAP_FAILED) fprintf(stderr, "[rt] ROM mmap at 0xB0000000 failed\n");
            close(fd);
        } else {
            fprintf(stderr, "[rt] could not open baserom.z64 for ROM mapping\n");
            pc_map_zero(0xB0000000, 0x02000000);
        }
    }
    /* Initial resource page copied by the game's boot code: ROM 0x1DEFBE0 -> RDRAM 0x80600000,
       also visible at low virtual 0x00200000.  Keep it raw (big-endian) as a PI DMA would. */
    {
        extern unsigned char D_80045C80[];
        const unsigned int *src = (const unsigned int *)0xB1DEFBE0UL;
        memcpy((void *)0x80600000UL, src, 0xDF000);
        memcpy((void *)0x00200000UL, src, 0xDF000);
        /* Low-address string constants referenced directly as symbols by generated C. */
        {
            extern unsigned char D_21B198[];
            extern unsigned char D_21B19C[];
            memcpy(D_21B198, (void *)0x21B198UL, 0x400);
            memcpy(D_21B19C, (void *)0x21B19CUL, 0x400);
        }
        /* Scene-name table at RAM 0x80045C80 comes from ROM 0x46880 (first 1MB boot load). */
        for (int i = 0; i < 0x4B; i++) {
            unsigned int a = ((const unsigned int *)0xB0046880UL)[i * 2];
            unsigned int b = ((const unsigned int *)0xB0046880UL)[i * 2 + 1];
            *(unsigned int *)(D_80045C80 + i * 8) = __builtin_bswap32(a);
            *(unsigned int *)(D_80045C80 + i * 8 + 4) = __builtin_bswap32(b);
        }
        {
            extern unsigned int D_8002D214[];
            extern unsigned int D_800278A0[];
            /* Video mode key-table pointer array (RAM 0x8002D214 from ROM 0x2DE14). */
            for (int i = 0; i < 12; i++)
                D_8002D214[i] = __builtin_bswap32(((const unsigned int *)0xB002DE14UL)[i]);
            /* VI register tables at RAM 0x800278A0 (ROM 0x284A0). */
            for (int i = 0; i < 0x1000 / 4; i++)
                D_800278A0[i] = __builtin_bswap32(((const unsigned int *)0xB00284A0UL)[i]);
        }
    }
    pc_seed_initial_data();
    pc_seed_low_boot();
    pc_fixup_low_data();
    pc_seed_n64_static();
    pc_install_trampolines();
    pthread_t vt;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&vt, &attr, pc_vi_timer_thread, NULL);
    pthread_attr_destroy(&attr);
    fprintf(stderr, "[rt] runtime init complete\n");
}

void pc_runtime_wait(double seconds) {
    const char *env_secs = getenv("PC_RUN_SECONDS");
    if (env_secs) {
        double v = strtod(env_secs, NULL);
        if (v > 0.0 && v < 600.0) seconds = v;
    }
    struct timespec ts = { 0, 10000000 };
    int loops = (int)(seconds * 100.0);
    for (int i = 0; i < loops; i++) {
        nanosleep(&ts, NULL);
        pthread_mutex_lock(&pc_lock);
        int active = 0, total = 0;
        for (PcThread *p = pc_threads; p; p = p->next) { total++; if (p->state != T_DONE) active++; }
        pthread_mutex_unlock(&pc_lock);
        if (total && active == 0) break;
    }
    pthread_mutex_lock(&pc_lock);
    int active = 0, total = 0;
    for (PcThread *p = pc_threads; p; p = p->next) {
        total++;
        if (p->state != T_DONE) active++;
        if (getenv("PC_DEBUG_THREADS"))
            fprintf(stderr, "[rt] thread t=%p id=%d pri=%d state=%d raw=0x%lx host=%p mq=%p%s\n",
                    p->os, p->id, p->pri, p->state, (unsigned long)p->raw_entry, (void *)p->entry,
                    p->waiting_on, p == pc_running ? " RUNNING" : "");
    }
    pthread_mutex_unlock(&pc_lock);
    fprintf(stderr, "[rt] wait done: frames=%lu sp_tasks=%lu swaps=%lu threads=%d/%d active\n",
            pc_frames, pc_sp_tasks, pc_swaps, active, total);
    pc_save_frame(getenv("PC_FRAME_OUT"));
}

/* Auto-named libultra functions called by the decompiled C. */
void func_80116790(void *t, int id, uintptr_t entry, uintptr_t arg, uintptr_t sp, int pri) {
    pc_create_thread(t, id, entry, arg, sp, pri);
}
void func_801171A0(void *t) { pc_start_thread(t); }
void func_80117040(void *t, int pri) { pc_set_thread_pri(t, pri); }
void func_80116D80(void *mq, void *msg, int flag) { pc_recv_mesg(mq, msg, flag); }
void func_80116EB0(void *mq, uintptr_t msg, int flag) { pc_send_mesg(mq, msg, flag, 0); }
void func_80116C40(void *mq, uintptr_t msg, int flag) { pc_send_mesg(mq, msg, flag, 1); }
void func_80116FE0(int event, void *mq, uintptr_t msg) { pc_set_event_mesg(event, mq, msg); }
void osCreateMesgQueue(void *mq, void *buf, int count) { pc_create_queue(mq, buf, count); }

/* Standard libultra names too, in case a matched C file calls them directly. */
void osCreateThread(void *t, int id, void (*entry)(void *), void *arg, void *sp, int pri) {
    pc_create_thread(t, id, (uintptr_t)entry, (uintptr_t)arg, (uintptr_t)sp, pri);
}
void osStartThread(void *t) { pc_start_thread(t); }
void osSetThreadPri(void *t, int pri) { pc_set_thread_pri(t, pri); }
int  osGetThreadPri(void *t) { return pc_get_thread_pri(t); }
int  osGetThreadId(void *t) { return pc_get_thread_id(t); }
void osYieldThread(void) { pc_yield_thread(); }
int  osRecvMesg(void *mq, void *msg, int flag) { return pc_recv_mesg(mq, msg, flag); }
int  osSendMesg(void *mq, uintptr_t msg, int flag) { return pc_send_mesg(mq, msg, flag, 0); }
int  osJamMesg(void *mq, uintptr_t msg, int flag) { return pc_send_mesg(mq, msg, flag, 1); }
void osSetEventMesg(int event, void *mq, uintptr_t msg) { pc_set_event_mesg(event, mq, msg); }

/* Basic CPU/OS probes. */
void func_80116920(void) { fprintf(stderr, "[rt] OS init\n"); }
unsigned int __osGetSR(void) { return 0; }
void __osSetSR(unsigned int v) { (void)v; }
int  __osDisableInt(void) { return 0; }
void __osRestoreInt(int v) { (void)v; }
void __osSetCompare(unsigned int v) { (void)v; }
unsigned int osGetCount(void) { return pc_count_clock += 12345; }
unsigned int func_801168A0(void) { return pc_count_clock += 12345; }
void func_80116200(void *mode) { (void)mode; }
/* Synchronous cartridge/ROM transfer helper (matches func_801062CC's call signature). */
void func_801062CC(uintptr_t src, void *dst, unsigned int size) {
    const unsigned char *s = (const unsigned char *)src;
    unsigned char *d = (unsigned char *)dst;
    if (!d || !s) return;
    memmove(d, s, size);
    /* N64 low virtual 0x00200000 is an alias of RDRAM 0x80600000 (copied resource page). */
    if ((uintptr_t)d >= 0x80600000UL && (uintptr_t)d < 0x80600000UL + 0x400000UL) {
        unsigned char *alias = (unsigned char *)((uintptr_t)d - 0x80400000UL);
        memmove(alias, s, size);
        if (((uintptr_t)alias < 0x200650UL && (uintptr_t)alias + size > 0x200468UL) ||
            ((uintptr_t)alias < 0x202330UL && (uintptr_t)alias + size > 0x2021A0UL))
            pc_low_tables_fixed = 0;
        if ((uintptr_t)alias < 0x219B4CUL && (uintptr_t)alias + size > 0x2190B8UL)
            pc_low_records_fixed = 0;
        if ((uintptr_t)alias < 0x218A40UL && (uintptr_t)alias + size > 0x2188A0UL)
            pc_low_cmds_fixed = 0;
        pc_fixup_low_data();
        pc_install_trampolines();
    }
}
typedef struct {
    unsigned int seg[16];
    unsigned int cimg_addr, cimg_siz, cimg_fmt, cimg_width;
    unsigned int fill_color;
    unsigned int scissor_x0, scissor_y0, scissor_x1, scissor_y1;
    unsigned int timg_addr, timg_siz, timg_fmt, timg_width;
    unsigned int tlut_addr;
    unsigned int tile_w, tile_h;
    unsigned int tr_w0, tr_w1, tr_s0, tr_t0, tr_dsdx, tr_dtdy;
} PcRdpState;
static PcRdpState pc_rdp;
static unsigned int pc_last_render_fb;

static int pc_addr_plausible(unsigned int a, unsigned int len) {
    if (a < 0x100000u || len > 0x1000000u) return 0;
    if (a >= 0x100000u && a + len <= 0x400000u) return 1;
    if (a >= 0x660000u && a + len <= 0xC00000u) return 1;
    if (a >= 0x80000000u && a + len <= 0x80800000u) return 1;
    return 0;
}

static unsigned int pc_rdp_translate(unsigned int addr) {
    unsigned int seg = (addr >> 24) & 0xFFu;
    if (seg >= 0x80u) return addr; /* KSEG0/KSEG1 pointer passed straight through */
    if (seg < 16u) return (pc_rdp.seg[seg] & 0x01FFFFFFu) + (addr & 0x00FFFFFFu);
    return addr;
}

static unsigned int pc_rgba5551_from_rgb(unsigned int r, unsigned int g, unsigned int b, unsigned int a) {
    return ((r >> 3) << 11) | ((g >> 3) << 6) | ((b >> 3) << 1) | (a ? 1u : 0u);
}

static void pc_rdp_fill_rect(unsigned int w0, unsigned int w1) {
    if (pc_rdp.cimg_siz != 2 || !pc_rdp.cimg_addr || !pc_rdp.cimg_width) return;
    unsigned int x0 = (w1 >> 14) & 0x3FFu, y0 = (w1 >> 2) & 0x3FFu;
    unsigned int x1 = (w0 >> 14) & 0x3FFu, y1 = (w0 >> 2) & 0x3FFu;
    unsigned int H = *(volatile unsigned short *)(uintptr_t)0x8002C112U;
    if (H == 0 || H > 1024) H = 240;
    unsigned int W = pc_rdp.cimg_width;
    if (x1 > W) x1 = W;
    if (y1 > H) y1 = H;
    if (pc_rdp.scissor_x0 < x0) x0 = pc_rdp.scissor_x0;
    if (pc_rdp.scissor_y0 < y0) y0 = pc_rdp.scissor_y0;
    if (pc_rdp.scissor_x1 && pc_rdp.scissor_x1 < x1) x1 = pc_rdp.scissor_x1;
    if (pc_rdp.scissor_y1 && pc_rdp.scissor_y1 < y1) y1 = pc_rdp.scissor_y1;
    if (x1 <= x0 || y1 <= y0) return;
    unsigned short c = (unsigned short)((pc_rdp.fill_color >> 16) & 0xFFFFu);
    unsigned short *fb = (unsigned short *)(uintptr_t)pc_rdp.cimg_addr;
    for (unsigned int y = y0; y < y1; y++)
        for (unsigned int x = x0; x < x1; x++)
            fb[y * W + x] = c;
}

static unsigned int pc_rdp_sample_texel(int u, int v) {
    unsigned int siz = pc_rdp.timg_siz;
    unsigned int W = pc_rdp.timg_width;
    if (!W || !pc_rdp.timg_addr) return 0;
    if ((unsigned)u < (unsigned)pc_rdp.tile_w) { } else if (pc_rdp.tile_w) u %= (int)pc_rdp.tile_w;
    if ((unsigned)v < (unsigned)pc_rdp.tile_h) { } else if (pc_rdp.tile_h) v %= (int)pc_rdp.tile_h;
    if (u < 0) u = 0;
    if (v < 0) v = 0;
    unsigned char *base = (unsigned char *)(uintptr_t)pc_rdp.timg_addr;
    if (siz <= 1) {
        unsigned int idx;
        if (siz == 1) {
            unsigned int stride = (W + 7u) & ~7u;
            idx = base[(unsigned int)v * stride + (unsigned int)u];
        } else {
            unsigned int stride = (((W + 1u) / 2u) + 7u) & ~7u;
            unsigned char b = base[(unsigned int)v * stride + ((unsigned int)u >> 1)];
            idx = (u & 1) ? (b & 0x0Fu) : (b >> 4);
        }
        if (pc_rdp.tlut_addr) {
            unsigned char *p = (unsigned char *)(uintptr_t)(pc_rdp.tlut_addr + idx * 2u);
            return ((unsigned int)p[0] << 8) | p[1];
        }
        unsigned int g = (idx & 0xFFu);
        return pc_rgba5551_from_rgb(g, g, g, 1);
    }
    if (siz == 2) {
        unsigned int stride = (W * 2u + 7u) & ~7u;
        unsigned char *p = base + (unsigned int)v * stride + (unsigned int)u * 2u;
        return ((unsigned int)p[0] << 8) | p[1];
    }
    if (siz == 3) {
        unsigned int stride = (W * 4u + 7u) & ~7u;
        unsigned char *p = base + (unsigned int)v * stride + (unsigned int)u * 4u;
        return pc_rgba5551_from_rgb(p[0], p[1], p[2], p[3]);
    }
    return 0;
}

static void pc_rdp_draw_texrect(void) {
    if (pc_rdp.cimg_siz != 2 || !pc_rdp.cimg_addr || !pc_rdp.cimg_width) return;
    int x0 = (int)((pc_rdp.tr_w1 >> 12) & 0xFFFu);
    int y0 = (int)(pc_rdp.tr_w1 & 0xFFFu);
    int x1 = (int)((pc_rdp.tr_w0 >> 12) & 0xFFFu);
    int y1 = (int)(pc_rdp.tr_w0 & 0xFFFu);
    int px0 = x0 >> 2, py0 = y0 >> 2;
    int px1 = (x1 + 3) >> 2, py1 = (y1 + 3) >> 2;
    unsigned int W = pc_rdp.cimg_width;
    unsigned int H = *(volatile unsigned short *)(uintptr_t)0x8002C112U;
    if (H == 0 || H > 1024) H = 240;
    if (px0 < 0) px0 = 0;
    if (py0 < 0) py0 = 0;
    if (px1 > (int)W) px1 = (int)W;
    if (py1 > (int)H) py1 = (int)H;
    if (px0 < (int)pc_rdp.scissor_x0) px0 = (int)pc_rdp.scissor_x0;
    if (py0 < (int)pc_rdp.scissor_y0) py0 = (int)pc_rdp.scissor_y0;
    if (pc_rdp.scissor_x1 && px1 > (int)pc_rdp.scissor_x1) px1 = (int)pc_rdp.scissor_x1;
    if (pc_rdp.scissor_y1 && py1 > (int)pc_rdp.scissor_y1) py1 = (int)pc_rdp.scissor_y1;
    if (px1 <= px0 || py1 <= py0) return;
    unsigned short *fb = (unsigned short *)(uintptr_t)pc_rdp.cimg_addr;
    for (int y = py0; y < py1; y++) {
        int dy4 = y * 4 + 2 - y0;
        long long tn = (long long)pc_rdp.tr_t0 * 128LL + (long long)dy4 * (long long)pc_rdp.tr_dtdy;
        int v = (int)(tn / 4096LL);
        for (int x = px0; x < px1; x++) {
            int dx4 = x * 4 + 2 - x0;
            long long sn = (long long)pc_rdp.tr_s0 * 128LL + (long long)dx4 * (long long)pc_rdp.tr_dsdx;
            int u = (int)(sn / 4096LL);
            unsigned int c = pc_rdp_sample_texel(u, v);
            fb[y * (int)W + x] = (unsigned short)c;
        }
    }
    pc_last_render_fb = pc_rdp.cimg_addr;
}

static void pc_render_dl(unsigned int addr, int depth) {
    if (depth > 8 || !pc_addr_plausible(addr, 8)) return;
    unsigned int *p = (unsigned int *)(uintptr_t)addr;
    for (int i = 0; i < 40000; i++) {
        if (!pc_addr_plausible((unsigned int)(uintptr_t)&p[i * 2], 8)) return;
        unsigned int w0 = p[i * 2], w1 = p[i * 2 + 1];
        unsigned int op = w0 >> 24;
        if (op == 0x00) { /* G_NOOP */ }
        else if (op == 0xDB) {
            if (((w0 >> 16) & 0xFFu) == 0x06u) {
                unsigned int s = (w0 & 0xFFFFu) >> 2;
                if (s < 16) pc_rdp.seg[s] = w1;
            }
        } else if (op == 0xDE) {
            pc_render_dl(w1, depth + 1);
        } else if (op == 0xDF) {
            return;
        } else if (op == 0xED) {
            pc_rdp.scissor_x0 = (w0 & 0xFFFu) >> 2;
            pc_rdp.scissor_y0 = ((w0 >> 12) & 0xFFFu) >> 2;
            pc_rdp.scissor_x1 = ((w1 >> 12) & 0xFFFu) >> 2;
            pc_rdp.scissor_y1 = (w1 & 0xFFFu) >> 2;
        } else if (op == 0xF7) {
            pc_rdp.fill_color = w1;
        } else if (op == 0xF6) {
            pc_rdp_fill_rect(w0, w1);
        } else if (op == 0xFF) {
            pc_rdp.cimg_fmt = (w0 >> 21) & 7u;
            pc_rdp.cimg_siz = (w0 >> 19) & 3u;
            pc_rdp.cimg_width = (w0 & 0xFFFu) + 1u;
            pc_rdp.cimg_addr = pc_rdp_translate(w1);
        } else if (op == 0xFD) {
            pc_rdp.timg_fmt = (w0 >> 21) & 7u;
            pc_rdp.timg_siz = (w0 >> 19) & 3u;
            pc_rdp.timg_width = (w0 & 0xFFFu) + 1u;
            pc_rdp.timg_addr = pc_rdp_translate(w1);
        } else if (op == 0xF0) {
            pc_rdp.tlut_addr = pc_rdp.timg_addr;
        } else if (op == 0xF2) {
            pc_rdp.tile_w = (((w1 >> 12) & 0xFFFu) >> 2) + 1u;
            pc_rdp.tile_h = ((w1 & 0xFFFu) >> 2) + 1u;
        } else if (op == 0xE4) {
            pc_rdp.tr_w0 = w0; pc_rdp.tr_w1 = w1;
        } else if (op == 0xE1) {
            pc_rdp.tr_s0 = (w1 >> 16) & 0xFFFFu;
            pc_rdp.tr_t0 = w1 & 0xFFFFu;
        } else if (op == 0xF1) {
            pc_rdp.tr_dsdx = (w1 >> 16) & 0xFFFFu;
            pc_rdp.tr_dtdy = w1 & 0xFFFFu;
        } else if (op == 0xE0) {
            pc_rdp_draw_texrect();
        }
    }
}

static void pc_save_frame(const char *path) {
    if (!path || !pc_last_render_fb) return;
    unsigned int W = pc_rdp.cimg_width ? pc_rdp.cimg_width : 320;
    unsigned int H = *(volatile unsigned short *)(uintptr_t)0x8002C112U;
    if (H == 0 || H > 1024) H = 240;
    if (!pc_addr_plausible(pc_last_render_fb, W * H * 2)) return;
    unsigned short *fb = (unsigned short *)(uintptr_t)pc_last_render_fb;
    unsigned long nonzero = 0, sum = 0;
    for (unsigned int i = 0; i < W * H; i++) { if (fb[i]) nonzero++; sum += fb[i]; }
    FILE *f = fopen(path, "wb");
    if (f) {
        fprintf(f, "P6\n%u %u\n255\n", W, H);
        for (unsigned int i = 0; i < W * H; i++) {
            unsigned int c = fb[i];
            unsigned int r = (c >> 11) & 0x1F, g = (c >> 6) & 0x1F, b = (c >> 1) & 0x1F;
            fputc((r << 3) | (r >> 2), f);
            fputc((g << 3) | (g >> 2), f);
            fputc((b << 3) | (b >> 2), f);
        }
        fclose(f);
    }
    fprintf(stderr, "[rt] frame dump: %ux%u fb=0x%x nonzero=%lu sum=%lu\n",
            W, H, pc_last_render_fb, nonzero, sum);
}

void osSpTaskStartGo(void *task) {
    unsigned int *t = (unsigned int *)task;
    pc_sp_tasks++;
    if (t && pc_addr_plausible(t[12], 8)) pc_render_dl(t[12], 0);
    pc_post_event(4);
    pc_post_event(9);
}
void osViSwapBuffer(uintptr_t framebuffer) {
    unsigned int vc = *(volatile unsigned int *)(uintptr_t)0x80027784U;
    pc_swaps++;
    if (vc) {
        *(volatile unsigned short *)(uintptr_t)vc = (unsigned short)(*(volatile unsigned short *)(uintptr_t)vc | 0x10);
        *(volatile unsigned int *)(uintptr_t)(vc + 4) = (unsigned int)framebuffer;
    }
}
void func_80116410(void) {
    unsigned int curr = *(volatile unsigned int *)(uintptr_t)0x80027780U;
    unsigned int next = *(volatile unsigned int *)(uintptr_t)0x80027784U;
    if (curr && next) {
        unsigned int *c = (unsigned int *)(uintptr_t)curr;
        unsigned int *n = (unsigned int *)(uintptr_t)next;
        if (n[4]) {
            c[4] = n[4];
            c[5] = n[5];
            ((volatile unsigned short *)c)[1] = ((volatile unsigned short *)n)[1];
        }
    }
}
void osUnmapTLB(int idx) { (void)idx; }
void osWritebackDCacheAll(void) {}
int  osSetTimer(void *timer, unsigned long long count, unsigned long long interval, void *mq, uintptr_t msg) {
    (void)timer; (void)count; (void)interval;
    if (mq) pc_send_mesg(mq, msg, 0, 0);
    return 0;
}
int __osSiRawStartDma(int dir, void *ram) {
    (void)dir; (void)ram;
    pc_post_event(5);
    return 0;
}
