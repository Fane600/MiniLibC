// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

void *malloc(size_t size) {
    void *len_pointer;
    size_t len = size + sizeof(size_t); // Adaugam spațiu suplimentar pentru a stoca dimensiunea alocata

    // Folosim mmap pentru a aloca memorie, cu permisiuni de citire si scriere
    len_pointer = mmap(0, len, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    // Cazul in care alocarea nu reuseste
    if (len_pointer == MAP_FAILED) {
        return NULL; // Returnam NULL daca alocarea esueaza
    }

    // Stocam dimensiunea blocului de memorie în zona alocata
    *((size_t *)len_pointer) = len;

    // Returnam pointerul la zona de memorie utilizabila, dupa dimensiune
    return (void *)((char *)len_pointer + sizeof(size_t));
}


void *calloc(size_t nmemb, size_t size) {
    size_t total_size = nmemb * size;

    //  Verificam overflow-ul
    if (nmemb != 0 && total_size / nmemb != size) {
        return NULL;
    }
    //  Cazul in care alocarea nu reuseste
    void *ptr = malloc(total_size);
    if (ptr == NULL) {
        return NULL;
    }

    //  Folosim memset sa facem toti octetii 0
    memset(ptr, 0, total_size);
    return ptr;
}

void free(void *ptr) {
    if (ptr == NULL) {
        return;
    }
    void *len_pointer = (char *)ptr - sizeof(size_t);
    size_t len = *((size_t *)len_pointer);
    munmap(len_pointer, len);
}

void *realloc(void *ptr, size_t size) {
    //  In caz in care ptr este null atunci putem folosi direct malloc
    if (ptr == NULL) {
        return malloc(size);
    }

    //  Daca size este 0 atunci eliberam memoria si returnam null
    if (size == 0) {
        free(ptr);
        return NULL;
    }

    //  Partea de memorie alocata
    void *len_pointer = (char *)ptr - sizeof(size_t);
    size_t original_size = *((size_t *)len_pointer);

    //  Alocam o noua parte pentru size-ul cerut
    void *new_ptr = malloc(size);
    //  Cazul in care alocarea nu reuseste
    if (new_ptr == NULL) {
        return NULL;
    }

    //  Copiem ce se afla inainte in partea originala de memorie in noua parte alocata de noi
    size_t copy_size;
    if (original_size < size) {
        copy_size = original_size;
    } else {
        copy_size = size;
    }
    memcpy(new_ptr, ptr, copy_size);

    //  Eliberam memoria pentru ce am mutat in noua parte de memorie realocata
    free(ptr);

    return new_ptr;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size) {
    //  Calculam marimea
    size_t total_size = nmemb * size;
    //  Verificam overflow
    if (nmemb != 0 && total_size / nmemb != size) {
        return NULL;
    }

    //  Ne folosim de realloc implementat mai sus
    return realloc(ptr, total_size);
}
