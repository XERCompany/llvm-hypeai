/* hypeai_channel.h - HypeAI OS proprietary channel ABI (int 0xF0).
 *
 * HypeAI OS has no syscalls and no C standard library by design: this
 * header includes nothing - all types come from predefined compiler
 * macros, matching the HypeAICode++ philosophy.
 *
 *   eax = operation, edx/ecx = arguments, rax = result
 *
 *   1 close      - terminate the calling process
 *   2 putc       - dl = character
 *   3 getc       - rax = input character (0 if none)
 *   4 uptime     - rax = nanoseconds since boot
 *   5 random     - rax = random byte
 *   6 write      - rdx = ptr, rcx = len (<= 240), rax = bytes written
 *   7 alloc      - ecx = pages (<= 16), rax = user VA or 0
 *   8 free       - rdx = va, ecx = pages, rax = pages freed
 */
#ifndef HYPEAI_CHANNEL_H
#define HYPEAI_CHANNEL_H

typedef __UINT64_TYPE__ hype_u64;
typedef __UINT32_TYPE__ hype_u32;
typedef __UINT8_TYPE__ hype_u8;
typedef __SIZE_TYPE__ hype_size;

typedef enum {
  HYPE_CHANNEL_CLOSE = 1,
  HYPE_CHANNEL_PUTC = 2,
  HYPE_CHANNEL_GETC = 3,
  HYPE_CHANNEL_UPTIME = 4,
  HYPE_CHANNEL_RANDOM = 5,
  HYPE_CHANNEL_WRITE = 6,
  HYPE_CHANNEL_ALLOC = 7,
  HYPE_CHANNEL_FREE = 8,
} hype_channel_op;

static inline hype_u64 hype_channel(hype_u64 op, hype_u64 arg1,
                                    hype_u64 arg2) {
  hype_u64 result;
  __asm__ volatile("int $0xF0"
                   : "=a"(result)
                   : "a"(op), "d"(arg1), "c"(arg2)
                   : "memory");
  return result;
}

static inline void hype_exit(void) {
  hype_channel(HYPE_CHANNEL_CLOSE, 0, 0);
  __builtin_unreachable();
}

static inline void hype_putc(char c) {
  hype_channel(HYPE_CHANNEL_PUTC, (hype_u64)c, 0);
}

static inline int hype_getc(void) {
  return (int)hype_channel(HYPE_CHANNEL_GETC, 0, 0);
}

static inline hype_u64 hype_uptime_ns(void) {
  return hype_channel(HYPE_CHANNEL_UPTIME, 0, 0);
}

static inline hype_u8 hype_random_byte(void) {
  return (hype_u8)hype_channel(HYPE_CHANNEL_RANDOM, 0, 0);
}

static inline long hype_write(const void *buf, hype_size len) {
  return (long)hype_channel(HYPE_CHANNEL_WRITE, (hype_u64)buf, len);
}

static inline void *hype_alloc_pages(hype_u32 pages) {
  return (void *)hype_channel(HYPE_CHANNEL_ALLOC, 0, pages);
}

static inline long hype_free_pages(void *va, hype_u32 pages) {
  return (long)hype_channel(HYPE_CHANNEL_FREE, (hype_u64)va, pages);
}

#endif /* HYPEAI_CHANNEL_H */
