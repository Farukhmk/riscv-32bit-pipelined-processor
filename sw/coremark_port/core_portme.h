#ifndef CORE_PORTME_H
#define CORE_PORTME_H

#include <stddef.h>

#define HAS_FLOAT 0
#define HAS_TIME_H 0
#define USE_CLOCK 0
#define HAS_STDIO 0
#define HAS_PRINTF 0

#define MEM_METHOD MEM_STATIC
#define MEM_LOCATION "STATIC"

#define MULTITHREAD 1
#define USE_PTHREAD 0
#define USE_FORK 0
#define USE_SOCKET 0

#define MAIN_HAS_NOARGC 1
#define MAIN_HAS_NORETURN 0

typedef signed short   ee_s16;
typedef unsigned short ee_u16;
typedef signed int     ee_s32;
typedef unsigned int   ee_u32;
typedef unsigned char  ee_u8;
typedef unsigned int   ee_ptr_int;
typedef size_t         ee_size_t;

extern ee_u32 default_num_contexts;

#define CORETIMETYPE ee_u32
typedef ee_u32 CORE_TICKS;
typedef ee_u32 secs_ret;

typedef struct CORE_PORTABLE_S {
    ee_u8 portable_id;
} core_portable;

void portable_init(core_portable *p, int *argc, char *argv[]);
void portable_fini(core_portable *p);

#define START_CYCLE()
#define STOP_CYCLE()
#define GETMYTIME(_t) (*_t = 0)
#define MYTIMEDIFF(fin, ini) ((fin) - (ini))
#define TIMER_RES_DIVIDER 1
#define SAMPLE_TIME_IMPLEMENTATION 0
#define EE_TICKS_PER_SEC 1000000

#define COMPILER_VERSION "GCC 14.2.0"
#define COMPILER_FLAGS "-march=rv32i -mabi=ilp32 -ffreestanding -nostdlib"

void uart_send_char(char c);
int ee_printf(const char *fmt, ...);

#define align_mem(x) (void *)(4 + (((ee_ptr_int)(x)-1) & ~3))

CORE_TICKS get_time(void);
secs_ret time_in_secs(CORE_TICKS ticks);

#endif
