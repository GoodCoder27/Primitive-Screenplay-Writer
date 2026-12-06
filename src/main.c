#include <stdio.h>
#include <stdlib.h>
#include "defines.h"
#include "pdfgen.h"
#include "process.h"

// coordinates 1/72 of an inch
// (0,0) bottom left
// length of each character -> 7.20 points
// height of each character -> 12.0 points
// 60 characters in one line
// 54 lines per page

struct pdf_doc *set_up_pdf(struct pdf_info info);
void required_margins(struct pdf_doc *pdf);

int32 main(int argc, char **argv) {
    char* path;
    char* output;
    if (argc < 3) {
        printf("Usage script [input path] [output path]\n");
        return 1;
    } else {
        path = argv[1];
        output = argv[2];
    }
    ScreenPlay *play = process_file(path);
    struct pdf_info info = {
        .creator = "Name",
        .producer = "Name",
        .title = "Script",
        .author = "Name",
        .subject = "Script",
    };
    struct pdf_doc *pdf = set_up_pdf(info);
    screen_play_process(play, pdf);
    if (pdf_save(pdf, output) < 0) {
        printf("could not save the pdf\n");
        exit(1);
    }
    screen_play_destroy(play);
    pdf_destroy(pdf);

    return 0;
}

struct pdf_doc *set_up_pdf(struct pdf_info info) {
    struct pdf_doc *pdf =
        pdf_create(PDF_LETTER_WIDTH, PDF_LETTER_HEIGHT, &info);
    if (!pdf) {
        printf("Could not create a pdf file.\n");
        exit(1);
    }

    pdf_set_font(pdf, "Courier");
    return pdf;
}
