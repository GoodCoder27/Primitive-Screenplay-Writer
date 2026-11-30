#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defines.h"
#include "pdfgen.h"
#include "process.h"

/*
IF DIAG:

*/
void process_element(Entry *entries, uint32 cur_page, uint32 i, uint32 *y) {
    if ((str8_compare(entries[i].type, NEW_STR8("CHR")) == 1)
        || (str8_compare(entries[i].type, NEW_STR8("PRL")) == 1)) {
        return;
    }

    if (str8_compare(entries[i].type, NEW_STR8("DLG")) == 1) {
        if (str8_compare(entries[i - 1].type, NEW_STR8("PRL")) == 1) {

        } else {
        }
    } else if (str8_compare(entries[i].type, NEW_STR8("TLE")) == 1) {

    } else if (str8_compare(entries[i].type, NEW_STR8("SLG")) == 1) {

    } else {
    }
}

void process_pdf(Entry *entry, float *y, struct pdf_doc *pdf,
                 uint32 *lines_written) {
    str8 type = entry->type;
    char *text = str8_convert(entry->text);
    float start;
    float height;
    // TODO: if there is not enough vertical space, then create a new page
    // TODO: Maybe implement CONT'D

    /* check if a new page needs to be added with three lines remaining */
    if (*y <= 108.0f) {
        pdf_append_page(pdf);
        *y = 720.0f;
    }

    if (str8_compare(type, NEW_STR8("CHR")) == 1) {
        start = 266.4f;
        pdf_add_text(pdf, NULL, text, SIZE, start, *y, PDF_BLACK);
        *y -= 12.0f;
        *lines_written += 2;
    } else if (str8_compare(type, NEW_STR8("PRL")) == 1) {
        start = 223.2f;
        // TODO: wrap in parentheses
        // 3.5in to 4.5in -> 72 points
        pdf_add_text_wrap(pdf, NULL, text, SIZE, start, *y, PDF_BLACK, 180.0f,
                          PDF_ALIGN_LEFT, &height);
        *y -= (height);
        *lines_written += 2;
    } else if (str8_compare(type, NEW_STR8("DLG")) == 1) {
        start = 180.0f;
        // 3.5 inches of writing space * 72 (points per inch) / 7.2 (width of each character) = 35
        pdf_add_text_wrap(pdf, NULL, text, SIZE, start, *y, PDF_BLACK, 252.0f,
                          PDF_ALIGN_LEFT, &height);
        *y -= (height + 12.0f);
        *lines_written += 2;
    } else if (str8_compare(type, NEW_STR8("TLE")) == 1) {
        start = 306.0f;
        pdf_add_text(pdf, NULL, text, SIZE, start, *y, PDF_BLACK);
        *y -= 24.0f;
        *lines_written += 2;
    } else {
        // from 1.5in (left) to 1.0in (right) * 432 points (6in)
        start = 108.0f;
        pdf_add_text_wrap(pdf, NULL, text, SIZE, start, *y, PDF_BLACK, 432,
                          PDF_ALIGN_LEFT, &height);
        *y -= height + 12.0f;
        *lines_written += (height / 12.0f);
    }

    free(text);
}

ScreenPlay *process_file(const char *path) {
    str8 contents = {0};
    ScreenPlay *play = malloc(sizeof(ScreenPlay));

    FILE *file = fopen(path, "rb");
    if (!file) {
        perror("Could not open the file\n");
        exit(1);
    }

    fseek(file, 0, SEEK_END);
    uint64 size = ftell(file);
    fseek(file, 0, SEEK_SET);

    contents.size = size;
    contents.str = malloc(size);
    if (contents.str == NULL) {
        perror("Malloc failed\n");
        exit(1);
    }

    fread(contents.str, 1, contents.size, file);

    fclose(file);

    uint32 cur = 0;
    uint32 cap = 10;
    uint32 *bracket_locations = (uint32 *)malloc(sizeof(uint32) * cap);
    if (bracket_locations == NULL) {
        perror("Malloc failed\n");
        exit(1);
    }
    for (uint32 i = 0; i < contents.size; i++) {
        if (contents.str[i] == '[') {
            if (cur >= cap) {
                cap *= 2;
                uint32 *temp = realloc(bracket_locations, sizeof(uint32) * cap);
                if (temp == NULL) {
                    perror("Realloc failed\n");
                    exit(1);
                }
                bracket_locations = temp;
            }
            bracket_locations[cur] = i;
            cur++;
        }
    }
    Entry *entries = (Entry *)malloc(sizeof(Entry) * cur);
    if (entries == NULL) {
        perror("Malloc failed\n");
        exit(1);
    }
    for (uint32 i = 0; i < cur - 1; i++) {
        entries[i].text = str8_substr(contents, bracket_locations[i] + 5,
                                      bracket_locations[i + 1] - 1);
        entries[i].type = str8_substr(contents, bracket_locations[i] + 1,
                                      bracket_locations[i] + 4);
    }
    entries[cur - 1].text =
        str8_substr(contents, bracket_locations[cur - 1] + 5, contents.size);
    entries[cur - 1].type =
        str8_substr(contents, bracket_locations[cur - 1] + 1,
                    bracket_locations[cur - 1] + 4);

    play->entries = (Entry *)malloc(sizeof(Entry) * cur);
    play->entries = memcpy(play->entries, entries, sizeof(Entry) * cur);
    play->shots = cur;
    play->contents = contents;
    play->cur_page = 1;

    free(entries);
    free(bracket_locations);

    return play;
}

void screen_play_process(ScreenPlay *play, struct pdf_doc *pdf) {
    pdf_append_page(pdf);
    float y = 720.0f;
    uint32 lines_written = 0;

    for (uint32 i = 0; i < play->shots; i++) {
        process_pdf(&play->entries[i], &y, pdf, &lines_written);
    }
}

void screen_play_destroy(ScreenPlay *play) {
    free(play->entries);
    free(play->contents.str);
    free(play);
}
