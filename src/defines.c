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
// Returns the split index in str where `target_line` (1-based) ends,
// or str.size if the string ends before `target_line`,
// or UINT32_MAX if `target_line` is invalid (0) or margins are invalid.
uint32 str8_split_index_for_line(str8 str, float startx, float endx,
                                 char cmp, uint32 target_line) {
    if (endx <= startx || target_line == 0 || str.str == NULL || str.size == 0) {
        return UINT32_MAX;
    }

    size_t max_width = (size_t)(endx - startx);
    if (max_width == 0) {
        return UINT32_MAX;
    }

    uint32 current_line = 1;
    size_t line_start = 0;
    uint32 last_delim_idx = UINT32_MAX;

    for (uint32 i = 0; i < str.size; i++) {
        size_t current_len = (size_t)(i - line_start);

        if (current_len > max_width) {
            uint32 split_at;
            if (last_delim_idx != UINT32_MAX && last_delim_idx >= line_start) {
                // Break at the last delimiter on this line
                split_at = last_delim_idx;
                line_start = (size_t)last_delim_idx + 1;
            } else {
                return UINT32_MAX;
            }

            if (current_line == target_line) {
                return split_at;
            }

            current_line++;
            last_delim_idx = UINT32_MAX;
            // Re-evaluate character i on the new line
            i = (uint32)(line_start - 1);
            continue;
        }

        if (str.str[i] == cmp) {
            last_delim_idx = i;
        }
    }

    // If the text finishes on or before target_line, return end of string
    if (current_line <= target_line) {
        return str.size;
    }

    return UINT32_MAX;
}
/*uint32 str8_split_in_lines(str8 str, float startx, float endx, char cmp,
                           uint32 lines) {
    if (endx < startx) {
        printf("Brochacho end margin has to be more than start margin\n");
        exit(1);
    }
    size_t max_width = (size_t)(endx - startx);
    if (str.size < (uint32)max_width) {
        return NULL;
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
            if (used == lines)
                return i;
        }
        used_chars++;
    }

    if (used_chars > max_width) {
        used++;
    }

    return NULL;
}*/
