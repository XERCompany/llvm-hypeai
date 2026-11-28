/* hypeai_channel.h - HypeAI OS proprietary channel ABI (int 0xF0).
 *
 * HypeAI OS has no syscalls by design: userland programs (.hxer, ring3)
 * interact with the kernel exclusively through the service gate, a
 * trap gate at vector 0xF0 with a proprietary channel numbering ABI:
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

#include <stddef.h>
#include <stdint.h>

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

static inline uint64_t hype_channel(uint64_t op, uint64_t arg1,
                                    uint64_t arg2) {
  uint64_t result;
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
  hype_channel(HYPE_CHANNEL_PUTC, (uint64_t)c, 0);
}

static inline int hype_getc(void) {
  return (int)hype_channel(HYPE_CHANNEL_GETC, 0, 0);
}

static inline uint64_t hype_uptime_ns(void) {
  return hype_channel(HYPE_CHANNEL_UPTIME, 0, 0);
}

static inline uint8_t hype_random_byte(void) {
  return (uint8_t)hype_channel(HYPE_CHANNEL_RANDOM, 0, 0);
}

static inline long hype_write(const void *buf, size_t len) {
  return (long)hype_channel(HYPE_CHANNEL_WRITE, (uint64_t)buf, len);
}

static inline void *hype_alloc_pages(uint32_t pages) {
  return (void *)hype_channel(HYPE_CHANNEL_ALLOC, 0, pages);
}

static inline long hype_free_pages(void *va, uint32_t pages) {
  return (long)hype_channel(HYPE_CHANNEL_FREE, (uint64_t)va, pages);
}

#endif /* HYPEAI_CHANNEL_H */
