#ifndef DEFINES_H
#define DEFINES_H

#include <stddef.h>
#include <stdint.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define NEW_STR8(s) (str8){(char *)(s), sizeof((s)) - 1}
#define FMT_STR8(s) (int)(s).size, (s).str

static const float SIZE = 12.0f;

typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;
typedef int8_t int8;
typedef int16_t int16;
typedef int32_t int32;
typedef int64_t int64;

typedef uint8_t bool8;

typedef struct {
  char *str;
  size_t size;
} str8;

str8 str8_substr(str8 str, uint64 start, uint64 end);
bool8 str8_compare(str8 str1, str8 str2);
char *str8_convert(str8 str);
uint32 str8_split_in_lines(str8 str, float startx, float endx, char cmp,
                           uint32 lines);
uint32 str8_split_index_for_line(str8 str, float startx, float endx,
                                 char cmp, uint32 target_line);

#endif /* DEFINES_H */
