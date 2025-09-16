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
#include <stdlib.h> //для выделения динамической памяти

void Puts(const char* ptr); //вывод строки в консоль
long long int Strchr(const char* ptr, int ch); //выводит индекс первого вхождения элемента ch в строку
int Strlen(const char* ptr); //выводит длину строки (надо будет подкорректировать)
char* Strcpy(char* new_str, const char* ptr);  //копирование строки
char* Strncpy(char* new_str, const char* ptr, size_t num); //копирование n символов строки  (надо будет подредактировать)
char* Strcat(char* first_str, const char* second_str); //склеивание двух строк и возвращение указателя на первый символ
char* Strncat(char* first_str, const char* second_str, size_t num);
char* Fgets(char* ptr, int num, FILE* file);//считывает символы из входного потока
char* Getline(char* buff, int size_buff, FILE* file); //считывает строку из входного потока и сохраняет в буффер
char* Strdup(const char* str); //создаёт копию строки в динамической памяти и возвращает указатель на неё
long long int Strstr(const char* String, const char* SubString);//ищет подстроку SubString в String и возвращает индекс символа первого вхождения
int Atoi(const char* ptr);
long long int OptimizeStrstr(const char* String, const char* SubString);
int Strcmp(const char* first_string, const char* second_string);
int BackStrcmp(const char* first_string, const char* second_string);
char** ReadText(char** text);
void ChangeStrings(char** string1, char** string2);
char** BubbleSort(char** text, int sizeText);
int main(void) {

    char* text[5] = {0};
    char** ptr = ReadText((char**)text);
    if (ptr == NULL)
        return -1;
    char** ptr2 = BubbleSort(ptr, 5);
    for (int i = 0; i < 5; i++) {
        printf("%s", *(ptr2 + i));
    }
    return 0;
}

void Puts(const char* ptr) {

    while (*ptr != '\0') {
        putchar(*ptr);
        ptr++;
    }
    putchar('\n');
}

long long int Strchr(const char* ptr, int ch) {

    long long int num_symbol = 0;
    const char* ptr_start = ptr;

    while (*ptr != '\0') {
        if (*ptr == ch) {
            num_symbol = ptr - ptr_start;
            break;
        }
        ptr++;
    }
    return num_symbol;
}

int Strlen(const char* ptr) {

    int str_len = 0;
    while (*ptr != '\0') {
        str_len++;
        ptr++;
    }
    return str_len;
}

char* Strcpy(char* new_str, const char* ptr) {

    char* now_new_str = new_str;
    int index = 0;
    while (*(ptr + index) != '\0') {
        *(now_new_str + index) = *(ptr + index);
        index++;
    }
    *(now_new_str + index) = '\0';
    return new_str;
}

char* Strncpy(char* new_str, const char* ptr, size_t num) {

    char* now_new_str = new_str;
    int index = 0;
    while (*(ptr + index) != '\0') {
        if (num == 0)
            break;
        *(now_new_str + index) = *(ptr + index);
        index++;
        num--;
    }
    *(now_new_str + index) = '\0';
    return new_str;

}

char* Strcat(char* first_str, const char* second_str) {
       char* start_first_str = first_str;
       while (*first_str != '\0') {
            first_str++;
       }

       int index = 0;
       while (*(second_str + index) != '\0') {
            *(first_str + index) = *(second_str + index);
            index++;
       }
       *(first_str + index) = '\0';
       return start_first_str;
}

char* Strncat(char* first_str, const char* second_str, size_t num) {
       char* start_first_str = first_str;
       while (*first_str != '\0') {
            first_str++;
       }

       int index = 0;
       while (*(second_str + index) != '\0') {
            if (num == 0)
                break;
            *(first_str + index) = *(second_str + index);
            index++;
            num--;
       }
       *(first_str + index) = '\0';
       return start_first_str;

}

char* Fgets(char* ptr, int num, FILE* file) {

     if ((file == NULL) || (num == 0))
        return NULL;

     char* new_ptr = ptr;
     int c = fgetc(file);
     while ((c != EOF) && (c != '\0')) {
            if (num == 0)
                break;
            *ptr = c;
            num--;
            if (*ptr == '\n') {
                ptr++;
                break;
            }
            c = fgetc(file);
            ptr++;
     }
     *ptr = '\0';
     return new_ptr;

}


char* Strdup(const char* str) { //принимает указатель на строку, в которую будет происходить копирование
                                //выделяет под неё динамическую память, копирует туда строку
                                //и возвращает адрес выделенной дин памяти

    if (malloc((Strlen(str) + 1) * sizeof(char)) == NULL)
        return NULL;

    char* buff_copy = (char*) malloc((Strlen(str) + 1) * sizeof(char));
    char* start_buff_copy = buff_copy;
    int index = 0;
    while (*(str + index) != '\0') {
          *(buff_copy + index) = *(str + index);
          index++;
    }
    *(buff_copy + index)= '\0';
    return start_buff_copy;
}

char* Getline(char* buff ,int size_buff, FILE* file) {

    if (realloc(buff, (size_buff + 1) * sizeof(char)) == NULL)
        return NULL;

    buff = (char*) realloc(buff, (size_buff + 1) * sizeof(char));
    char* start_buff = buff;
    if ((file == NULL) || (size_buff == 0))
        return NULL;
    int c = fgetc(file);
    while ((c != EOF) && (c != '\0')) {
           if (size_buff == 0)
                break;
            *buff = c;
            size_buff--;
            c = fgetc(file);
            buff++;
    }

    *buff = '\0';
    return start_buff;

}

long long int Strstr(const char* String, const char* SubString) {

    int len_str = Strlen(SubString);

    if ((len_str) > (Strlen(String)))
        return -1;

    int number_of_matches = 0;
    const char* start_ptr = String;
    int index = 0;

    while (*(String + index) != '\0') {

         while (*(String + index) == *(SubString + index)) {
              number_of_matches++;
              index++;
         }
         if (number_of_matches == len_str)
            return String - start_ptr;
         number_of_matches = 0;
         String++;
         index = 0;
    }
    return -1;
}

int Atoi(const char* ptr) {

    int num = 0;
    bool have_minus = false;
    int index = 0;
    while (*(ptr + index) == ' ')
        index++;
    if (*(ptr + index) == '-') {
        have_minus = true;
        index++;
    }
    while (('0' <= *(ptr + index)) && (*(ptr + index) <= '9'))  {

        num = 10 * num + (*(ptr + index) - '0');
        index++;

    }
    if (have_minus)
        return (-num);
    return num;
}

long long int OptimizeStrstr(const char* String, const char* SubString) {

    const char* start_string = String;
    int count_symbols[26];

    for (int i = 0; i<26; i++) //заполняем массив -1
        count_symbols[i] = -1;

    int index = 0;
    while (*(SubString + index) != '\0') { //заполняем массив с индексами
        count_symbols[*(SubString + index) - 'a'] = index; //записываем индекс самого праваого вхождения элемента в подстроку
        index++;
    }
    int len_substring = Strlen(SubString) - 1;
    index = len_substring;
    while (*(String + index) != '\0') {

        while (*(String + index) == *(SubString + index))  {
            index--;
        }

        if (index == -1) // нашлась нужная подстрока
             return String - start_string;

        if (count_symbols[*(String + index) - 'a'] != -1) {
             String = String + (len_substring - count_symbols[*(String + index) - 'a']);//перемещаем указатель
                                  //так, чтобы одинаковые символы находились друг под другом
        } else {
            String = String + len_substring + 1; //перемещаем указатель так,
                         //чтобы он оказался сразу после несовпавшего символа
        }

        index = len_substring;

    }

    return -1; //в строке нет такой подстроки

}

int Strcmp(const char* first_string, const char* second_string) {

    int index = 0;
    while ((*(first_string + index) != '\0') && (*(second_string + index) != '\0')) {
        if (*(first_string + index) != *(second_string + index)) {
            if (*(first_string + index) > *(second_string + index))
                return 1;
            if (*(first_string + index) < *(second_string + index))
                return -1;
        }
        index++;
    }
    if (*(first_string + index) == '\0' && *(second_string + index) == '\0')
        return 0;
    else if (*(first_string + index) == '\0' && *(second_string + index) != '\0')
        return -1;
    else
        return 1;

}

int BackStrcmp(const char* first_string, const char* second_string) {  //возвращает 1 если первая строка больше второй

    int index_first = Strlen(first_string) - 1;
    int index_second = Strlen(second_string) - 1;
    while ((index_first != -1) && (index_second != -1)) {
        if (*(first_string + index_first) != *(second_string + index_second)) {
            if (*(first_string + index_first) > *(second_string + index_second))
                return 1;
            if (*(first_string + index_first) < *(second_string + index_second))
                return -1;
        }
        index_first--;
        index_second--;
    }
    if ((index_first == -1) && (index_second == -1))
        return 0;
    else if ((index_first != -1) && (index_second == -1))
        return 1;
    else
        return -1;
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

void ChangeStrings(char** string1, char** string2) {

    assert(string1 != NULL);
    assert(string2 != NULL);

    char* per = *string1;
    *string1 = *string2;
    *string2 = per;

}

char** BubbleSort(char** text, int sizeTekst) {

    assert(text != NULL);

    for (int i = 0; i < sizeTekst - 1; i++) {
        for (int j = 0; j < sizeTekst - 1; j++) {
            if (Strcmp(text[j], text[j+1]) == 1) {
                ChangeStrings(text + j, text + j + 1);
            }
        }
    }
    return text;

}



