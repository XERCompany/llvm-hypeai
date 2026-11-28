/* builtins.c - compiler-required memory intrinsics for HypeAI OS.
 *
 * These four functions are NOT a libc: clang/llvm emit calls to them
 * implicitly for struct copies, array initialization and aggregate
 * moves even in fully freestanding code with no includes at all.
 * They are the mandatory compiler runtime surface; everything else in
 * HypeAI OS userland is HypeAICode++ (hcpp) over the channel ABI.
 *
 * This file includes nothing - not even stddef.h/stdint.h. All types
 * come from predefined compiler macros.
 */
typedef __SIZE_TYPE__ hype_size_t;
typedef __UINT8_TYPE__ hype_u8_t;
typedef __UINT64_TYPE__ hype_u64_t;

void *memcpy(void *dst, const void *src, hype_size_t n) {
  hype_u8_t *d = (hype_u8_t *)dst;
  const hype_u8_t *s = (const hype_u8_t *)src;
  while (n >= 8) {
    *(hype_u64_t *)d = *(const hype_u64_t *)s;
    d += 8; s += 8; n -= 8;
  }
  while (n--) *d++ = *s++;
  return dst;
}

void *memmove(void *dst, const void *src, hype_size_t n) {
  hype_u8_t *d = (hype_u8_t *)dst;
  const hype_u8_t *s = (const hype_u8_t *)src;
  if (d < s) return memcpy(dst, src, n);
  while (n--) d[n] = s[n];
  return dst;
}

void *memset(void *dst, int c, hype_size_t n) {
  hype_u8_t *d = (hype_u8_t *)dst;
  hype_u8_t v = (hype_u8_t)c;
  hype_u64_t w = v * 0x0101010101010101ULL;
  while (n >= 8) { *(hype_u64_t *)d = w; d += 8; n -= 8; }
  while (n--) *d++ = v;
  return dst;
}

int memcmp(const void *a, const void *b, hype_size_t n) {
  const hype_u8_t *x = (const hype_u8_t *)a, *y = (const hype_u8_t *)b;
  while (n--) { if (*x != *y) return *x - *y; x++; y++; }
  return 0;
}
