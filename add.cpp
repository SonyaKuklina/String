#include <stdio.h>
#include "struct_text.h"
#include <cassert>
#include <string.h>
#include "string_function.h"
#include "add.h"

void ChangeStrings(char** string1, char** string2) {

    assert(string1 != NULL);
    assert(string2 != NULL);

    char* per = *string1;
    *string1 = *string2;
    *string2 = per;

}


long int SizeOfFile(void) {

    FILE* file_open = fopen("Onegin.txt", "rb");


    fseek(file_open, 0, SEEK_END);
    long int size_of_file = ftell(file_open);
    rewind(file_open);
    fclose(file_open);
    return size_of_file;

}

long int CountNewStr(char* bufer) {

    long int count_str = 0;
    long long int c = Strchr(bufer,'\n');
    char* start_bufer = bufer;
    //printf("%lld ", c);
    while (c != 0) {
        count_str++;
        *(start_bufer + c) = '\0';
        start_bufer += c + 1;
        c = Strchr(start_bufer,'\n');
        //printf("%lld ", c);
    }
    return count_str;

}

void FillText(char* bufer, TextPr* ptr_text, char** ptr, long int size_f) {

     long int text_index = 1;
     *ptr = bufer;
     for (int index = 1; index < size_f - 1; index++) {
         if (*(bufer + index) == '\0') {
              *(ptr + text_index) = (bufer + index + 1);
              text_index++;
         }
     }
     (*ptr_text).size_text = text_index;
}

char** ReadText(char** text) {

    assert(text != NULL);

    FILE* file = fopen("Onegin.txt", "r");
    if (file == NULL) {
        perror("ERROR");
        return NULL;
    }
    char str[10];
    int index = 0;
    while (feof(file) == 0) {
        if (Fgets(str, 6, file) != NULL)
            text[index++] = Strdup(str);
        else
            return NULL;
    }
    return text;

}
