#ifndef LZBBUFF
#define LZBBUFF

#include <stddef.h>
#include <stdint.h>

typedef struct lzbbuff_allocator{
    void *ctx;
    void *(*alloc)(size_t size, void *ctx);
    void *(*realloc)(void *ptr, size_t old_size, size_t new_size, void *ctx);
    void (*dealloc)(void *ptr, size_t size, void *ctx);
}LZBBuffAllocator;

typedef uint8_t       lzbbuff_byte;
typedef uint16_t      lzbbuff_word;
typedef uint32_t      lzbbuff_dword;
typedef uint64_t      lzbbuff_qword;
typedef char *        lzbbuff_ascii;
typedef uint64_t      lzbbuff_hash;

typedef struct lzbbuff LZBBuff;

LZBBuff *lzbbuff_create(size_t len, LZBBuffAllocator *allocator);
void lzbbuff_destroy(LZBBuff *bbuff);

int lzbbuff_restart(LZBBuff *bbuff);
size_t lzbbuff_used_bytes(const LZBBuff *bbuff);
void lzbbuff_print_as_hex(const LZBBuff *bbuff);
lzbbuff_hash lzbbuff_hash_bytes(const LZBBuff *bbuff);
void *lzbbuff_copy_raw_buff(
	const LZBBuff *bbuff,
	const LZBBuffAllocator *allocator,
	size_t *out_len
);

int lzbbuff_write_bytes(LZBBuff *bbuff, size_t alignment, size_t len, const void *bytes);
int lzbbuff_overwrite_bytes(
	LZBBuff *bbuff,
	size_t alignment,
	size_t offset,
	size_t len,
	const void *bytes
);

int lzbbuff_write_byte(LZBBuff *bbuff, size_t alignment, lzbbuff_byte value);
int lzbbuff_write_word(LZBBuff *bbuff, size_t alignment, lzbbuff_word value);
int lzbbuff_write_dword(LZBBuff *bbuff, size_t alignment, lzbbuff_dword value);
int lzbbuff_write_qword(LZBBuff *bbuff, size_t alignment, lzbbuff_qword value);
int lzbbuff_write_ascii(LZBBuff *bbuff, size_t alignment, const lzbbuff_ascii value);
int lzbbuff_overwrite_byte(LZBBuff *bbuff, size_t alignment, size_t offset, lzbbuff_byte value);
int lzbbuff_overwrite_word(LZBBuff *bbuff, size_t alignment, size_t offset, lzbbuff_word value);
int lzbbuff_overwrite_dword(
	LZBBuff *bbuff,
	size_t alignment,
	size_t offset,
	lzbbuff_dword value
);
int lzbbuff_overwrite_qword(
	LZBBuff *bbuff,
	size_t alignment,
	size_t offset,
	lzbbuff_qword value
);
int lzbbuff_overwrite_ascii(
	LZBBuff *bbuff,
	size_t alignment,
	size_t offset,
	lzbbuff_ascii value
);

#define LZBBUFF_WRITE_BYTE(_bbuff, _value) \
	(lzbbuff_write_byte(_bbuff, sizeof(lzbbuff_byte), _value))

#define LZBBUFF_WRITE_WORD(_bbuff, _value) \
	(lzbbuff_write_word(_bbuff, sizeof(lzbbuff_word), _value))

#define LZBBUFF_WRITE_DWORD(_bbuff, _value) \
	(lzbbuff_write_dword(_bbuff, sizeof(lzbbuff_dword), _value))

#define LZBBUFF_WRITE_QWORD(_bbuff, _value) \
	(lzbbuff_write_qword(_bbuff, sizeof(lzbbuff_qword), _value))

#define LZBBUFF_WRITE_ASCII(_bbuff, _value) \
	(lzbbuff_write_ascii(_bbuff, 0, _value))

#endif
