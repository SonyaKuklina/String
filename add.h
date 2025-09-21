#ifndef ONEGIN_ADD
#define ONEGIN_ADD

#include "string_function.h"
#include "struct_text.h"

char** ReadText(char** text);

void ChangeStrings(char** string1, char** string2);

long int SizeOfFile(void); //пределяет размер файла в байтах (для последующего создания буфера)

long int CountNewStr(char* bufer); //считает количество строк в файле (чтобы создать массив указателей)

void FillText(char* bufer, TextPr* text_ptr, Sizes* size_par); //заполняем массив text указателями

char* CorrectReadAndSizeFile(Sizes* size_par);

#endif
