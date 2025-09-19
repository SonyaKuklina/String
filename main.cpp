//#include <TXLib.h>
#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#include <math.h>
#include <ctype.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <stdlib.h> //для выделения динамической памяти
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "string_function.h"
#include "string_comparison.h"
#include "add.h"
#include "sort_string.h"
#include "struct_text.h"

int main(void) {

    TextPr text_pr;
    TextPr *ptr_text = &text_pr;
    char** ptr = &text_pr.text;
    long int size_f = SizeOfFile(); //количество элементов в файле
    if ( size_f == -1 )
        return -1;
    FILE* file_in = fopen("Onegin.txt", "rb");
    char* bufer = (char*) malloc(sizeof(char) * (size_f + 1));//для нулевого символа

    if (bufer == NULL)
        return -1;
    size_t size_read = fread(bufer, sizeof(char), size_f, file_in); //количество считанных символов
    *(bufer + size_read) = '\0';

    if (size_read != size_f)
        return -1;//неудачное выделение памяти

    (*ptr_text).size_text = CountNewStr(bufer);
    ptr = (char**) calloc(text_pr.size_text, sizeof(char*) );//создаём массив указателей нужного размера
    FillText(bufer, ptr_text, ptr, size_f);//заполнили массив text и записали его длину

    if (SortAndOutOnegin(ptr_text, ptr, bufer) == -1)
        return -1;
    return 0;
}





