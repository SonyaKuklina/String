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

    FILE* file_open = fopen("test.txt", "rb");


    fseek(file_open, 0, SEEK_END);
    long int size_of_file = ftell(file_open);
    rewind(file_open);
    fclose(file_open);
    return size_of_file;

}

long int CountNewStr(char* bufer) {

    assert(bufer != NULL);

    long int count_str = 0;
    long long int c = Strchr(bufer,'\n');
    char* start_bufer = bufer;
    while (c != 0) {
        count_str++;
        *(start_bufer + c) = '\0';
        start_bufer += c + 1;
        c = Strchr(start_bufer,'\n');
    }
    return count_str;

}

void FillText(char* bufer, TextPr* text_ptr, Sizes* size_par) {

    assert(text_ptr != NULL);
    assert(size_par != NULL);
    assert(bufer != NULL);

     long int start_string = 0;
     TextPr* text_ptr_start = text_ptr;
     for (int index = 0; index < (size_par -> size_f) - 1; index++) {
         if (*(bufer + index) == '\0') {
              (text_ptr_start -> len_str) = index - start_string;
              (text_ptr_start -> text) = (bufer + index) - (text_ptr_start -> len_str);
              text_ptr_start++;
              start_string = index + 1;
         }
     }
     for (int i = 0; i < (size_par -> size_text); i++)
        printf("%d ", (text_ptr + i) -> len_str);
     printf("\n");
     printf("%d\n", size_par -> size_text);
     //printf("%s\n", bufer + 16);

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

char* CorrectReadAndSizeFile(Sizes* size_par) {

    assert(size_par != NULL);

    (size_par -> size_f) = SizeOfFile(); //количество элементов в файле

    if ( (size_par -> size_f) == -1 )
        return NULL;

    FILE* file_in = fopen("test.txt", "r");

    if ( file_in == NULL )
        return NULL;

    char* bufer = (char*) malloc(sizeof(char) * ((size_par -> size_f) + 1));//для нулевого символа

    if ( bufer == NULL )
        return NULL;

    (size_par -> size_read) = fread(bufer, sizeof(char), size_par -> size_f, file_in); //количество считанных символов
    (size_par -> size_f) = (size_par -> size_read);
    printf("%ld %ld\n", size_par -> size_f, size_par -> size_read);
    *(bufer + (size_par -> size_read)) = '\0';

    if ((size_par -> size_read) != (size_par -> size_f))
        return NULL;//неудачное выделение памяти

    (size_par -> size_text) = CountNewStr(bufer);

    //printf("%ld %ld %ld", (size_par -> size_read), (size_par -> size_f), (size_par -> size_text));

    return bufer;

}
