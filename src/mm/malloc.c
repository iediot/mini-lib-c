// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

void *malloc(size_t size)
{
	/* TODO: Implement malloc(). */
	if (size == 0)
		return NULL;

	void *ptr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

	if (ptr == MAP_FAILED) {
		return NULL;
    }

	if (mem_list_add(ptr, size) < 0) {
		munmap(ptr, size);
		return NULL;
	}

	return ptr;
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO: Implement calloc(). */
	if (mem_list_head.next == NULL) {
		mem_list_init();
    }

	if (nmemb == 0 || size == 0) {
		return NULL;
    }

	if (nmemb > ((size_t)-1) / size) {
		return NULL;
    }

	size_t total = nmemb * size;
	void *ptr = malloc(total);

	if (!ptr) {
		return NULL;
    }

	memset(ptr, 0, total);
	return ptr;
}

void free(void *ptr)
{
	/* TODO: Implement free(). */
	if (mem_list_head.next == NULL) {
		mem_list_init();
    }

	if (ptr == NULL) {
		return;
    }

	struct mem_list *item = mem_list_find(ptr);

	if (!item) {
		return;
    }

	munmap(item->start, item->len);
	mem_list_del(item->start);
}

void *realloc(void *ptr, size_t size)
{
	/* TODO: Implement realloc(). */
	if (mem_list_head.next == NULL) {
		mem_list_init();
    }

	if (ptr == NULL) {
		return malloc(size);
    }

	if (size == 0) {
		free(ptr);
		return NULL;
	}

	struct mem_list *it = mem_list_find(ptr);
	if (!it) {
		return NULL;
    }

	void *np = mremap(ptr, it->len, size, MREMAP_MAYMOVE);
	if (np == MAP_FAILED) {
		return NULL;
    }

	mem_list_del(ptr);
	(void)mem_list_add(np, size);
	return np;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	/* TODO: Implement reallocarray(). */
	if (mem_list_head.next == NULL) {
		mem_list_init();
    }

	if (nmemb == 0 || size == 0) {
		free(ptr);
		return NULL;
	}

	if (nmemb > ((size_t)-1) / size) {
		return NULL;
    }

	return realloc(ptr, nmemb * size);
}
