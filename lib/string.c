#include <types.h>
#include <print.h>
#include <stream.h>

void *memcpy(void *dst, const void *src, size_t n) {
	void *dstaddr = dst;
	void *max = dst + n;

	if (((u_long)src & 3) != ((u_long)dst & 3)) {
		while (dst < max) {
			*(char *)dst++ = *(char *)src++;
		}
		return dstaddr;
	}

	while (((u_long)dst & 3) && dst < max) {
		*(char *)dst++ = *(char *)src++;
	}

	// copy machine words while possible
	while (dst + 4 <= max) {
		*(uint32_t *)dst = *(uint32_t *)src;
		dst += 4;
		src += 4;
	}

	// finish the remaining 0-3 bytes
	while (dst < max) {
		*(char *)dst++ = *(char *)src++;
	}
	return dstaddr;
}

void *memset(void *dst, int c, size_t n) {
	void *dstaddr = dst;
	void *max = dst + n;
	u_char byte = c & 0xff;
	uint32_t word = byte | byte << 8 | byte << 16 | byte << 24;

	while (((u_long)dst & 3) && dst < max) {
		*(u_char *)dst++ = byte;
	}

	// fill machine words while possible
	while (dst + 4 <= max) {
		*(uint32_t *)dst = word;
		dst += 4;
	}

	// finish the remaining 0-3 bytes
	while (dst < max) {
		*(u_char *)dst++ = byte;
	}
	return dstaddr;
}

size_t strlen(const char *s) {
	int n;

	for (n = 0; *s; s++) {
		n++;
	}

	return n;
}

char *strcpy(char *dst, const char *src) {
	char *ret = dst;

	while ((*dst++ = *src++) != 0) {
	}

	return ret;
}

const char *strchr(const char *s, int c) {
	for (; *s; s++) {
		if (*s == c) {
			return s;
		}
	}
	return 0;
}

int strcmp(const char *p, const char *q) {
	while (*p && *p == *q) {
		p++, q++;
	}

	if ((u_int)*p < (u_int)*q) {
		return -1;
	}

	if ((u_int)*p > (u_int)*q) {
		return 1;
	}

	return 0;
}

FILE *fmemopen(FILE *stream, void *buf, const char *mode) {
	char *str = (char *)buf;
	if (*mode == 'w') {
		stream->ptr = str;
		stream->base = str;
		stream->end = str;
		return stream;
	} else if (*mode == 'a') {
		stream->base = str;
		while (*str != '\0'){
			str++;
		}
		stream->ptr = str;
		stream->end = str;
		return stream;
	}
	return NULL;
}
static int length = 0;
void Fileoutputk (void *data, char *buf, size_t len){
	FILE *f = (FILE *)data;
	for (int i = 0; i < len; ++i){
		*(f->ptr) = buf[i];
		f->ptr++;
	}
	if (f->ptr > f->end){
		f->end = f->ptr;
	}
	length += len;
}

int fmemprintf(FILE *stream, const char *fmt, ...) {
	va_list ap;
	va_start(ap, fmt);
	length = 0;
	vprintfmt(Fileoutputk, stream, fmt, ap);
	va_end(ap);
	return length;
}

int fseek(FILE *stream, long offset, int fromwhere) {
	if (fromwhere == SEEK_SET) {
		if (stream->base + offset >= stream->base && stream->base + offset <= stream->end) {
			stream->ptr = stream->base + offset;
			return 0;
		}
	} else if (fromwhere == SEEK_CUR){
		if (stream->ptr + offset >= stream->base && stream->ptr + offset <= stream->end) {
			stream->ptr = stream->ptr + offset;
			return 0;
		}
	} else if (fromwhere == SEEK_END){
		if (stream->end + offset >= stream->base && stream->end + offset <= stream->end) {
			stream->ptr = stream->end + offset;
			return 0;
		}
	}
	return -1;
}

int fclose(FILE *stream) {
	stream->end++;
	*(stream->end) = '\0';
	return 0;
}
