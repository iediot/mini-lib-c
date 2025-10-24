// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	/* TODO: Implement strcpy(). */
	size_t i = 0;

	for (i = 0; source[i] != '\0'; i++) {
		destination[i] = source[i];
	}

	destination[i] = '\0';
	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncpy(). */
	for(size_t i = 0; i < len; i++) {
		destination[i] = source[i];
	}

	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO: Implement strcat(). */
	size_t len = strlen(source), i = 0, destLen = strlen(destination);

	for(i = 0; i < len; i++) {
		destination[destLen + i] = source[i];
	}

	destination[destLen + i] = '\0';
	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncat(). */
	size_t i = 0, destLen = strlen(destination);

	for(i = 0; i < len; i++) {
		destination[destLen + i] = source[i];
	}

	destination[destLen + i] = '\0';
	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO: Implement strcmp(). */
	size_t len = strlen(str1) > strlen(str2) ? strlen(str2) : strlen(str1), i = 0;

	for(i = 0; i <= len; i++) {
		if(str1[i] != str2[i]) {
			return str1[i] - str2[i];
		}
	}

	return 0;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO: Implement strncmp(). */
	size_t i = 0;

	for(i = 0; i < len; i++) {
		if(str1[i] != str2[i]) {
			return str1[i] - str2[i];
		}
	}

	return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO: Implement strchr(). */
	size_t i = 0;

	for(; *str != '\0'; str++, i++) {
		if(*str == c) {
			return (char *)str;
		}
	}

	return NULL;
}

char *strrchr(const char *str, int c)
{
	/* TODO: Implement strrchr(). */
	size_t i = 0, len = strlen(str);
	char *pos = NULL;

	for(; *str != '\0'; str++, i++) {
		if(*str == c) {
			pos = (char *)str;
		}
	}

	return pos;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strstr(). */
	size_t nedLen = strlen(needle), hayLen = strlen(haystack), i = 0;

	for (i = 0; i + nedLen <= hayLen; i++) {
		if (strncmp(haystack + i, needle, nedLen) == 0) {
			return (char *)(haystack + i);
		}
	}

	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strrstr(). */
	size_t nedLen = strlen(needle), hayLen = strlen(haystack), i = 0;
	char *ptr = NULL;

	for (i = 0; i + nedLen <= hayLen; i++) {
		if (strncmp(haystack + i, needle, nedLen) == 0) {
			ptr = (char *)(haystack + i);
		}
	}

	return ptr;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memcpy(). */
	size_t i = 0;

	for(i = 0; i < num; i++) {
		((char *)destination)[i] = ((char *)source)[i];
	}

	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memmove(). */
	size_t i = 0;

	if (destination == source || num == 0) {
		return destination;
	}

	if (destination > source) {
		for (i = 0; i < num; i++) {
			((char *)destination)[i] = ((char *)source)[i];
		}
	} else {
		for (i = num; i > 0; i--) {
			((char *)destination)[i - 1] = ((char *)source)[i - 1];
		}
	}

	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO: Implement memcmp(). */
	size_t i = 0;

	for(i = 0; i < num; i++) {
		if(*((char *)ptr1) != *((char *)ptr2)) {
			return *((char *)ptr1) - *((char *)ptr2);
		}
	}

	return 0;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO: Implement memset(). */

	size_t i = 0;
	unsigned char *src = (unsigned char *)source;
	unsigned char val = (unsigned char)value;

	for (i = 0; i < num; ++i) {
		src[i] = val;
	}

	return source;
}
