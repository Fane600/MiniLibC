// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	int i;
	//  Modificam caracter cu caracter
	for (i = 0; source[i] != '\0'; i++) {
		destination[i] = source[i];
	}
	//  Adaugam caracterul null la finalul sirului
	destination[i] = '\0';
	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	size_t i;
	//  Modificam caracter cu caracter pana la len specificat sau
	//  daca len e mai mare ca string-ul pana cand se termina string-ul
	for (i = 0; i < len && source[i] != '\0'; i++) {
		destination[i] = source[i];
	}
	//  Daca string-ul a fost mai mic ca len in destinatie restul caracterelor le punem null
	while(i < len) {
		destination[i] = '\0';
		i++;
	}
	return destination;
}

char *strcat(char *destination, const char *source)
{
	int i, j;
	//  Parcurgem cu indexul i pana la finalul destination
	for (i = 0; destination[i] != '\0'; i++){}
	//  De la final incepem si adaugam caracter cu caracter string-ul source
	for (j = 0; source[j] != '\0'; i++, j++) {
		destination[i] = source[j];
	}
	//  La final adaugam caracterul null
	destination[i] = '\0';
	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	size_t i, j;
	//  Acelasi lucru ca la strcat dar ne oprim daca atingem len specificat
	for (i = 0; destination[i] != '\0'; i++){}
	for (j = 0; j < len && source[j] != '\0'; i++, j++) {
		destination[i] = source[j];
	}
		destination[i] = '\0';

	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	int i = 0;
	//  Parcurgem pana cand gasim o diferenta intre cele doua siruri
	//  si in functie de asta returnam 1 sau -1, depinde de caz
	while (str1[i] != '\0' || str2[i] != '\0') {
		if (str1[i] > str2[i]) {
			return 1;
		}
		if (str1[i] < str2[i]) {
			return -1;
		}
		i++;
	}
	//  Daca nu s-a gasit nicio diferenta returnam 0
	return 0;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	size_t i;
	//  Acelasi lucru  ca la strcmp doar ca comparam pana la len
	for (i = 0; i < len; i++) {
		if (str1[i] < str2[i]) {
			return -1;
		}
		if (str1[i] > str2[i]) {
			return 1;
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
	int i;
	//  Cautam caracterul si apoi returnam adresa unde a fost gasit prima oara
	for(i = 0; str[i] != '\0'; i++) {
		if (str[i] == (char) c) {
			return (char *)&str[i];
		}
	}
	return NULL;
}

char *strrchr(const char *str, int c)
{
	int i;
	//  Cautam caracterul de la dreapta la stanga si apoi returnam adresa unde a fost gasit prima oara
	//  adica ultima oara daca ar fi fost de la stanga la dreapta
	for (i = strlen(str); i != -1; i--) {
		if (str[i] == (char) c) {
			return (char *)&str[i];
		}
	}
	return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	int i = 0, j = 0;
	int len_haystack = strlen(haystack);
	int len_needle = strlen(needle);

	if (len_needle == 0) {
        return (char *)haystack;
    }

	while (j < len_haystack) {
		//  Cand i ajunge la len_needle inseamna ca am gasit string-ul si returnam adresa unde incepe acesta
		if (i == len_needle) {
			return (char*)&haystack[j - len_needle];
		}
		//  Am gasit un caracter din haystack care corespunde cu cel din needle
		if (haystack[j] == needle[i]) {
			i++;
		} else {
			i = 0;
		}
		j++;
	}
	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	int len_haystack = strlen(haystack);
	int len_needle = strlen(needle);
	int i = len_needle - 1, j = len_haystack - 1;
	if (len_needle == 0) {
        return (char *)haystack;
    }
	//  Aproximativ acelasi lucru doar ca cautam din dreapta spre stanga
	//  si comparam string-urile de la final la inceput
	while (j > 0) {
		if (i == 0) {
			return (char*)&haystack[j];
		}
		if (haystack[j] == needle[i]) {
			i--;
		} else {
			i = len_needle - 1;
		}
		j--;
	}
	return NULL;
}

void *memcpy(void *destination, const void *source, size_t num)
{
    size_t i;

    // Copiem fiecare octet din sursa in destinatie
    for (i = 0; i < num; i++) {
        ((char *)destination)[i] = ((const char *)source)[i];
    }

    // Returnam pointerul la destinatie
    return destination;
}

void *memmove(void *destination, const void *source, size_t num) {
    unsigned char *dest = (unsigned char *)destination;
    const unsigned char *src = (const unsigned char *)source;

    if (dest == src || num == 0) {
        return destination;
    }

    if (src < dest && (src + num) > dest) {
        //  Daca se suprapun src si dest copiem invers
        src = src + num;
        dest = dest + num;
        while (num > 0) {
            src--;
            dest--;
            *dest = *src;
            num--;
        }
    } else {
        //  In cazul in care nu se suprapun procedam normal
        while (num > 0) {
            *dest = *src;
            dest++;
            src++;
            num--;
        }
    }

    return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
    size_t i;
    const unsigned char *p1 = (const unsigned char *)ptr1;
    const unsigned char *p2 = (const unsigned char *)ptr2;

    // Parcurgem fiecare octet si comparam valorile lor
    for (i = 0; i < num; i++) {
        if (p1[i] < p2[i]) {
            // Daca p1[i] este mai mic decat p2[i], returnam -1
            return -1;
        }
        if (p1[i] > p2[i]) {
            // Daca p1[i] este mai mare decat p2[i], returnam 1
            return 1;
        }
    }
    // Daca toate octetii sunt egali, returnam 0
    return 0;
}

void *memset(void *source, int value, size_t num) {
    unsigned char *src = (unsigned char *)source;
    unsigned char val = (unsigned char)value;

    // Setam fiecare octet din sursa la valoarea specificata
    while (num != 0) {
        *src++ = val;
        num--;
    }
    // Returnam pointerul la sursa initiala
    return source;
}
