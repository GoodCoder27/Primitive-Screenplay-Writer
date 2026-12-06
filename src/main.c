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

int32 main(void) {
    ScreenPlay *play = process_file("./test2.md");
    struct pdf_info info = {
        .creator = "Vlad",
        .producer = "Vlad",
        .title = "Script",
        .author = "Vlad",
        .subject = "Script",
        .date = "Today",
    };
    struct pdf_doc *pdf = set_up_pdf(info);
    screen_play_process(play, pdf);
    if (pdf_save(pdf, "output.pdf") < 0) {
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

void required_margins(struct pdf_doc *pdf) {
    pdf_add_line(pdf, NULL, 108, 720, 540, 720, 5, PDF_BLACK); /* top */
    pdf_add_line(pdf, NULL, 108, 72, 540, 72, 5, PDF_BLACK);   /* bottom */
    pdf_add_line(pdf, NULL, 108, 720, 108, 72, 5, PDF_BLACK);  /* left */
    pdf_add_line(pdf, NULL, 540, 720, 540, 72, 5, PDF_BLACK);  /* right */
    pdf_add_line(pdf, NULL, 266.4, 700, 338.4, 700, 5,
                 PDF_BLACK); /* character */
    pdf_add_line(pdf, NULL, 223.2, 690, 295.2, 690, 5,
                 PDF_BLACK); /* parentheticals */
    pdf_add_line(pdf, NULL, 180, 680, 432, 680, 5, PDF_BLACK); /* dialogue */
}
