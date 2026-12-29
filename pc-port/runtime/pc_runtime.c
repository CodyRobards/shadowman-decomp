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
#include <math.h>
#include "pc_low_fixups.h"

static void pc_save_frame(const char *path);
static int pc_addr_plausible(unsigned int a, unsigned int len);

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
        if (active) {
            pc_post_event(7);
            unsigned int vc = *(volatile unsigned int *)(uintptr_t)0x80027784U;
            if (vc > 0x100000u && vc < 0x81000000u) {
                void *mq = (void *)(uintptr_t)*(volatile unsigned int *)(uintptr_t)(vc + 0x10u);
                uintptr_t msg = (uintptr_t)*(volatile unsigned int *)(uintptr_t)(vc + 0x14u);
                if (mq && mq != MAP_FAILED) pc_send_mesg(mq, msg, 0, 0);
            }
        }
    }
    return NULL;
}

static unsigned int pc_be32(const unsigned char *p);
static unsigned short pc_be16(const unsigned char *p);
static int pc_low_tables_fixed;
static int pc_low_records_fixed;
static int pc_low_cmds_fixed;
static int pc_low_frustum_fixed;
static int pc_low_boot_fixed;
static unsigned int pc_fix_lo, pc_fix_hi = 0xFFFFFFFFu;
static int pc_in_fix_range(unsigned int a) { return a >= pc_fix_lo && a < pc_fix_hi; }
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
    if (!pc_low_frustum_fixed) {
        pc_low_frustum_fixed = 1;
        /* D_202334: 24 pointers to six frustum/plane coefficient floats. */
        for (int i = 0; i < 24; i++) {
            unsigned char *p = (unsigned char *)0x202334UL + i * 4;
            unsigned int v = ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) |
                             ((unsigned int)p[2] << 8) | p[3];
            *(unsigned int *)p = v;
        }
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
    /* Each descriptor points at a big-endian s16 list of model IDs. */
    for (int i = 0; i < 40; i++) {
        unsigned char *p = (unsigned char *)0x200468UL + i * 12;
        unsigned int ptr = *(unsigned int *)p;
        int cnt = *(short *)(p + 4);
        if (ptr >= 0x200000u && ptr < 0x2F0000u && cnt > 0 && cnt < 64) {
            unsigned char *q = (unsigned char *)(uintptr_t)ptr;
            for (int k = 0; k < cnt; k++) {
                unsigned short w = (unsigned short)((q[0] << 8) | q[1]);
                *(unsigned short *)q = w;
                q += 2;
            }
        }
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
    if (pc_in_fix_range(0x201424UL)) {
        for (int i = 0; i < 5; i++) {
            unsigned char *p = (unsigned char *)0x201424UL + i * 4;
            unsigned int v = ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) | ((unsigned int)p[2] << 8) | p[3];
            *(unsigned int *)p = v;
        }
    }
    if (pc_in_fix_range(0x2025F0UL)) {
        for (int i = 0; i < 3; i++) {
            unsigned char *p = (unsigned char *)0x2025F0UL + i * 4;
            unsigned int v = ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) | ((unsigned int)p[2] << 8) | p[3];
            *(unsigned int *)p = v;
        }
    }
    {
        static const unsigned int font_bases[3] = { 0x1007A0UL, 0x100F80UL, 0x101760UL };
        for (int f = 0; f < 3; f++) {
            if (!pc_in_fix_range(font_bases[f])) continue;
            for (int i = 0; i < 128; i++) {
                unsigned char *r = (unsigned char *)(uintptr_t)font_bases[f] + 0xE0 + i * 8;
                unsigned short w = (unsigned short)((r[0] << 8) | r[1]);
                unsigned int t = ((unsigned int)r[4] << 24) | ((unsigned int)r[5] << 16) | ((unsigned int)r[6] << 8) | r[7];
                *(unsigned short *)(r + 0) = w;
                *(unsigned int *)(r + 4) = t;
            }
        }
    }
    if (pc_in_fix_range(0x216C5CUL)) {
        /* 37 low-overlay 0x50-byte records: 12 big-endian u32/float fields each. */
        for (int i = 0; i < 37; i++) {
            unsigned char *p = (unsigned char *)(uintptr_t)(0x216C5CUL + (unsigned long)i * 0x50UL);
            for (int k = 0; k < 12; k++) {
                unsigned char *q = p + k * 4;
                unsigned int v = ((unsigned int)q[0] << 24) | ((unsigned int)q[1] << 16) |
                                 ((unsigned int)q[2] << 8) | q[3];
                *(unsigned int *)q = v;
            }
        }
    }
    if (pc_in_fix_range(0x2177F4UL)) {
        /* 37 pointer records of 0x20 bytes pointing at the records above. */
        for (int i = 0; i < 37; i++) {
            unsigned char *p = (unsigned char *)(uintptr_t)(0x2177F4UL + (unsigned long)i * 0x20UL);
            for (int k = 0; k < 8; k++) {
                unsigned char *q = p + k * 4;
                unsigned int v = ((unsigned int)q[0] << 24) | ((unsigned int)q[1] << 16) |
                                 ((unsigned int)q[2] << 8) | q[3];
                *(unsigned int *)q = v;
            }
        }
    }
    if (pc_in_fix_range(0x2186F8UL)) {
        /* 0x2186F8..0x218707: 3-float offset vector followed by a float threshold. */
        for (int i = 0; i < 4; i++) {
            unsigned char *q = (unsigned char *)(uintptr_t)(0x2186F8UL + (unsigned long)i * 4UL);
            *(unsigned int *)q = ((unsigned int)q[0] << 24) | ((unsigned int)q[1] << 16) |
                                 ((unsigned int)q[2] << 8) | q[3];
        }
    }
    if (pc_in_fix_range(0x200E6CUL)) {
        /* D_200E6C: 11 big-endian pointers to E200E6C/Set record groups. */
        for (int i = 0; i < 11; i++) {
            unsigned char *q = (unsigned char *)0x200E6CUL + i * 4;
            unsigned int v = ((unsigned int)q[0] << 24) | ((unsigned int)q[1] << 16) |
                             ((unsigned int)q[2] << 8) | q[3];
            *(unsigned int *)q = v;
        }
        static const unsigned int egroups[6][2] = {
            { 0x200648UL, 4 }, { 0x2007A0UL, 6 }, { 0x20092CUL, 2 },
            { 0x2009D8UL, 4 }, { 0x200C84UL, 6 }, { 0x200DFCUL, 2 }
        };
        static const int eoffs[11] = { 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C };
        for (int g = 0; g < 6; g++) {
            if (!pc_in_fix_range(egroups[g][0])) continue;
            for (unsigned int r = 0; r < egroups[g][1]; r++) {
                unsigned char *p = (unsigned char *)(uintptr_t)(egroups[g][0] + r * 0x38UL);
                for (int k = 0; k < 11; k++) {
                    unsigned char *q = p + eoffs[k];
                    unsigned int v = ((unsigned int)q[0] << 24) | ((unsigned int)q[1] << 16) |
                                     ((unsigned int)q[2] << 8) | q[3];
                    *(unsigned int *)q = v;
                }
            }
        }
    }
    if (pc_in_fix_range(0x203A10UL)) {
        /* D_203A10: 549 big-endian SpawnDefinition records of 0x2C bytes. */
        for (int i = 0; i < 549; i++) {
            unsigned char *p = (unsigned char *)(uintptr_t)(0x203A10UL + (unsigned long)i * 0x2CUL);
            static const int offs32[8] = { 0x00, 0x08, 0x0C, 0x10, 0x14, 0x1C, 0x20, 0x24 };
            for (int k = 0; k < 8; k++) {
                unsigned char *q = p + offs32[k];
                unsigned int v = ((unsigned int)q[0] << 24) | ((unsigned int)q[1] << 16) |
                                 ((unsigned int)q[2] << 8) | q[3];
                *(unsigned int *)q = v;
            }
            static const int offs16[6] = { 0x04, 0x06, 0x18, 0x1A, 0x28, 0x2A };
            for (int k = 0; k < 6; k++) {
                unsigned char *q = p + offs16[k];
                unsigned short w = (unsigned short)((q[0] << 8) | q[1]);
                *(unsigned short *)q = w;
            }
        }
    }
    if (pc_in_fix_range(0x202520UL)) {
        /* D_202520: 4 VideoConfig records of 15 big-endian u16 key bindings. */
        for (int i = 0; i < 4 * 15; i++) {
            unsigned char *q = (unsigned char *)(uintptr_t)(0x202520UL + (unsigned long)i * 2UL);
            *(unsigned short *)q = (unsigned short)((q[0] << 8) | q[1]);
        }
    }
    if (pc_in_fix_range(0x2D7100UL)) {
        /* D_2D7100: 13 rows of {u16 key, u16 pad, 6 language string pointers}. */
        for (int i = 0; i < 13; i++) {
            unsigned char *r = (unsigned char *)(uintptr_t)(0x2D7100UL + (unsigned long)i * 0x1CUL);
            *(unsigned short *)(r + 0) = (unsigned short)((r[0] << 8) | r[1]);
            *(unsigned short *)(r + 2) = (unsigned short)((r[2] << 8) | r[3]);
            for (int k = 0; k < 6; k++) {
                unsigned char *q = r + 4 + k * 4;
                *(unsigned int *)q = ((unsigned int)q[0] << 24) | ((unsigned int)q[1] << 16) |
                                     ((unsigned int)q[2] << 8) | q[3];
            }
        }
    }
    if (pc_in_fix_range(0x2D6D80UL)) {
        for (int i = 0; i < 13; i++) {
            unsigned char *p = (unsigned char *)0x2D6D80UL + i * 4;
            unsigned int v = ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) |
                             ((unsigned int)p[2] << 8) | p[3];
            *(unsigned int *)p = v;
        }
    }
    /* Low-overlay double tables referenced through symbols (not literal casts):
       sin/cos approximation coefficients at 0x1023F0 and 0x1024B0. */
    {
        static const unsigned int dbl_tabs[2] = { 0x1023F0UL, 0x1024B0UL };
        for (int t = 0; t < 2; t++) {
            if (!pc_in_fix_range(dbl_tabs[t])) continue;
            for (int i = 0; i < 5; i++) {
                unsigned char *p = (unsigned char *)(uintptr_t)(dbl_tabs[t] + (unsigned int)i * 8);
                unsigned long long v = ((unsigned long long)p[0] << 56) | ((unsigned long long)p[1] << 48) |
                                       ((unsigned long long)p[2] << 40) | ((unsigned long long)p[3] << 32) |
                                       ((unsigned long long)p[4] << 24) | ((unsigned long long)p[5] << 16) |
                                       ((unsigned long long)p[6] << 8) | (unsigned long long)p[7];
                *(unsigned long long *)p = v;
            }
        }
    }
    if (pc_in_fix_range(0x1024F0UL)) {
        unsigned char *p = (unsigned char *)(uintptr_t)0x1024F0UL;
        unsigned int v = ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) |
                         ((unsigned int)p[2] << 8) | p[3];
        *(unsigned int *)p = v;
    }
    if (pc_in_fix_range(0x201FD0UL)) {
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
    }
    if (pc_in_fix_range(0x209890UL)) {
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
    }
    for (int i = 0; i < PC_LOW_FIXUP_COUNT; i++) {
        unsigned int a = pc_low_fixup_addr[i];
        unsigned char *p = (unsigned char *)(uintptr_t)a;
        if (a < 0x200000UL) {
            if (pc_low_boot_fixed) continue;
        } else if (!pc_in_fix_range(a)) {
            continue;
        }
        if (pc_low_fixup_size[i] == 8) {
            unsigned long long v = ((unsigned long long)p[0] << 56) | ((unsigned long long)p[1] << 48) |
                                   ((unsigned long long)p[2] << 40) | ((unsigned long long)p[3] << 32) |
                                   ((unsigned long long)p[4] << 24) | ((unsigned long long)p[5] << 16) |
                                   ((unsigned long long)p[6] << 8) | (unsigned long long)p[7];
            *(unsigned long long *)p = v;
        } else if (pc_low_fixup_size[i] == 4) {
            unsigned int v = ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) |
                             ((unsigned int)p[2] << 8) | p[3];
            *(unsigned int *)p = v;
        } else if (pc_low_fixup_size[i] == 2) {
            unsigned short v = (unsigned short)((p[0] << 8) | p[1]);
            *(unsigned short *)p = v;
        }
    }
    pc_low_boot_fixed = 1;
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

static void pc_seed_probes(void) {
    /* D_80044EB0..D_800453D8: 15 collision sweep probes (SweepProbe, 0x58 bytes each). */
    for (int i = 0; i < 15; i++) {
        const unsigned char *rom = (const unsigned char *)(uintptr_t)(0xB0000000UL + 0x45AB0UL + (unsigned int)i * 0x58);
        unsigned char *dst = (unsigned char *)0x80044EB0UL + (unsigned int)i * 0x58;
        for (int k = 0; k < 5; k++) *(unsigned int *)(dst + k * 4) = pc_be32(rom + k * 4);
        for (int k = 0; k < 4; k++) *(unsigned short *)(dst + 0x14 + k * 2) = pc_be16(rom + 0x14 + k * 2);
        for (int k = 0; k < 15; k++) *(unsigned int *)(dst + 0x1C + k * 4) = pc_be32(rom + 0x1C + k * 4);
    }
}

static void pc_seed_raw_image(void) {
    /* Low-overlay font glyph bitmaps: pointer targets 0x8001fe10..0x80026220 (ROM 0x20A10..). */
    memcpy((void *)0x8001FE00UL, (const void *)(0xB0000000UL + 0x20A00UL), 0x6600UL);
    /* D_8002D444 animation channel-order enable bytes (ROM 0x2E044). */
    memcpy((void *)0x8002D444UL, (const void *)(0xB0000000UL + 0x2E044UL), 0x20UL);
}

static void pc_seed_ui_tables(void) {
    /* D_8002CAF8: 49 0x20-byte TextValue records (ROM 0x2D6F8):
       {u32 ptr, u32 type, u16 flags, s16 digits, f32 mask, f32 high,
        f32 low, u32 choices, u32 callback}. */
    for (int i = 0; i < 49; i++) {
        const unsigned char *rom = (const unsigned char *)(uintptr_t)(0xB0000000UL + 0x2D6F8UL + (unsigned int)i * 0x20);
        unsigned char *dst = (unsigned char *)(0x8002CAF8UL + (unsigned long)i * 0x20UL);
        *(unsigned int *)(dst + 0x00) = pc_be32(rom + 0x00);
        *(unsigned int *)(dst + 0x04) = pc_be32(rom + 0x04);
        *(unsigned short *)(dst + 0x08) = pc_be16(rom + 0x08);
        *(unsigned short *)(dst + 0x0A) = pc_be16(rom + 0x0A);
        *(unsigned int *)(dst + 0x0C) = pc_be32(rom + 0x0C);
        *(unsigned int *)(dst + 0x10) = pc_be32(rom + 0x10);
        *(unsigned int *)(dst + 0x14) = pc_be32(rom + 0x14);
        *(unsigned int *)(dst + 0x18) = pc_be32(rom + 0x18);
        *(unsigned int *)(dst + 0x1C) = pc_be32(rom + 0x1C);
    }
    /* D_8002D118: 21 low-address UI function pointer table entries (ROM 0x2DD18). */
    for (int i = 0; i < 21; i++) {
        const unsigned char *rom = (const unsigned char *)(uintptr_t)(0xB0000000UL + 0x2DD18UL + (unsigned int)i * 4);
        *(unsigned int *)(0x8002D118UL + (unsigned int)i * 4) = pc_be32(rom);
    }
    /* D_800309F0: 17 localized level-name records (7 words: id + 6 language names), ROM 0x315F0. */
    for (int i = 0; i < 17 * 7; i++) {
        const unsigned char *rom = (const unsigned char *)(uintptr_t)(0xB0000000UL + 0x315F0UL + (unsigned int)i * 4);
        *(unsigned int *)(0x800309F0UL + (unsigned int)i * 4) = pc_be32(rom);
    }
    /* D_8001E5B0: 0x1FF sound/callback table records (3 words each), ROM 0x1F1B0. */
    for (int i = 0; i < 0x1FF * 3; i++) {
        const unsigned char *rom = (const unsigned char *)(uintptr_t)(0xB0000000UL + 0x1F1B0UL + (unsigned int)i * 4);
        *(unsigned int *)(0x8001E5B0UL + (unsigned int)i * 4) = pc_be32(rom);
    }
    /* D_8002C260: 2-byte font bit-depth selector (0=4bpp/IA4, 1=8bpp/IA8), ROM 0x2CE60. */
    {
        const unsigned char *p = (const unsigned char *)(uintptr_t)(0xB0000000UL + 0x2CE60UL);
        *(unsigned char *)0x8002C260UL = p[0];
        *(unsigned char *)0x8002C261UL = p[1];
    }
    /* D_8002D180: 3 low-overlay font descriptor pointers + terminator (ROM 0x2DD80). */
    for (int i = 0; i < 4; i++) {
        const unsigned char *rom = (const unsigned char *)(uintptr_t)(0xB0000000UL + 0x2DD80UL + (unsigned int)i * 4);
        *(unsigned int *)(0x8002D180UL + (unsigned int)i * 4) = pc_be32(rom);
    }
}

static void pc_seed_initial_data(void) {
    /* Animation/track tables live in the boot-loaded 1MB image at
       RAM addr = ROM offset + 0x7FFFF400, but the host is little-endian. */
    {
        /* D_800374B4: 798 track records of 0xC bytes (u32 owner, u16 id, u16 slot, u32 ptr). */
        static const unsigned int off32[2] = { 0, 8 };
        for (int i = 0; i < 798; i++) {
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
        pc_seed_probes();
        pc_seed_ui_tables();
        /* D_80045404 points at the first object group state (D_80044EB0). */
        *(unsigned int *)0x80045400UL = pc_be32((unsigned char *)(uintptr_t)0xB0046000UL);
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
    /* 0x80046380 data block and 0x80046398..0x80046560 menu label pointer tables. */
    pc_seed_rom_words(0x80046380u, 0x80046398u);
    pc_seed_rom_words(0x80046398u, 0x80046560u);
}

static void pc_seed_n64_static(void) {
    /* Populate numeric KSEG0 addresses the game dereferences directly from
       low data tables. */
    pc_seed_static_45e00();
    /* Renderer feature flags and screen/camera defaults at 0x8002C0F0:
       D_8002C0F0 flags (0x6c enables 3D object rendering and lighting),
       D_8002C0F4 far plane (20000.0f), D_8002C0F8/F_C screen dimensions. */
    pc_seed_rom_words(0x8002C0F0u, 0x8002C100u);
    /* Static identity/rotation matrices at 0x8002D360/D390/D3C0 and the
       four 1.0f input defaults at 0x8002D410. */
    pc_seed_rom_words(0x8002D360u, 0x8002D3F0u);
    pc_seed_rom_words(0x8002D410u, 0x8002D420u);
    /* D_8002D428: 4 controller-style choice string pointers (ROM 0x2E028). */
    pc_seed_rom_words(0x8002D428u, 0x8002D438u);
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


void pc_frame_tick(void) {
    pc_frames++;
    if (getenv("PC_PAD_TEST")) {
        unsigned short btn = 0;
        unsigned long f = pc_frames % 120;
        const volatile unsigned int *mgr = (const volatile unsigned int *)(uintptr_t)0x800596B0UL;
        unsigned int cur = mgr[0x28 / 4];
        unsigned int flags = (mgr[0x36 / 4] >> 16) & 0xffffu;
        if (getenv("PC_PAD_MENU_NAV")) {
            static int stage, downs, target = -1, press_kind;
            static unsigned long t0, press_start, last_press;
            static unsigned short press_btn;
            static const char *seq;
            static int seq_loaded, seq_idx;
            if (target < 0) {
                const char *e = getenv("PC_PAD_NAV_DOWNS");
                target = e ? atoi(e) : 1;
            }
            if (!seq_loaded) {
                seq = getenv("PC_PAD_NAV_SEQ");
                seq_loaded = 1;
            }
            if (press_btn) {
                if (pc_frames < press_start + 4) {
                    btn = press_btn;
                } else {
                    press_btn = 0;
                    t0 = pc_frames;
                    if (press_kind == 1) stage = 1;
                    else if (press_kind == 2) stage = 3;
                }
            } else if (stage == 0) {
                if (cur != 0 && flags == 0) {
                    stage = 1;
                    t0 = pc_frames;
                } else if (cur == 0 && flags != 0 &&
                           (last_press == 0 || pc_frames >= last_press + 300) &&
                           f >= 20 && f < 26) {
                    btn = 0x1000;
                    if (f == 20) last_press = pc_frames;
                }
            } else if (stage == 1) {
                if (pc_frames >= t0 + 40) {
                    if (seq != 0) {
                        if (seq[seq_idx] == 0) {
                            stage = 3;
                        } else {
                            char tok[16];
                            int j = 0;
                            while (seq[seq_idx] && seq[seq_idx] != ',' && j < 15) tok[j++] = seq[seq_idx++];
                            tok[j] = 0;
                            if (seq[seq_idx] == ',') seq_idx++;
                            unsigned short key = 0;
                            if (strcmp(tok, "down") == 0) key = 0x0400;
                            else if (strcmp(tok, "up") == 0) key = 0x0800;
                            else if (strcmp(tok, "left") == 0) key = 0x0200;
                            else if (strcmp(tok, "right") == 0) key = 0x0100;
                            else if (strcmp(tok, "cr") == 0) key = 0x0001;
                            else if (strcmp(tok, "cl") == 0) key = 0x0002;
                            else if (strcmp(tok, "a") == 0) key = 0x8000;
                            else if (strcmp(tok, "b") == 0) key = 0x4000;
                            else if (strcmp(tok, "z") == 0) key = 0x2000;
                            else if (strcmp(tok, "start") == 0) key = 0x1000;
                            else if (strcmp(tok, "l") == 0) key = 0x0020;
                            else if (strcmp(tok, "r") == 0) key = 0x0010;
                            if (key) {
                                press_btn = key;
                                press_kind = 1;
                                press_start = pc_frames;
                            }
                        }
                    } else if (downs < target) {
                        press_btn = 0x0400;
                        press_kind = 1;
                        press_start = pc_frames;
                        downs++;
                    } else {
                        press_btn = 0x8000;
                        press_kind = 2;
                        press_start = pc_frames;
                    }
                }
            }
        } else if (getenv("PC_PAD_MENU_HOLD")) {
            static unsigned long last_press;
            if (cur == 0 && flags != 0 && (last_press == 0 || pc_frames >= last_press + 300) && f >= 20 && f < 26) {
                btn = 0x1000;
                if (f == 20) last_press = pc_frames;
            }
        } else if (getenv("PC_PAD_STRESS")) {
            static unsigned long long rs;
            static int rs_init;
            static unsigned long hold_until;
            static unsigned short held_btn;
            static signed char held_sx, held_sy;
            if (!rs_init) {
                const char *seed_env = getenv("PC_PAD_STRESS_SEED");
                rs = seed_env ? strtoull(seed_env, NULL, 0) : 0x9e3779b97f4a7c15ULL;
                if (rs == 0) rs = 0x9e3779b97f4a7c15ULL;
                rs_init = 1;
            }
            if (pc_frames >= hold_until) {
                rs = rs * 6364136223846793005ULL + 1442695040888963407ULL;
                unsigned int r = (unsigned int)(rs >> 32);
                static const unsigned short pool[16] = {
                    0, 0, 0x0400, 0x0800, 0x0200, 0x0100, 0x8000, 0x4000,
                    0x2000, 0x0010, 0x0020, 0x0001, 0x0002, 0x1000, 0x0100, 0x0800
                };
                held_btn = pool[(r >> 8) & 15];
                if ((r & 7) == 0) held_btn |= pool[(r >> 12) & 15];
                held_sx = ((r >> 16) & 7) == 0 ? (signed char)((int)((r >> 19) & 0xFF) - 128) : 0;
                held_sy = ((r >> 27) & 7) == 0 ? (signed char)((int)((r >> 3) & 0xFF) - 128) : 0;
                hold_until = pc_frames + 3 + ((r >> 24) & 15);
            }
            *(volatile unsigned short *)(uintptr_t)(0x80058F08UL + 0x2C) = held_btn;
            *(volatile signed char *)(uintptr_t)(0x80058F08UL + 0x2E) = held_sx;
            *(volatile signed char *)(uintptr_t)(0x80058F08UL + 0x2F) = held_sy;
            return;
        } else if (getenv("PC_PAD_ROAM")) {
            unsigned long ph = (pc_frames / 180) % 12;
            signed char sx = 0, sy = 100;
            if (ph == 1) sx = 100;
            else if (ph == 2) { sx = 100; sy = 0; }
            else if (ph == 3) { sx = 100; sy = -100; }
            else if (ph == 4) sy = -100;
            else if (ph == 5) { sx = -100; sy = -100; }
            else if (ph == 6) { sx = -100; sy = 0; }
            else if (ph == 7) { sx = -100; sy = 100; }
            else if (ph == 8) { sx = 0; sy = 0; }
            else if (ph == 9) { sx = 70; sy = 70; }
            else if (ph == 10) { sx = -70; sy = 70; }
            if ((pc_frames % 53) >= 48) btn |= 0x8000;
            if ((pc_frames % 97) >= 91) btn |= 0x2000;
            if ((pc_frames % 149) >= 143) btn |= 0x0100;
            if ((pc_frames % 211) >= 204) btn |= 0x4000;
            *(volatile unsigned short *)(uintptr_t)(0x80058F08UL + 0x2C) = btn;
            *(volatile signed char *)(uintptr_t)(0x80058F08UL + 0x2E) = sx;
            *(volatile signed char *)(uintptr_t)(0x80058F08UL + 0x2F) = sy;
            return;
        } else if (getenv("PC_PAD_PLAY_CYCLE")) {
            unsigned long t = (pc_frames + 240) % 600;
            signed char sx = 0, sy = 0;
            if (t < 60) sy = 90;
            else if (t < 120) sy = -90;
            else if (t < 160) sx = 90;
            else if (t < 200) sx = -90;
            else if (t < 260) { sy = 90; btn = 0x8000; }
            else if (t < 320) { sy = 90; btn = 0x4000; }
            else if (t < 380) btn = 0x2000;
            else if (t < 440) btn = 0x0100;
            else if (t < 500) btn = 0x0200;
            else if (t < 560) btn = 0x0001;
            else btn = 0x0010;
            *(volatile unsigned short *)(uintptr_t)(0x80058F08UL + 0x2C) = btn;
            *(volatile signed char *)(uintptr_t)(0x80058F08UL + 0x2E) = sx;
            *(volatile signed char *)(uintptr_t)(0x80058F08UL + 0x2F) = sy;
            return;
        } else if (f >= 20 && f < 26) btn = 0x1000;
        else if (f >= 60 && f < 66) btn = 0x8000;
        *(volatile unsigned short *)(uintptr_t)(0x80058F08UL + 0x2C) = btn;
        *(volatile signed char *)(uintptr_t)(0x80058F08UL + 0x2E) = 0;
        *(volatile signed char *)(uintptr_t)(0x80058F08UL + 0x2F) = 0;
    }
}
void pc_log(const char *s) { (void)s; }
static void pc_unswap_word_bytes(const unsigned char *src, unsigned char *dst) {
    dst[0] = src[3]; dst[1] = src[2]; dst[2] = src[1]; dst[3] = src[0];
}
void pc_fixup_ui_page_record(void *p) {
    unsigned char *b = (unsigned char *)p;
    if (!b) return;
    /* e+0x10: s16 x, s16 y (32-bit swapped as one word -> swap 16-bit halves). */
    unsigned char t0 = b[0x10], t1 = b[0x11];
    b[0x10] = b[0x12]; b[0x11] = b[0x13];
    b[0x12] = t0; b[0x13] = t1;
    /* e+0x14..0x17: byte/layout fields restore original big-endian byte order. */
    unsigned char a = b[0x14], c = b[0x15], d = b[0x16], e = b[0x17];
    b[0x14] = e; b[0x15] = d; b[0x16] = c; b[0x17] = a;
}
void pc_fixup_ui_text_node(void *p) {
    unsigned char *b = (unsigned char *)p;
    unsigned char o[16];
    if (!b) return;
    for (int w = 0; w < 4; w++) pc_unswap_word_bytes(b + 0x18 + w * 4, o + w * 4);
    unsigned x = ((unsigned)o[0] << 8) | o[1];
    unsigned y = ((unsigned)o[2] << 8) | o[3];
    unsigned align = ((unsigned)o[4] << 8) | o[5];
    unsigned flags = ((unsigned)o[6] << 8) | o[7];
    short font = (short)(((unsigned)o[8] << 8) | o[9]);
    b[0x18] = (unsigned char)x; b[0x19] = (unsigned char)(x >> 8);
    b[0x1a] = (unsigned char)y; b[0x1b] = (unsigned char)(y >> 8);
    b[0x1c] = (unsigned char)align; b[0x1d] = (unsigned char)(align >> 8);
    b[0x1e] = (unsigned char)flags; b[0x1f] = (unsigned char)(flags >> 8);
    *(short *)(b + 0x20) = font;
    b[0x22] = o[10]; b[0x23] = o[11]; b[0x24] = o[12];
    b[0x25] = o[13]; b[0x26] = o[14]; b[0x27] = o[15];
}
void pc_fixup_ui_image_node(void *p) {
    unsigned char *b = (unsigned char *)p;
    unsigned char o[12];
    if (!b) return;
    for (int w = 0; w < 3; w++) pc_unswap_word_bytes(b + 0x18 + w * 4, o + w * 4);
    b[0x18] = o[1]; b[0x19] = o[0];
    b[0x1a] = o[3]; b[0x1b] = o[2];
    b[0x1c] = o[4]; b[0x1d] = o[5];
    b[0x1e] = o[7]; b[0x1f] = o[6];
    b[0x20] = o[8]; b[0x21] = o[9]; b[0x22] = o[10]; b[0x23] = o[11];
}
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

static void pc_seed_raw_image(void);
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
    pc_seed_raw_image();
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
float func_8011B7E0(float y, float x) { return atan2f(y, x); }
double func_8011B5E0(double x) { return asin(x); }
long long func_8011CA50(long long a, long long b) { return b ? a / b : 0; }
long long func_8011D040(long long a, long long b) { return b ? a % b : 0; }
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
        if ((uintptr_t)alias < 0x202394UL && (uintptr_t)alias + size > 0x202334UL)
            pc_low_frustum_fixed = 0;
        if ((uintptr_t)alias < 0x219B4CUL && (uintptr_t)alias + size > 0x2190B8UL)
            pc_low_records_fixed = 0;
        if ((uintptr_t)alias < 0x218A40UL && (uintptr_t)alias + size > 0x2188A0UL)
            pc_low_cmds_fixed = 0;
        pc_fix_lo = (unsigned int)(uintptr_t)alias;
        pc_fix_hi = pc_fix_lo + size;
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

typedef struct {
    short x, y, z;
    unsigned short flag;
    short s, t;
    unsigned char r, g, b, a;
} PcVtx3D;
typedef struct {
    float mv[4][4];
    float proj[4][4];
    float mv_stack[8][4][4];
    float proj_stack[8][4][4];
    int mv_sp, proj_sp;
    unsigned int geom;
    unsigned int tex_on, tex_tile;
    float tex_scale_s, tex_scale_t;
    unsigned int prim, env, fog, blend;
    unsigned int combine_h, combine_l;
    unsigned int othermode_l, othermode_h;
    int vp_scale[4], vp_trans[4];
    PcVtx3D vtx[32];
    struct {
        unsigned int fmt, siz, line, tmem, tile, pal, cmt, maskt, shiftt, cms, masks, shifts;
        unsigned int w, h;
    } tile[8];
    unsigned int tex_img_addr, tex_img_fmt, tex_img_siz;
    unsigned int tlut_addr, tlut_count;
} PcGfx3D;
static PcGfx3D pc_gfx;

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
    if (pc_rdp.cimg_siz != 2 || !pc_rdp.cimg_addr || !pc_rdp.cimg_width || !pc_addr_plausible(pc_rdp.cimg_addr, 2)) return;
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

static int pc_tex_check(unsigned int addr, unsigned int len) {
    return pc_addr_plausible(addr, len);
}
static int pc_rdp_sample_rgba(int u, int v, int *out_r, int *out_g, int *out_b, int *out_a) {
    unsigned int ti = 0;
    unsigned int fmt = pc_gfx.tile[ti].fmt;
    unsigned int siz = pc_gfx.tile[ti].siz;
    unsigned int W = pc_gfx.tile[ti].w ? pc_gfx.tile[ti].w : pc_rdp.timg_width;
    unsigned int H = pc_gfx.tile[ti].h ? pc_gfx.tile[ti].h : pc_rdp.tile_h;
    if (!W || !pc_rdp.timg_addr) return 0;
    if (H) {
        if ((unsigned)v >= H) v %= (int)H;
    } else if (pc_rdp.tile_h) {
        if ((unsigned)v >= (unsigned)pc_rdp.tile_h) v %= (int)pc_rdp.tile_h;
    }
    if ((unsigned)u >= W) u %= (int)W;
    if (u < 0) u = 0;
    if (v < 0) v = 0;
    unsigned int stride = pc_gfx.tile[ti].line * 8u;
    if (!stride) {
        if (siz == 0) stride = (((W + 1u) / 2u) + 7u) & ~7u;
        else if (siz == 1) stride = (W + 7u) & ~7u;
        else if (siz == 2) stride = (W * 2u + 7u) & ~7u;
        else stride = (W * 4u + 7u) & ~7u;
    }
    unsigned int addr = pc_rdp.timg_addr;
    unsigned int bytev = 0, nib = 0, raw16 = 0;
    const unsigned char *p3 = NULL;
    if (siz <= 1) {
        unsigned long long a;
        if (siz == 1) {
            a = (unsigned long long)addr + (unsigned long long)(unsigned int)v * stride + (unsigned int)u;
            if (a > 0xFFFFFFFFULL || !pc_tex_check((unsigned int)a, 1)) return 0;
            bytev = *(const unsigned char *)(uintptr_t)(unsigned int)a;
        } else {
            a = (unsigned long long)addr + (unsigned long long)(unsigned int)v * stride + ((unsigned int)u >> 1);
            if (a > 0xFFFFFFFFULL || !pc_tex_check((unsigned int)a, 1)) return 0;
            unsigned char bv = *(const unsigned char *)(uintptr_t)(unsigned int)a;
            nib = (u & 1) ? (bv & 0x0Fu) : (bv >> 4);
        }
    } else if (siz == 2) {
        unsigned long long a = (unsigned long long)addr + (unsigned long long)(unsigned int)v * stride + (unsigned int)u * 2u;
        if (a > 0xFFFFFFFFULL || !pc_tex_check((unsigned int)a, 2)) return 0;
        const unsigned char *p = (const unsigned char *)(uintptr_t)(unsigned int)a;
        raw16 = ((unsigned int)p[0] << 8) | p[1];
    } else {
        unsigned long long a = (unsigned long long)addr + (unsigned long long)(unsigned int)v * stride + (unsigned int)u * 4u;
        if (a > 0xFFFFFFFFULL || !pc_tex_check((unsigned int)a, 4)) return 0;
        p3 = (const unsigned char *)(uintptr_t)(unsigned int)a;
    }
    if ((fmt == 2 || fmt == 0) && siz <= 1 &&
        pc_rdp.tlut_addr && (pc_gfx.othermode_h & 0xC000u)) {
        /* CI4/CI8 palette lookup (the game also encodes paletted sprites as fmt=0). */
        if (!pc_rdp.tlut_addr) return 0;
        unsigned int idx = (siz == 1) ? bytev : nib;
        unsigned long long ta = (unsigned long long)pc_rdp.tlut_addr + (unsigned long long)idx * 2u;
        if (ta > 0xFFFFFFFFULL || !pc_tex_check((unsigned int)ta, 2)) return 0;
        const unsigned char *p = (const unsigned char *)(uintptr_t)(unsigned int)ta;
        unsigned int c = ((unsigned int)p[0] << 8) | p[1];
        *out_r = (int)(((c >> 11) & 31u) * 255u / 31u);
        *out_g = (int)(((c >> 6) & 31u) * 255u / 31u);
        *out_b = (int)(((c >> 1) & 31u) * 255u / 31u);
        *out_a = (c & 1u) ? 255 : 0;
        return 1;
    }
    if (fmt == 3) { /* IA: intensity + alpha */
        if (siz == 0) {
            int ii = (int)(nib >> 1);
            int aa = (int)(nib & 1u);
            int vv = ii * 255 / 7;
            *out_r = *out_g = *out_b = vv;
            *out_a = aa ? 255 : 0;
            return 1;
        }
        if (siz == 1) {
            int ii = (int)(bytev >> 4);
            int aa = (int)(bytev & 0x0Fu);
            *out_r = *out_g = *out_b = ii * 17;
            *out_a = aa * 17;
            return 1;
        }
        if (siz == 2) {
            *out_r = *out_g = *out_b = (int)((raw16 >> 8) & 0xFFu);
            *out_a = (int)(raw16 & 0xFFu);
            return 1;
        }
        return 0;
    }
    if (fmt == 4) { /* I: intensity only */
        int ii = 255;
        if (siz == 0) ii = (int)nib * 17;
        else if (siz == 1) ii = (int)bytev;
        else if (siz == 2) ii = (int)((raw16 >> 8) & 0xFFu);
        else if (p3) ii = p3[0];
        *out_r = *out_g = *out_b = ii;
        *out_a = 255;
        return 1;
    }
    if (fmt == 0) { /* RGBA */
        if (siz == 2) {
            *out_r = (int)(((raw16 >> 11) & 31u) * 255u / 31u);
            *out_g = (int)(((raw16 >> 6) & 31u) * 255u / 31u);
            *out_b = (int)(((raw16 >> 1) & 31u) * 255u / 31u);
            *out_a = (raw16 & 1u) ? 255 : 0;
            return 1;
        }
        if (siz == 3 && p3) {
            *out_r = p3[0]; *out_g = p3[1]; *out_b = p3[2]; *out_a = p3[3];
            return 1;
        }
    }
    /* Fallback: opaque grayscale intensity */
    {
        int ii = 255;
        if (siz == 0) ii = (int)nib * 17;
        else if (siz == 1) ii = (int)bytev;
        else if (siz == 2) ii = (int)((raw16 >> 8) & 0xFFu);
        else if (p3) ii = p3[0];
        *out_r = *out_g = *out_b = ii;
        *out_a = 255;
        return 1;
    }
}

static void pc_rdp_draw_texrect(void) {
    if (pc_rdp.cimg_siz != 2 || !pc_rdp.cimg_addr || !pc_rdp.cimg_width || !pc_addr_plausible(pc_rdp.cimg_addr, 2)) return;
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
    unsigned int prim = pc_gfx.prim;
    int pr = (int)((prim >> 24) & 0xFFu);
    int pg = (int)((prim >> 16) & 0xFFu);
    int pb = (int)((prim >> 8) & 0xFFu);
    int pa = (int)(prim & 0xFFu);
    int any = 0;
    for (int y = py0; y < py1; y++) {
        int dy4 = y * 4 + 2 - y0;
        long long tn = (long long)pc_rdp.tr_t0 * 128LL + (long long)dy4 * (long long)pc_rdp.tr_dtdy;
        int v = (int)(tn / 4096LL);
        for (int x = px0; x < px1; x++) {
            int dx4 = x * 4 + 2 - x0;
            long long sn = (long long)pc_rdp.tr_s0 * 128LL + (long long)dx4 * (long long)pc_rdp.tr_dsdx;
            int u = (int)(sn / 4096LL);
            int sr, sg, sb, sa;
            if (!pc_rdp_sample_rgba(u, v, &sr, &sg, &sb, &sa)) continue;
            int r = sr * pr / 255;
            int g = sg * pg / 255;
            int b = sb * pb / 255;
            int a = sa * pa / 255;
            if (a <= 0) continue;
            unsigned short *dst = &fb[y * (int)W + x];
            if (a < 255) {
                unsigned short dc = *dst;
                int dr = (int)(((dc >> 11) & 31u) * 255u / 31u);
                int dg = (int)(((dc >> 6) & 31u) * 255u / 31u);
                int db = (int)(((dc >> 1) & 31u) * 255u / 31u);
                r = (r * a + dr * (255 - a)) / 255;
                g = (g * a + dg * (255 - a)) / 255;
                b = (b * a + db * (255 - a)) / 255;
            }
            *dst = (unsigned short)(((r >> 3) << 11) | ((g >> 3) << 6) | ((b >> 3) << 1) | 1u);
            any = 1;
        }
    }
    if (any) pc_last_render_fb = pc_rdp.cimg_addr;
}

static void pc_gfx_ident(float m[4][4]) {
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) m[i][j] = (i == j) ? 1.0f : 0.0f;
}
static void pc_gfx_mul(float out[4][4], const float a[4][4], const float b[4][4]) {
    float t[4][4];
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) {
        float s = 0.0f;
        for (int k = 0; k < 4; k++) s += a[i][k] * b[k][j];
        t[i][j] = s;
    }
    memcpy(out, t, sizeof(t));
}
static void pc_mtx_decode(unsigned int addr, float out[4][4]) {
    pc_gfx_ident(out);
    addr = pc_rdp_translate(addr);
    if (!pc_addr_plausible(addr, 64)) return;
    const unsigned int *w = (const unsigned int *)(uintptr_t)addr;
    for (int i = 0; i < 4; i++) for (int j = 0; j < 2; j++) {
        unsigned int a = w[2*i+j], b = w[8+2*i+j];
        int e0 = (int)((a & 0xffff0000u) | (b >> 16));
        int e1 = (int)((a << 16) | (b & 0xffffu));
        out[i][2*j] = e0 / 65536.0f;
        out[i][2*j+1] = e1 / 65536.0f;
    }
}
static void pc_gfx_reset(void) {
    pc_gfx_ident(pc_gfx.mv);
    pc_gfx_ident(pc_gfx.proj);
    pc_gfx.mv_sp = pc_gfx.proj_sp = 0;
    pc_gfx.geom = 0;
    pc_gfx.tex_on = 0;
    pc_gfx.tex_tile = 0;
    pc_gfx.tex_scale_s = pc_gfx.tex_scale_t = 1.0f;
    pc_gfx.prim = pc_gfx.env = pc_gfx.fog = pc_gfx.blend = 0;
    pc_gfx.combine_h = pc_gfx.combine_l = 0;
    pc_gfx.vp_scale[0] = 640; pc_gfx.vp_scale[1] = 480; pc_gfx.vp_scale[2] = 1023; pc_gfx.vp_scale[3] = 0;
    pc_gfx.vp_trans[0] = 640; pc_gfx.vp_trans[1] = 480; pc_gfx.vp_trans[2] = 0; pc_gfx.vp_trans[3] = 0;
    memset(pc_gfx.tile, 0, sizeof(pc_gfx.tile));
    memset(pc_gfx.vtx, 0, sizeof(pc_gfx.vtx));
    pc_gfx.tex_img_addr = pc_gfx.tex_img_fmt = pc_gfx.tex_img_siz = 0;
    pc_gfx.tlut_addr = 0; pc_gfx.tlut_count = 0;
}
typedef struct {
    float x, y, z, invw, u, v, r, g, b, a;
} PcProjVtx;
static int pc_gfx_project(int slot, PcProjVtx *o) {
    PcVtx3D *v = &pc_gfx.vtx[slot & 31];
    float vi[4] = { (float)v->x, (float)v->y, (float)v->z, 1.0f };
    float vv[4], c[4];
    for (int j = 0; j < 4; j++) {
        float s = 0.0f;
        for (int i = 0; i < 4; i++) s += vi[i] * pc_gfx.mv[i][j];
        vv[j] = s;
    }
    for (int j = 0; j < 4; j++) {
        float s = 0.0f;
        for (int i = 0; i < 4; i++) s += vv[i] * pc_gfx.proj[i][j];
        c[j] = s;
    }
        if (c[3] <= 0.0001f) return 0;
    float invw = 1.0f / c[3];
    float nx = c[0] * invw, ny = c[1] * invw;
    o->x = (nx * (float)pc_gfx.vp_scale[0] + (float)pc_gfx.vp_trans[0]) * 0.25f;
    o->y = (ny * (float)pc_gfx.vp_scale[1] + (float)pc_gfx.vp_trans[1]) * 0.25f;
    o->z = c[2] * invw;
    o->invw = invw;
    o->u = ((float)v->s / 32.0f) * pc_gfx.tex_scale_s;
    o->v = ((float)v->t / 32.0f) * pc_gfx.tex_scale_t;
    o->r = v->r / 255.0f; o->g = v->g / 255.0f; o->b = v->b / 255.0f; o->a = v->a / 255.0f;
    return 1;
}
static int pc_gfx_sample_tex_safe(int u, int v, unsigned char out[4]) {
    unsigned int ti = pc_gfx.tex_tile & 7;
    unsigned int siz = pc_gfx.tile[ti].siz;
    unsigned int fmt = pc_gfx.tile[ti].fmt;
    unsigned int W = pc_gfx.tile[ti].w ? pc_gfx.tile[ti].w : 64;
    unsigned int H = pc_gfx.tile[ti].h ? pc_gfx.tile[ti].h : 64;
    unsigned int base_addr = pc_gfx.tex_img_addr ? pc_gfx.tex_img_addr : pc_rdp.timg_addr;
    if (!base_addr) return 0;
    int uu = u, vv = v;
    if (pc_gfx.tile[ti].cms == 2) { if (uu < 0) uu = 0; if (uu >= (int)W) uu = (int)W - 1; }
    else { uu %= (int)W; if (uu < 0) uu += (int)W; }
    if (pc_gfx.tile[ti].cmt == 2) { if (vv < 0) vv = 0; if (vv >= (int)H) vv = (int)H - 1; }
    else { vv %= (int)H; if (vv < 0) vv += (int)H; }
    if (siz <= 1 && (fmt == 0 || fmt == 2) && pc_gfx.tlut_addr) {
        unsigned int stride = pc_gfx.tile[ti].line * 8u;
        if (!stride) stride = (siz == 0) ? ((W + 1u) / 2u) : W;
        unsigned int idx;
        if (siz == 1) {
            unsigned long long a = (unsigned long long)base_addr + (unsigned long long)(unsigned int)vv * stride + (unsigned int)uu;
            if (a > 0xFFFFFFFFULL || !pc_tex_check((unsigned int)a, 1)) return 0;
            idx = *(unsigned char *)(uintptr_t)(unsigned int)a;
        } else {
            unsigned long long a = (unsigned long long)base_addr + (unsigned long long)(unsigned int)vv * stride + ((unsigned int)uu >> 1);
            if (a > 0xFFFFFFFFULL || !pc_tex_check((unsigned int)a, 1)) return 0;
            unsigned char b = *(unsigned char *)(uintptr_t)(unsigned int)a;
            idx = (uu & 1) ? (b & 0x0Fu) : (b >> 4);
        }
        if (idx < 256) {
            unsigned long long ta = (unsigned long long)pc_gfx.tlut_addr + (unsigned long long)idx * 2u;
            if (ta > 0xFFFFFFFFULL || !pc_tex_check((unsigned int)ta, 2)) return 0;
            const unsigned char *p = (const unsigned char *)(uintptr_t)(unsigned int)ta;
            unsigned int c = ((unsigned int)p[0] << 8) | p[1];
            out[0] = (unsigned char)(((c >> 11) & 31u) * 255u / 31u);
            out[1] = (unsigned char)(((c >> 6) & 31u) * 255u / 31u);
            out[2] = (unsigned char)(((c >> 1) & 31u) * 255u / 31u);
            out[3] = (c & 1u) ? 255 : 0;
            return 1;
        }
        return 0;
    }
    if (siz == 2) {
        unsigned int stride = pc_gfx.tile[ti].line * 8u;
        if (stride < W * 2u) stride = W * 2u;
        unsigned long long a = (unsigned long long)base_addr + (unsigned long long)(unsigned int)vv * stride + (unsigned int)uu * 2u;
        if (a > 0xFFFFFFFFULL || !pc_tex_check((unsigned int)a, 2)) return 0;
        const unsigned char *p = (const unsigned char *)(uintptr_t)(unsigned int)a;
        unsigned int c = ((unsigned int)p[0] << 8) | p[1];
        out[0] = (unsigned char)(((c >> 11) & 31u) * 255u / 31u);
        out[1] = (unsigned char)(((c >> 6) & 31u) * 255u / 31u);
        out[2] = (unsigned char)(((c >> 1) & 31u) * 255u / 31u);
        out[3] = (c & 1u) ? 255 : 0;
        return 1;
    }
    if (siz == 3) {
        unsigned int stride = W * 4u;
        unsigned long long a = (unsigned long long)base_addr + (unsigned long long)(unsigned int)vv * stride + (unsigned int)uu * 4u;
        if (a > 0xFFFFFFFFULL || !pc_tex_check((unsigned int)a, 4)) return 0;
        const unsigned char *p = (const unsigned char *)(uintptr_t)(unsigned int)a;
        out[0] = p[0]; out[1] = p[1]; out[2] = p[2]; out[3] = p[3];
        return 1;
    }
    return 0;
}
static int pc_gfx_sample_tex(int u, int v, unsigned char out[4]) { return pc_gfx_sample_tex_safe(u, v, out); }
static unsigned short pc_pack5551(int r, int g, int b) {
    if (r < 0) r = 0; if (r > 255) r = 255;
    if (g < 0) g = 0; if (g > 255) g = 255;
    if (b < 0) b = 0; if (b > 255) b = 255;
    return (unsigned short)(((r >> 3) << 11) | ((g >> 3) << 6) | ((b >> 3) << 1) | 1);
}
static void pc_gfx_tri(int ia, int ib, int ic) {
    if (pc_rdp.cimg_siz != 2 || !pc_rdp.cimg_addr || !pc_rdp.cimg_width || !pc_addr_plausible(pc_rdp.cimg_addr, 2)) return;
    PcProjVtx a, b, c;
    if (!pc_gfx_project(ia, &a) || !pc_gfx_project(ib, &b) || !pc_gfx_project(ic, &c)) {
                return;
    }
        float area = (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y);
    if (area > -0.0001f && area < 0.0001f) return;
    unsigned int W = pc_rdp.cimg_width;
    unsigned int H = *(volatile unsigned short *)(uintptr_t)0x8002C112U;
    if (H == 0 || H > 1024) H = 240;
    float minxf = a.x < b.x ? a.x : b.x; if (c.x < minxf) minxf = c.x;
    float maxxf = a.x > b.x ? a.x : b.x; if (c.x > maxxf) maxxf = c.x;
    float minyf = a.y < b.y ? a.y : b.y; if (c.y < minyf) minyf = c.y;
    float maxyf = a.y > b.y ? a.y : b.y; if (c.y > maxyf) maxyf = c.y;
    int minx = (int)minxf, maxx = (int)maxxf + 1;
    int miny = (int)minyf, maxy = (int)maxyf + 1;
    if (minx < 0) minx = 0; if (miny < 0) miny = 0;
    if (maxx > (int)W) maxx = (int)W; if (maxy > (int)H) maxy = (int)H;
    if (minx < (int)pc_rdp.scissor_x0) minx = (int)pc_rdp.scissor_x0;
    if (miny < (int)pc_rdp.scissor_y0) miny = (int)pc_rdp.scissor_y0;
    if (pc_rdp.scissor_x1 && maxx > (int)pc_rdp.scissor_x1) maxx = (int)pc_rdp.scissor_x1;
    if (pc_rdp.scissor_y1 && maxy > (int)pc_rdp.scissor_y1) maxy = (int)pc_rdp.scissor_y1;
    if (maxx <= minx || maxy <= miny) return;
    unsigned short *fb = (unsigned short *)(uintptr_t)pc_rdp.cimg_addr;
    float invarea = 1.0f / area;
    float bdx = c.x - b.x, bdy = c.y - b.y;
    float cdx = a.x - c.x, cdy = a.y - c.y;
    float adx = b.x - a.x, ady = b.y - a.y;
    int textured = pc_gfx.tex_on && pc_gfx.tex_img_addr;
    int any = 0;
    for (int y = miny; y < maxy; y++) {
        float py = (float)y + 0.5f;
        for (int x = minx; x < maxx; x++) {
            float px = (float)x + 0.5f;
            float wa = (((b.x - px) * (c.y - py)) - ((c.x - px) * (b.y - py))) * invarea; /* not used */
            /* cyclic edge functions: A weight = edge(B,C,p)/area */
            float eA = (c.x - b.x) * (py - b.y) - (c.y - b.y) * (px - b.x);
            float eB = (a.x - c.x) * (py - c.y) - (a.y - c.y) * (px - c.x);
            float eC = (b.x - a.x) * (py - a.y) - (b.y - a.y) * (px - a.x);
            float wA = eA * invarea, wB = eB * invarea, wC = eC * invarea;
            if (wA < -0.0001f || wB < -0.0001f || wC < -0.0001f) continue;
            float denom = wA * a.invw + wB * b.invw + wC * c.invw;
            if (denom <= 0.0f) continue;
            float invden = 1.0f / denom;
            float u = (wA * a.u * a.invw + wB * b.u * b.invw + wC * c.u * c.invw) * invden;
            float v = (wA * a.v * a.invw + wB * b.v * b.invw + wC * c.v * c.invw) * invden;
            float sr = (wA * a.r * a.invw + wB * b.r * b.invw + wC * c.r * c.invw) * invden;
            float sg = (wA * a.g * a.invw + wB * b.g * b.invw + wC * c.g * c.invw) * invden;
            float sb = (wA * a.b * a.invw + wB * b.b * b.invw + wC * b.b * 0.0f) * 0.0f; /* placeholder overwritten below */
            sb = (wA * a.b * a.invw + wB * b.b * b.invw + wC * c.b * c.invw) * invden;
            float sa = (wA * a.a * a.invw + wB * b.a * b.invw + wC * c.a * c.invw) * invden;
            int ir = (int)(sr * 255.0f + 0.5f);
            int ig = (int)(sg * 255.0f + 0.5f);
            int ib2 = (int)(sb * 255.0f + 0.5f);
            int ia2 = (int)(sa * 255.0f + 0.5f);
            if (textured) {
                unsigned char t[4];
                int iu = (int)u, iv = (int)v;
                if (u < 0 && (float)(int)u != u) iu--;
                if (v < 0 && (float)(int)v != v) iv--;
                if (pc_gfx_sample_tex(iu, iv, t)) {
                    ir = ir * t[0] / 255; ig = ig * t[1] / 255; ib2 = ib2 * t[2] / 255;
                    ia2 = ia2 * t[3] / 255;
                }
            }
            if (ia2 < 8) continue;
            if (ia2 < 250) {
                unsigned short d = fb[(unsigned int)y * W + (unsigned int)x];
                int dr = ((d >> 11) & 31) * 255 / 31;
                int dg = ((d >> 6) & 31) * 255 / 31;
                int db = ((d >> 1) & 31) * 255 / 31;
                ir = (ir * ia2 + dr * (255 - ia2)) / 255;
                ig = (ig * ia2 + dg * (255 - ia2)) / 255;
                ib2 = (ib2 * ia2 + db * (255 - ia2)) / 255;
            }
            fb[(unsigned int)y * W + (unsigned int)x] = pc_pack5551(ir, ig, ib2);
            any = 1;
        }
    }
    if (any) pc_last_render_fb = pc_rdp.cimg_addr;
}
static void pc_render_dl(unsigned int addr, int depth) {
    if (depth > 8 || !pc_addr_plausible(addr, 8)) return;
    if (depth == 0) pc_gfx_reset();
    unsigned int *p = (unsigned int *)(uintptr_t)addr;
    for (int i = 0; i < 40000; i++) {
        if (!pc_addr_plausible((unsigned int)(uintptr_t)&p[i * 2], 8)) return;
        unsigned int w0 = p[i * 2], w1 = p[i * 2 + 1];
        unsigned int op = w0 >> 24;
                                if (op == 0x00) { /* G_NOOP */ }
        else if (op == 0x01) { /* G_VTX */
            unsigned int n = (w0 >> 12) & 0xFFu;
            unsigned int end = (w0 >> 1) & 0x7Fu;
            unsigned int start = (end - n) & 0x1Fu;
            unsigned int va = pc_rdp_translate(w1);
            if (n > 32) n = 32;
            if (pc_addr_plausible(va, n * 16u)) {
                for (unsigned int k = 0; k < n; k++) {
                    memcpy(&pc_gfx.vtx[(start + k) & 31u],
                           (const void *)(uintptr_t)(va + k * 16u), 16);
                }
            }
        } else if (op == 0x05) { /* G_TRI1 */
            int i0 = (int)((w0 >> 16) & 0xFFu);
            int i1 = (int)((w0 >> 8) & 0xFFu);
            int i2 = (int)(w0 & 0xFFu);
            pc_gfx_tri((i0 >> 1) & 31, (i1 >> 1) & 31, (i2 >> 1) & 31);
        } else if (op == 0x06) { /* G_TRI2 */
            int i0 = (int)((w0 >> 16) & 0xFFu), i1 = (int)((w0 >> 8) & 0xFFu), i2 = (int)(w0 & 0xFFu);
            int j0 = (int)((w1 >> 16) & 0xFFu), j1 = (int)((w1 >> 8) & 0xFFu), j2 = (int)(w1 & 0xFFu);
            pc_gfx_tri((i0 >> 1) & 31, (i1 >> 1) & 31, (i2 >> 1) & 31);
            pc_gfx_tri((j0 >> 1) & 31, (j1 >> 1) & 31, (j2 >> 1) & 31);
        } else if (op == 0xD7) { /* G_TEXTURE */
            pc_gfx.tex_on = (w0 >> 1) & 1u;
            pc_gfx.tex_tile = (w0 >> 8) & 7u;
            pc_gfx.tex_scale_s = ((float)((w1 >> 16) & 0xFFFFu)) / 32768.0f;
            pc_gfx.tex_scale_t = ((float)(w1 & 0xFFFFu)) / 32768.0f;
        } else if (op == 0xD8) { /* G_POPMTX */
            int cnt = (int)(w1 / 64u);
            if (cnt < 1) cnt = 1;
            if (pc_gfx.mv_sp > 0) {
                if (cnt > pc_gfx.mv_sp) cnt = pc_gfx.mv_sp;
                pc_gfx.mv_sp -= cnt;
                memcpy(pc_gfx.mv, pc_gfx.mv_stack[pc_gfx.mv_sp], sizeof(pc_gfx.mv));
            }
        } else if (op == 0xD9) { /* G_GEOMETRYMODE */
            pc_gfx.geom = (pc_gfx.geom & (w0 & 0x00FFFFFFu)) | w1;
        } else if (op == 0xDA) { /* G_MTX */
            float m[4][4];
            int param = (int)(w0 & 0xFFu);
            pc_mtx_decode(w1, m);
                        if (param & 4) {
                if (!(param & 1)) {
                    if (pc_gfx.proj_sp < 8) memcpy(pc_gfx.proj_stack[pc_gfx.proj_sp++], pc_gfx.proj, sizeof(pc_gfx.proj));
                }
                if (param & 2) memcpy(pc_gfx.proj, m, sizeof(pc_gfx.proj));
                else pc_gfx_mul(pc_gfx.proj, pc_gfx.proj, m);
            } else {
                if (!(param & 1)) {
                    if (pc_gfx.mv_sp < 8) memcpy(pc_gfx.mv_stack[pc_gfx.mv_sp++], pc_gfx.mv, sizeof(pc_gfx.mv));
                }
                if (param & 2) memcpy(pc_gfx.mv, m, sizeof(pc_gfx.mv));
                else pc_gfx_mul(pc_gfx.mv, pc_gfx.mv, m);
            }
        } else if (op == 0xDB) {
            if (((w0 >> 16) & 0xFFu) == 0x06u) {
                unsigned int s = (w0 & 0xFFFFu) >> 2;
                if (s < 16) pc_rdp.seg[s] = w1;
            }
        } else if (op == 0xDC) { /* G_MOVEMEM */
            unsigned int idx = (w0 >> 16) & 0xFFu;
            if (idx == 0x08u) {
                unsigned int vp = pc_rdp_translate(w1);
                if (pc_addr_plausible(vp, 16)) {
                    const short *v = (const short *)(uintptr_t)vp;
                    for (int k = 0; k < 4; k++) { pc_gfx.vp_scale[k] = v[k]; pc_gfx.vp_trans[k] = v[4 + k]; }
                }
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
            if (pc_rdp.cimg_addr) pc_last_render_fb = pc_rdp.cimg_addr;
        } else if (op == 0xFF) {
            pc_rdp.cimg_fmt = (w0 >> 21) & 7u;
            pc_rdp.cimg_siz = (w0 >> 19) & 3u;
            pc_rdp.cimg_width = (w0 & 0xFFFu) + 1u;
            pc_rdp.cimg_addr = pc_rdp_translate(w1);
            if (!pc_addr_plausible(pc_rdp.cimg_addr, 2)) {
                static int pc_cimg_bad; if (pc_cimg_bad++ < 8)
                    fprintf(stderr, "[rdp] implausible cimg w1=%08x -> %08x op_ctx\n", w1, pc_rdp.cimg_addr);
            }
        } else if (op == 0xFD) {
            pc_rdp.timg_fmt = (w0 >> 21) & 7u;
            pc_rdp.timg_siz = (w0 >> 19) & 3u;
            pc_rdp.timg_width = (w0 & 0xFFFu) + 1u;
            pc_rdp.timg_addr = pc_rdp_translate(w1);
                    } else if (op == 0xF0) {
            pc_rdp.tlut_addr = pc_rdp.timg_addr;
            pc_gfx.tlut_addr = pc_rdp.tlut_addr;
            pc_gfx.tlut_count = ((w1 >> 14) & 0x3FFu) + 1u;
        } else if (op == 0xF5) { /* G_SETTILE */
            unsigned int ti = (w1 >> 24) & 7u;
            pc_gfx.tile[ti].fmt = (w0 >> 21) & 7u;
            pc_gfx.tile[ti].siz = (w0 >> 19) & 3u;
            pc_gfx.tile[ti].line = (w0 >> 9) & 0x1FFu;
            pc_gfx.tile[ti].tmem = w0 & 0x1FFu;
            pc_gfx.tile[ti].tile = ti;
            pc_gfx.tile[ti].pal = (w1 >> 20) & 0xFu;
            pc_gfx.tile[ti].cmt = (w1 >> 18) & 3u;
            pc_gfx.tile[ti].maskt = (w1 >> 14) & 0xFu;
            pc_gfx.tile[ti].shiftt = (w1 >> 10) & 0xFu;
            pc_gfx.tile[ti].cms = (w1 >> 8) & 3u;
            pc_gfx.tile[ti].masks = (w1 >> 4) & 0xFu;
            pc_gfx.tile[ti].shifts = w1 & 0xFu;
        } else if (op == 0xF3) { /* G_LOADBLOCK */
            unsigned int ti = (w1 >> 24) & 7u;
            if (ti == 7) {
                pc_gfx.tex_img_addr = pc_rdp.timg_addr;
                pc_gfx.tex_img_fmt = pc_rdp.timg_fmt;
                pc_gfx.tex_img_siz = pc_rdp.timg_siz;
            }
        } else if (op == 0xF4) { /* G_LOADTILE */
            unsigned int ti = (w1 >> 24) & 7u;
            if (ti == 7) {
                pc_gfx.tex_img_addr = pc_rdp.timg_addr;
                pc_gfx.tex_img_fmt = pc_rdp.timg_fmt;
                pc_gfx.tex_img_siz = pc_rdp.timg_siz;
            }
        } else if (op == 0xF2) {
            unsigned int ti = (w1 >> 24) & 7u;
            pc_rdp.tile_w = (((w1 >> 12) & 0xFFFu) >> 2) + 1u;
            pc_rdp.tile_h = ((w1 & 0xFFFu) >> 2) + 1u;
            pc_gfx.tile[ti].w = (((w1 >> 12) & 0xFFFu) >> 2) + 1u;
            pc_gfx.tile[ti].h = ((w1 & 0xFFFu) >> 2) + 1u;
        } else if (op == 0xE2) {
            pc_gfx.othermode_l = w1;
        } else if (op == 0xE3) {
            pc_gfx.othermode_h = w1;
        } else if (op == 0xFA) {
            pc_gfx.prim = w1;
        } else if (op == 0xFB) {
            pc_gfx.env = w1;
        } else if (op == 0xF8) {
            pc_gfx.fog = w1;
        } else if (op == 0xFC) {
            pc_gfx.combine_h = w0; pc_gfx.combine_l = w1;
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
            if (pc_rdp.cimg_addr) pc_last_render_fb = pc_rdp.cimg_addr;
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
