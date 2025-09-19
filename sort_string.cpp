#include <stdio.h>
#include "sort_string.h"
#include "struct_text.h"
#include <cassert>
#include "string_comparison.h"

void BubbleSort(char** ptr, TextPr* ptr_text) {

    assert(ptr != NULL);
    assert(ptr_text != NULL);

    for (int i = 0; i < (*ptr_text).size_text - 1; i++) {
        for (int j = 0; j < (*ptr_text).size_text - 1; j++) {
            if (BackStrcmp(ptr[j], ptr[j + 1] ) == 1) {
                ChangeStrings(ptr + j, ptr + j + 1);
            }
        }
    }

}

int CompareStrcmp(const void* string1, const void* string2) {

    const char* str1 = * (char**)(string1);
    const char* str2 = * (char**)(string2);
    return Strcmp(str1,str2);
}

int CompareBackStrcmp(const void* string1, const void* string2) {

    const char* str1 = *(char**)(string1);
    const char* str2 = *(char**)(string2);
    return BackStrcmp(str1, str2);
}

int SortAndOutOnegin(TextPr* ptr_text, char** ptr, char* bufer) {

    const char* title1_onegin = "ONEGIN. REGUAL SORTING\n\n";
    const char* title2_onegin = "\n\n\n\n\nONEGIN. REVERSE SORT\n\n";
    const char* title_onegin  = "\n\n\n\n\nONEGIN. WITHOUT SORT\n\n";

    DirectSort(ptr_text, ptr);

    ReverseSort(ptr_text, ptr);

    WithoutSort(ptr_text, ptr, bufer);

    return 0;

}

void DirectSort(TextPr* ptr_text, char** ptr) {

    qsort(ptr, (*ptr_text).size_text, sizeof(char*), CompareStrcmp);

    FILE* file_out = fopen("OneginOut.txt", "w");
    if (file_out == NULL)
        return -1;
    fputs(title1_onegin, file_out);
    int index = 0;
    while (index < (*ptr_text).size_text) {
        fputs(*(ptr + index), file_out);
        fputc('\n', file_out);
        index++;
    }

}

void ReverseSort(TextPr* ptr_text, char** ptr) {

    qsort(ptr, (*ptr_text).size_text, sizeof(char*), CompareBackStrcmp);

    fputs(title2_onegin, file_out);
    index = 0;
    while (index < (*ptr_text).size_text) {
        fputs(*(ptr + index), file_out);
        fputc('\n', file_out);
        index++;
    }

}

void WithoutSort(TextPr* ptr_text, char** ptr, char* bufer) {

    fputs(title_onegin, file_out);

    index = 0;

    while (index < (*ptr_text).size_text) {
        fputs(bufer, file_out);
        fputc('\n', file_out);
        bufer += Strlen(bufer) + 1;
        index++;
    }

}
