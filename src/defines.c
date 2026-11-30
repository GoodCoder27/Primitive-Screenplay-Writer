#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defines.h"

str8 str8_substr(str8 str, uint64 start, uint64 end) {
    end = MIN(end, str.size);
    start = MIN(start, end);
    return (str8){.str = str.str + start, .size = end - start};
}

bool8 str8_compare(str8 str1, str8 str2) {
    if (str1.size != str2.size) {
        return 0;
    }
    for (uint64 i = 0; i < str1.size; i++) {
        if (str1.str[i] != str2.str[i]) {
            return 0;
        }
    }
    return 1;
}

char *str8_convert(str8 str) {
    char *cstr = malloc(str.size + 1);
    if (cstr == NULL) {
        return NULL;
    }

    memcpy(cstr, str.str, str.size);
    cstr[str.size] = '\0';
    return cstr;
}

uint32 str8_lines_used(str8 str, float startx, float endx, char cmp) {
    if (endx < startx) {
        printf("Brochacho end margin has to be more than start margin\n");
        exit(1);
    }
    size_t max_width = (size_t)(endx - startx);
    if (str.size < (uint32)max_width) {
        return 1;
    }

    uint32 used = 1;
    uint32 last_space = 0;
    while (str.str[last_space] != cmp && last_space < str.size) {
        last_space++;
    }
    size_t used_chars = last_space;
    for (uint32 i = last_space; i < str.size; i++) {
        if (str.str[i] == cmp) {
            if (used_chars > max_width) {
                used_chars = 0;
                i = i - last_space;
                used++;
            } else {
                last_space = i;
            }
        }
        used_chars++;
    }

    if (used_chars > max_width) {
        used++;
    }

    return used;
}
