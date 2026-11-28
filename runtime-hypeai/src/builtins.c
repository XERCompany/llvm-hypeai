/* builtins.c - compiler-required memory intrinsics for HypeAI OS.
 *
 * These four functions are NOT a libc: clang/llvm emit calls to them
 * implicitly for struct copies, array initialization and aggregate
 * moves even in fully freestanding code with no includes at all.
 * They are the mandatory compiler runtime surface; everything else in
 * HypeAI OS userland is HypeAICode++ (hcpp) over the channel ABI.
 */
#include <stddef.h>
#include <stdint.h>

void *memcpy(void *dst, const void *src, size_t n) {
  uint8_t *d = (uint8_t *)dst;
  const uint8_t *s = (const uint8_t *)src;
  while (n >= 8) {
    *(uint64_t *)d = *(const uint64_t *)s;
    d += 8; s += 8; n -= 8;
  }
  while (n--) *d++ = *s++;
  return dst;
}

void *memmove(void *dst, const void *src, size_t n) {
  uint8_t *d = (uint8_t *)dst;
  const uint8_t *s = (const uint8_t *)src;
  if (d < s) return memcpy(dst, src, n);
  while (n--) d[n] = s[n];
  return dst;
}

void *memset(void *dst, int c, size_t n) {
  uint8_t *d = (uint8_t *)dst;
  uint8_t v = (uint8_t)c;
  uint64_t w = v * 0x0101010101010101ULL;
  while (n >= 8) { *(uint64_t *)d = w; d += 8; n -= 8; }
  while (n--) *d++ = v;
  return dst;
}

int memcmp(const void *a, const void *b, size_t n) {
  const uint8_t *x = (const uint8_t *)a, *y = (const uint8_t *)b;
  while (n--) { if (*x != *y) return *x - *y; x++; y++; }
  return 0;
}
