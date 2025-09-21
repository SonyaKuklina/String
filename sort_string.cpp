#include <stdio.h>
#include "sort_string.h"
#include "struct_text.h"
#include <cassert>
#include "string_comparison.h"

void BubbleSort(TextPr* text_ptr, Sizes* size_par) {

    assert(text_ptr != NULL);
    assert(size_par != NULL);

    for (int i = 0; i < (size_par -> size_text) - 1; i++) {
        for (int j = 0; j < (size_par-> size_text) - 1; j++) {

            if (Strcmp((text_ptr + j) -> text, (text_ptr + j + 1) -> text ) == 1) {
                ChangeStrings(&((text_ptr + j) -> text), &((text_ptr + j + 1) -> text));
            }
        }
    }

}

void BubbleSortBack(TextPr* text_ptr, Sizes* size_par) {

    assert(text_ptr != NULL);
    assert(size_par != NULL);

    for (int i = 0; i < (size_par -> size_text) - 1; i++) {
        for (int j = 0; j < (size_par-> size_text) - 1; j++) {
            if (BackStrcmp((text_ptr + j) -> text, (text_ptr + j + 1) -> text ) == 1) {
                ChangeStrings(&((text_ptr + j) -> text), &((text_ptr + j + 1) -> text));
            }
        }
    }

}

int CompareStrcmp(const void* string1, const void* string2) {

    assert(string1 != NULL);
    assert(string2 != NULL);

    const TextPr* str1 = (const TextPr*)(string1);
    const TextPr* str2 = (const TextPr*)(string2);

    assert(str1 != NULL);
    assert(str2 != NULL);

    return Strcmp(str1 -> text ,str2 -> text);

}

int CompareBackStrcmp(const void* string1, const void* string2) {

    assert(string1 != NULL);
    assert(string2 != NULL);

    const TextPr* str1 = (const TextPr*)(string1);
    const TextPr* str2 = (const TextPr*)(string2);
    return BackStrcmp(str1 -> text, str2 -> text);
}

int SortAndOutOnegin(TextPr* text_ptr, char* bufer, Sizes* size_par) {

    assert(text_ptr != NULL);
    assert(bufer != NULL);
    assert(size_par != NULL);

    const char* title1_onegin = "ONEGIN. REGUAL SORTING\n\n";
    const char* title2_onegin = "\n\n\n\n\nONEGIN. REVERSE SORT\n\n";
    const char* title_onegin  = "\n\n\n\n\nONEGIN. WITHOUT SORT\n\n";

    FILE* file_out = fopen("OneginOut.txt", "w");

    if (DirectSort(text_ptr, size_par, title1_onegin, file_out) == -1) {
        return -1;
    }

    ReverseSort(text_ptr, size_par, title2_onegin, file_out);

    WithoutSort(text_ptr, size_par, bufer, title_onegin, file_out);

    printf("%s", bufer + 3);

    return 0;

}

int DirectSort(TextPr* text_ptr, Sizes* size_par, const char* title1_onegin, FILE* file_out) {

    assert(text_ptr != NULL);
    assert(size_par != NULL);
    assert(file_out != NULL);

    qsort(text_ptr, (size_par -> size_text), sizeof(TextPr), CompareStrcmp);
    /*for (int i = 0; i < (size_par -> size_text); i++) {
        printf("%s ", (text_ptr + i) -> text);
    } */
    if (file_out == NULL)
        return -1;

    fputs(title1_onegin, file_out);
    int index = 0;
    TextPr* start_text_ptr = text_ptr;
    while (index < (size_par -> size_text)) {
        //printf("%d ", *(text_ptr -> text));
        fputs((start_text_ptr -> text), file_out);
        fputc('\n', file_out);
        index++;
        start_text_ptr++;
    }
    return 0;

}

void ReverseSort(TextPr* text_ptr, Sizes* size_par, const char* title2_onegin, FILE* file_out) {

    assert(text_ptr != NULL);
    assert(size_par != NULL);
    assert(file_out != NULL);

    qsort(text_ptr, (size_par -> size_text), sizeof(TextPr), CompareBackStrcmp);

    TextPr* start_text_ptr = text_ptr;
    fputs(title2_onegin, file_out);
    int index = 0;
    while (index < (size_par -> size_text)) {
        fputs((start_text_ptr -> text), file_out);
        fputc('\n', file_out);
        index++;
        start_text_ptr++;
    }

}

void WithoutSort(TextPr* text_ptr, Sizes* size_par, char* bufer, const char* title_onegin, FILE* file_out) {

    assert(text_ptr != NULL);
    assert(size_par != NULL);
    assert(file_out != NULL);
    assert(bufer != NULL);

    fputs(title_onegin, file_out);

    int index = 0;
   // printf("%s", bufer);
    while (index < (size_par -> size_text)) {
        fputs(bufer, file_out);
        fputc('\n', file_out);
        bufer +=  (text_ptr -> len_str) + 1;
        printf("%d ", (text_ptr -> len_str));
        text_ptr++;
        index++;
    }

}
