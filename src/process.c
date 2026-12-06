#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defines.h"
#include "pdfgen.h"
#include "process.h"

static void write_dialogue(struct pdf_doc *pdf, float *y, char* text, char* prl, char* dia, bool8 writePrl) {
    float start;
    // character name
    start = 266.4f;
    pdf_add_text(pdf, NULL, text, SIZE, start, *y, PDF_BLACK);
    *y -= 12.0f;

    if (writePrl == 1) {
        float height;
        // parenthetical
        start = 216.0f;
        pdf_add_text_wrap(pdf, NULL, prl, SIZE, start, *y, PDF_BLACK, 144.0f,
                          PDF_ALIGN_LEFT, &height);
        *y -= (height);
    }

    float height;
    // dialogue
    start = 180.0f;
    // 3.5 inches of writing space * 72 (points per inch) / 7.2 (width of each character) = 35
    pdf_add_text_wrap(pdf, NULL, dia, SIZE, start, *y, PDF_BLACK, 252.0f,
                      PDF_ALIGN_LEFT, &height);
    *y -= (height + 12.0f);
}

static void process_pdf(Entry *entry, Entry *prl, Entry *dia, float *y, struct pdf_doc *pdf) {
    str8 type = entry->type;
    char *text = str8_convert(entry->text);
    float start;
    float height;

    if (str8_compare(type, NEW_STR8("CHR")) == 1) {
        char* dlg_char = str8_convert(dia->text);
        if (prl != NULL) {
            float check = 0.0f;
            start = 223.2f;
            char* prl_char = str8_convert(prl->text);
            pdf_add_text_wrap(pdf, NULL, prl_char, SIZE, start, *y, PDF_BLACK, 144.0f, PDF_ALIGN_NO_WRITE, &check);

            if (*y - check + 12.0f > 72.0f) {            
                float space_left = *y - check;
                start = 180.0f;
                if (space_left + 12.0f > 72.0f) {
                    write_dialogue(pdf, y, text, prl_char, dlg_char, 1);
                } else if (space_left + 12.0f < 72.0f) {
                    uint32 lines_left = (check - 72.0f - 12.0f) / 12;
                    uint32 used = str8_split_sentence_for_line(dia->text, 252.0f, '.', lines_left);
                    str8 previous = str8_substr(dia->text, 0, used);
                    str8 next     = str8_substr(dia->text, used, dia->text.size-1);
                    char* prev = str8_convert(previous);
                    char* nxt  = str8_convert(next);

                    write_dialogue(pdf, y, text, prl_char, prev, 1);
                    pdf_append_page(pdf);
                    *y = 720.0f;
                    char* contd = " (CONT'D)";
                    size_t new_size = strlen(text) + strlen(contd) + 1;
                    // Resize the memory block
                    char *temp = realloc(text, new_size);
                    if (temp != NULL) {
                        text = temp;
                        strcat(text, contd);
                    }

                    write_dialogue(pdf, y, text, NULL, nxt, 0);
                    free(prev);
                    free(nxt);
                } else {
                    write_dialogue(pdf, y, text, prl_char, dlg_char, 1);
                    pdf_append_page(pdf);
                    *y = 720.0f;
                }
            } else if (*y - check + 12.0f <= 72.0f) {
                pdf_append_page(pdf);
                *y = 720.0f;
                write_dialogue(pdf, y, text, prl_char, dlg_char, 1);
            }
            free(prl_char);
        } else {
            start = 180.0f;
            float check = 0.0f;
            pdf_add_text_wrap(pdf, NULL, dlg_char, SIZE, start, *y, PDF_BLACK, 252, PDF_ALIGN_NO_WRITE, &check);

            if (*y - check + 12.0f > 72.0f) {
                write_dialogue(pdf, y, text, NULL, dlg_char, 0);
            } else if (*y - check + 12.0f < 72.0f && *y - check - 12.0f > 0.0f) {
                uint32 lines_left = (*y - 72.0f - 12.0f) / 12;
                printf("%u\n", lines_left);
                uint32 used = str8_split_sentence_for_line(dia->text, 252.0f, '.', lines_left) + 1;
                printf("%u\n", used);
                str8 previous = str8_substr(dia->text, 0, used);
                str8 next     = str8_substr(dia->text, used, dia->text.size);
                char* prev = str8_convert(previous);
                char* nxt  = str8_convert(next);

                printf("A: %s\n\n", prev);
                printf("B: %s\n", nxt);
                write_dialogue(pdf, y, text, NULL, prev, 0);
                pdf_append_page(pdf);
                *y = 720.0f;
                char* contd = " (CONT'D)";
                size_t new_size = strlen(text) + strlen(contd) + 1;
                // Resize the memory block
                char *temp = realloc(text, new_size);
                if (temp != NULL) {
                    text = temp;
                    strcat(text, contd);
                }

                write_dialogue(pdf, y, text, NULL, nxt, 0);
                free(prev);
                free(nxt);
            } else {
                pdf_append_page(pdf);
                *y = 720.0f;
                write_dialogue(pdf, y, text, NULL, dlg_char, 0);
            }            
        }
        free(dlg_char);
    } else if (str8_compare(type, NEW_STR8("TLE")) == 1) {
        start = 266.4f;
        pdf_add_text(pdf, NULL, text, SIZE, start, *y, PDF_BLACK);
        *y -= 24.0f;
    } else {
        start = 108.0f;
        float check = 0.0f;
        pdf_add_text_wrap(pdf, NULL, text, SIZE, start, *y, PDF_BLACK, 432, PDF_ALIGN_NO_WRITE, &check);
        if (*y - check > 72.0f) {
            // from 1.5in (left) to 1.0in (right) = 432 points (6in)
            pdf_add_text_wrap(pdf, NULL, text, SIZE, start, *y, PDF_BLACK, 432,
                              PDF_ALIGN_LEFT, &height);
            *y -= height + 12.0f;
        } else if (*y - check < 72.0f) {
            uint32 space_left = (*y - 72.0f) / 12;
            uint32 used = str8_split_sentence_for_line(entry->text, 432.0f, '.', space_left) + 1;
            if (used != UINT32_MAX && *y - 72.0f > 0) {
                str8 previous = str8_substr(entry->text, 0, used);
                str8 next     = str8_substr(entry->text, used, entry->text.size);
                char* prev = str8_convert(previous);
                char* nxt  = str8_convert(next);
                pdf_add_text_wrap(pdf, NULL, prev, SIZE, start, *y,
                                  PDF_BLACK, 432, PDF_ALIGN_LEFT, &height);
                pdf_append_page(pdf);
                *y = 720.0f;
                pdf_add_text_wrap(pdf, NULL, nxt, SIZE, start, *y,
                                  PDF_BLACK, 432, PDF_ALIGN_LEFT, &height);
                *y -= height + 12.0f;
                free(prev);
                free(nxt);
            } else {
                pdf_append_page(pdf);
                *y = 720.0f;
                pdf_add_text_wrap(pdf, NULL, text, SIZE, start, *y, PDF_BLACK, 432, PDF_ALIGN_LEFT, &height);
                *y -= (height + 12.0f);
            }
        } else {
            // from 1.5in (left) to 1.0in (right) = 432 points (6in)
            pdf_add_text_wrap(pdf, NULL, text, SIZE, start, *y, PDF_BLACK, 432,
                              PDF_ALIGN_LEFT, &height);
            pdf_append_page(pdf);
            *y = 720.0f;
        }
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

    for (uint32 i = 0; i < play->shots; i++) {
        if (str8_compare(play->entries[i].type, NEW_STR8("DLG")) == 1 ||
            str8_compare(play->entries[i].type, NEW_STR8("PRL")) == 1) {
            continue;
        }
        if (str8_compare(play->entries[i].type, NEW_STR8("CHR")) == 1) {
            if (i + 2 < play->shots && str8_compare(play->entries[i+1].type, NEW_STR8("PRL"))) {
                process_pdf(&play->entries[i], &play->entries[i+1], &play->entries[i+2], &y, pdf);
                i += 2;
            } else if (i + 1 < play->shots) {
                process_pdf(&play->entries[i], NULL, &play->entries[i+1], &y, pdf);
                i += 1;
            }
        } else {
            process_pdf(&play->entries[i], NULL, NULL, &y, pdf);
        }
    }
}

void screen_play_destroy(ScreenPlay *play) {
    free(play->entries);
    free(play->contents.str);
    free(play);
}
