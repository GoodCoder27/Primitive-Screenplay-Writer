#include <stdint.h>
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

static bool8 is_sentence_ender(char c) {
    return c == '.' || c == '!' || c == '?';
}

// Finds the end index (exclusive of trailing delimiter) of `target_line`
// without splitting words across lines, preferring a sentence split on that line.
uint32 str8_split_sentence_for_line(str8 str, float width,
                                    char cmp, uint32 target_line) {
    if (target_line == 0 || str.str == NULL || str.size == 0) {
        return UINT32_MAX;
    }

    width /= 7.20f; // width of each character
    if (width == 0) {
        return UINT32_MAX;
    }

    uint32 current_line = 1;
    size_t line_start = 0;
    size_t last_delim = SIZE_MAX;

    for (size_t i = 0; i <= str.size; i++) {
        bool8 at_end = (i == str.size);
        bool8 is_delim = (!at_end && str.str[i] == cmp);
        size_t span_len = i - line_start;

        // If adding this character exceeds max_width, wrap before the current word
        if (!at_end && span_len > width) {
            if (last_delim == SIZE_MAX || last_delim <= line_start) {
                // Word starting at line_start is wider than max_width; cannot split word
                return UINT32_MAX;
            }

            size_t line_end = last_delim;
            if (current_line == target_line) {
                // 1. Prefer the latest sentence boundary inside [line_start, line_end)
                for (size_t k = line_end; k > line_start; k--) {
                    size_t idx = k - 1;
                    if (is_sentence_ender(str.str[idx])) {
                        // Include the punctuation mark; split right after it
                        return (uint32)(idx + 1);
                    }
                }
                // 2. Otherwise split cleanly at the word boundary
                return (uint32)line_end;
            }

            current_line++;
            line_start = last_delim + 1;
            while (line_start < str.size && str.str[line_start] == cmp) {
                line_start++;
            }
            last_delim = SIZE_MAX;
            i = line_start - 1;
            continue;
        }

        if (is_delim) {
            last_delim = i;
        }

        if (at_end) {
            if (current_line == target_line) {
                for (size_t k = str.size; k > line_start; k--) {
                    size_t idx = k - 1;
                    if (is_sentence_ender(str.str[idx])) {
                        return (uint32)(idx + 1);
                    }
                }
                return (uint32)str.size;
            }
        }
    }

    return UINT32_MAX;
}
