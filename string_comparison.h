#ifndef ONEGIN_STRING_COMPARISON
#define ONEGIN_STRING_COMPARISON

#include "string_function.h"

int Strcmp(const char* first_string, const char* second_string);

int BackStrcmp(const char* first_string, const char* second_string);

bool CorrectSymb(const char* str, int index); //проверяет, является ли символ буквой

bool EqualSymb(const char* string1, const char* string2, int index_first, int index_second);//проверяет равенство тек символов, с учётом прописных букв

#endif
