#ifndef PROCESS_H
#define PROCESS_H

#include "defines.h"
#include "pdfgen.h"

/* types
types:
    - SLUGS         -> SLG
    - TITLE         -> TLE
    - CHARACTER     -> CHR
    - DIALOGUE      -> DLG
    - PARENTHETICAL -> PRL
    - ACTION        -> ACT
*/

typedef struct {
    str8 text;
    str8 type;
    bool8 newPage;
} Entry;

typedef struct {
    uint32 shots;
    uint32 cur_page;
    Entry *entries;
    str8 contents;
} ScreenPlay;

ScreenPlay *process_file(const char *path);
void screen_play_destroy(ScreenPlay *play);
void screen_play_process(ScreenPlay *play, struct pdf_doc *pdf);

#endif /* PROCESS_H */
