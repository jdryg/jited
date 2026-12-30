#ifndef _INTRIN_H
#define _INTRIN_H

#include <stddef.h> // size_t

extern void __debugbreak(void);
extern void _mm_pause(void);

// Bit test
static inline unsigned char _bittest(const long* base, long offset)
{
	return (unsigned char)((base[offset >> 5] >> (offset & 31)) & 1);
}

static inline unsigned char _bittestandcomplement(long* base, long offset)
{
	const unsigned char prev = _bittest(base, offset);
	base[offset >> 5] ^= 1ul << (offset & 31);
	return prev;
}

static inline unsigned char _bittestandreset(long* base, long offset)
{
	const unsigned char prev = _bittest(base, offset);
	base[offset >> 5] &= ~(1ul << (offset & 31));
	return prev;
}

static inline unsigned char _bittestandset(long* base, long offset)
{
	const unsigned char prev = _bittest(base, offset);
	base[offset >> 5] |= 1ul << (offset & 31);
	return prev;
}

static inline unsigned char _bittest64(const long long* base, long long offset)
{
	return (unsigned char)((base[offset >> 6] >> (offset & 63)) & 1);
}

static inline unsigned char _bittestandcomplement64(long long* base, long long offset)
{
	const unsigned char prev = _bittest64(base, offset);
	base[offset >> 6] ^= 1ull << (offset & 63);
	return prev;
}

static inline unsigned char _bittestandreset64(long long* base, long long offset)
{
	const unsigned char prev = _bittest64(base, offset);
	base[offset >> 6] &= ~(1ull << (offset & 63));
	return prev;
}

static inline unsigned char _bittestandset64(long long* base, long long offset)
{
	const unsigned char prev = _bittest64(base, offset);
	base[offset >> 6] |= 1ull << (offset & 63);
	return prev;
}

// Bit scan
static inline unsigned char _BitScanForward(unsigned long* index, unsigned long mask)
{
	// https://graphics.stanford.edu/~seander/bithacks.html#ZerosOnRightBinSearch
	if (mask == 0) {
		return 0;
	}

	unsigned long id;
	if (mask & 0x01) {
		id = 0;
	} else {
		id = 1;
		if ((mask & 0xFFFF) == 0) {
			mask >>= 16;
			id += 16;
		}
		if ((mask & 0xFF) == 0) {
			mask >>= 8;
			id += 8;
		}
		if ((mask & 0xF) == 0) {
			mask >>= 4;
			id += 4;
		}
		if ((mask & 0x3) == 0) {
			mask >>= 2;
			id += 2;
		}
		id -= mask & 0x01;
	}

	*index = id;
	return 1;
}

static inline unsigned char _BitScanReverse(unsigned long* index, unsigned long mask)
{
	if (mask == 0) {
		return 0;
	}

	unsigned long id = 0;

	if (mask >> 16) {
		mask >>= 16;
		id += 16;
	}
	if (mask >> 8) {
		mask >>= 8;
		id += 8;
	}
	if (mask >> 4) {
		mask >>= 4;
		id += 4;
	}
	if (mask >> 2) {
		mask >>= 2;
		id += 2;
	}

	id += (mask >> 1);

	*index = id;
	return 1;
}

static inline unsigned char _BitScanForward64(unsigned long* index, unsigned long long mask)
{
	if (mask == 0) {
		return 0;
	}

	unsigned long id;
	if (mask & 0x01) {
		id = 0;
	} else {
		id = 1;
		if ((mask & 0xFFFFFFFFull) == 0) {
			mask >>= 32;
			id += 32;
		}
		if ((mask & 0xFFFFull) == 0) {
			mask >>= 16;
			id += 16;
		}
		if ((mask & 0xFFull) == 0) {
			mask >>= 8;
			id += 8;
		}
		if ((mask & 0xFull) == 0) {
			mask >>= 4;
			id += 4;
		}
		if ((mask & 0x3ull) == 0) {
			mask >>= 2;
			id += 2;
		}
		id -= mask & 0x01;
	}

	*index = id;
	return 1;
}

static inline unsigned char _BitScanReverse64(unsigned long* index, unsigned long long mask)
{
	if (mask == 0) {
		return 0;
	}

	unsigned long id = 0;

	if (mask >> 32) {
		mask >>= 32;
		id += 32;
	}
	if (mask >> 16) {
		mask >>= 16;
		id += 16;
	}
	if (mask >> 8) {
		mask >>= 8;
		id += 8;
	}
	if (mask >> 4) {
		mask >>= 4;
		id += 4;
	}
	if (mask >> 2) {
		mask >>= 2;
		id += 2;
	}

	id += (mask >> 1);

	*index = id;
	return 1;
}

// Rotate
static inline unsigned char _rotl8(unsigned char value, unsigned char shift)
{
	return (unsigned char)((value << (shift & 7)) | (value >> (-shift & 7)));
}

static inline unsigned char _rotr8(unsigned char value, unsigned char shift)
{
	return (unsigned char)((value >> (shift & 7)) | (value << (-shift & 7)));
}

static inline unsigned short _rotl16(unsigned short value, unsigned char shift)
{
	return (unsigned short)((value << (shift & 15)) | (value >> (-shift & 15)));
}

static inline unsigned short _rotr16(unsigned short value, unsigned char shift)
{
	return (unsigned short)((value >> (shift & 15)) | (value << (-shift & 15)));
}

static inline unsigned int _rotl(unsigned int value, int shift)
{
	return (value << (shift & 31)) | (value >> (-shift & 31));
}

static inline unsigned int _rotr(unsigned int value, int shift)
{
	return (value >> (shift & 31)) | (value << (-shift & 31));
}

static inline unsigned long long _rotl64(unsigned long long value, int shift)
{
	return (value << (shift & 63)) | (value >> (-shift & 63));
}

static inline unsigned long long _rotr64(unsigned long long value, int shift)
{
	return (value >> (shift & 63)) | (value << (-shift & 63));
}

// 128-bit shift
// NOTE: The extra shift by 1 is there to avoid shifting by 64 when shift is 0.
static inline unsigned long long __shiftleft128(unsigned long long low, unsigned long long high, unsigned char shift)
{
	shift &= 63;
	return (high << shift) | ((low >> 1) >> (63 - shift));
}

static inline unsigned long long __shiftright128(unsigned long long low, unsigned long long high, unsigned char shift)
{
	shift &= 63;
	return (low >> shift) | ((high << 1) << (63 - shift));
}

// 64x64 to 128-bit multiply
static inline unsigned long long __umulh(unsigned long long a, unsigned long long b)
{
	const unsigned long long aLo = a & 0xFFFFFFFFull;
	const unsigned long long aHi = a >> 32;
	const unsigned long long bLo = b & 0xFFFFFFFFull;
	const unsigned long long bHi = b >> 32;

	const unsigned long long ll = aLo * bLo;
	const unsigned long long lh = aLo * bHi;
	const unsigned long long hl = aHi * bLo;
	const unsigned long long hh = aHi * bHi;

	const unsigned long long mid = (ll >> 32) + (lh & 0xFFFFFFFFull) + (hl & 0xFFFFFFFFull);
	return hh + (lh >> 32) + (hl >> 32) + (mid >> 32);
}

static inline long long __mulh(long long a, long long b)
{
	unsigned long long high = __umulh((unsigned long long)a, (unsigned long long)b);
	if (a < 0) {
		high -= (unsigned long long)b;
	}
	if (b < 0) {
		high -= (unsigned long long)a;
	}

	return (long long)high;
}

static inline unsigned long long _umul128(unsigned long long a, unsigned long long b, unsigned long long* high)
{
	*high = __umulh(a, b);
	return a * b;
}

static inline long long _mul128(long long a, long long b, long long* high)
{
	*high = __mulh(a, b);
	return (long long)((unsigned long long)a * (unsigned long long)b);
}

// String operations
static inline void __movsb(unsigned char* dst, const unsigned char* src, size_t count)
{
	for (size_t i = 0; i < count; ++i) {
		dst[i] = src[i];
	}
}

static inline void __movsw(unsigned short* dst, const unsigned short* src, size_t count)
{
	for (size_t i = 0; i < count; ++i) {
		dst[i] = src[i];
	}
}

static inline void __movsd(unsigned long* dst, const unsigned long* src, size_t count)
{
	for (size_t i = 0; i < count; ++i) {
		dst[i] = src[i];
	}
}

static inline void __movsq(unsigned long long* dst, const unsigned long long* src, size_t count)
{
	for (size_t i = 0; i < count; ++i) {
		dst[i] = src[i];
	}
}

static inline void __stosb(unsigned char* dst, unsigned char value, size_t count)
{
	for (size_t i = 0; i < count; ++i) {
		dst[i] = value;
	}
}

static inline void __stosw(unsigned short* dst, unsigned short value, size_t count)
{
	for (size_t i = 0; i < count; ++i) {
		dst[i] = value;
	}
}

static inline void __stosd(unsigned long* dst, unsigned long value, size_t count)
{
	for (size_t i = 0; i < count; ++i) {
		dst[i] = value;
	}
}

static inline void __stosq(unsigned long long* dst, unsigned long long value, size_t count)
{
	for (size_t i = 0; i < count; ++i) {
		dst[i] = value;
	}
}

// Interlocked
static inline long _InterlockedExchange(long volatile* target, long value)
{
	return __builtin_jitcc_xchg_i32(target, value);
}

static inline long _InterlockedExchangeAdd(long volatile* addend, long value)
{
	return __builtin_jitcc_xadd_i32(addend, value);
}

static inline long _InterlockedCompareExchange(long volatile* dst, long newVal, long cmp)
{
	return __builtin_jitcc_cmpxchg_i32(dst, newVal, cmp);
}

static inline long _InterlockedIncrement(long volatile* addend)
{
	return __builtin_jitcc_xadd_i32(addend, 1) + 1;
}

static inline long _InterlockedDecrement(long volatile* addend)
{
	return __builtin_jitcc_xadd_i32(addend, -1) - 1;
}

static inline long _InterlockedAnd(long volatile* dst, long mask)
{
	long cmp = __builtin_jitcc_load_i32(dst);
	long prev = __builtin_jitcc_cmpxchg_i32(dst, cmp & mask, cmp);
	while (prev != cmp) {
		cmp = prev;
		prev = __builtin_jitcc_cmpxchg_i32(dst, cmp & mask, cmp);
	}
	return prev;
}

static inline long _InterlockedOr(long volatile* dst, long mask)
{
	long cmp = __builtin_jitcc_load_i32(dst);
	long prev = __builtin_jitcc_cmpxchg_i32(dst, cmp | mask, cmp);
	while (prev != cmp) {
		cmp = prev;
		prev = __builtin_jitcc_cmpxchg_i32(dst, cmp | mask, cmp);
	}
	return prev;
}

static inline long _InterlockedXor(long volatile* dst, long mask)
{
	long cmp = __builtin_jitcc_load_i32(dst);
	long prev = __builtin_jitcc_cmpxchg_i32(dst, cmp ^ mask, cmp);
	while (prev != cmp) {
		cmp = prev;
		prev = __builtin_jitcc_cmpxchg_i32(dst, cmp ^ mask, cmp);
	}
	return prev;
}

static inline long long _InterlockedExchange64(long long volatile* target, long long value)
{
	return __builtin_jitcc_xchg_i64(target, value);
}

static inline long long _InterlockedExchangeAdd64(long long volatile* addend, long long value)
{
	return __builtin_jitcc_xadd_i64(addend, value);
}

static inline long long _InterlockedCompareExchange64(long long volatile* dst, long long newVal, long long cmp)
{
	return __builtin_jitcc_cmpxchg_i64(dst, newVal, cmp);
}

static inline long long _InterlockedIncrement64(long long volatile* addend)
{
	return __builtin_jitcc_xadd_i64(addend, 1) + 1;
}

static inline long long _InterlockedDecrement64(long long volatile* addend)
{
	return __builtin_jitcc_xadd_i64(addend, -1) - 1;
}

static inline long long _InterlockedAnd64(long long volatile* dst, long long mask)
{
	long long cmp = __builtin_jitcc_load_i64(dst);
	long long prev = __builtin_jitcc_cmpxchg_i64(dst, cmp & mask, cmp);
	while (prev != cmp) {
		cmp = prev;
		prev = __builtin_jitcc_cmpxchg_i64(dst, cmp & mask, cmp);
	}
	return prev;
}

static inline long long _InterlockedOr64(long long volatile* dst, long long mask)
{
	long long cmp = __builtin_jitcc_load_i64(dst);
	long long prev = __builtin_jitcc_cmpxchg_i64(dst, cmp | mask, cmp);
	while (prev != cmp) {
		cmp = prev;
		prev = __builtin_jitcc_cmpxchg_i64(dst, cmp | mask, cmp);
	}
	return prev;
}

static inline long long _InterlockedXor64(long long volatile* dst, long long mask)
{
	long long cmp = __builtin_jitcc_load_i64(dst);
	long long prev = __builtin_jitcc_cmpxchg_i64(dst, cmp ^ mask, cmp);
	while (prev != cmp) {
		cmp = prev;
		prev = __builtin_jitcc_cmpxchg_i64(dst, cmp ^ mask, cmp);
	}
	return prev;
}

static inline void* _InterlockedExchangePointer(void* volatile* target, void* value)
{
	return (void*)__builtin_jitcc_xchg_i64(target, (long long)value);
}

static inline void* _InterlockedCompareExchangePointer(void* volatile* dst, void* newVal, void* cmp)
{
	return (void*)__builtin_jitcc_cmpxchg_i64(dst, (long long)newVal, (long long)cmp);
}

static inline unsigned char _interlockedbittestandset(long volatile* base, long offset)
{
	const long mask = (long)(1ul << (offset & 31));
	return (_InterlockedOr(&base[offset >> 5], mask) & mask) != 0;
}

static inline unsigned char _interlockedbittestandreset(long volatile* base, long offset)
{
	const long mask = (long)(1ul << (offset & 31));
	return (_InterlockedAnd(&base[offset >> 5], ~mask) & mask) != 0;
}

static inline unsigned char _interlockedbittestandset64(long long volatile* base, long long offset)
{
	const long long mask = (long long)(1ull << (offset & 63));
	return (_InterlockedOr64(&base[offset >> 6], mask) & mask) != 0;
}

static inline unsigned char _interlockedbittestandreset64(long long volatile* base, long long offset)
{
	const long long mask = (long long)(1ull << (offset & 63));
	return (_InterlockedAnd64(&base[offset >> 6], ~mask) & mask) != 0;
}

// Barriers
static inline void __faststorefence(void)
{
	long barrier = 0;
	__builtin_jitcc_xchg_i32(&barrier, 0);
}

static inline void _ReadWriteBarrier(void)
{
	__faststorefence();
}

#endif // _INTRIN_H
