//#include <TXLib.h>
#include <stdio.h>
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
char* Getline(int size_buff, FILE* file); //считывает строку из входного потока и сохраняет в буффер
char* Strdup(const char* str);

int main(void) {
    FILE* file = fopen("stroka.txt","r");
    printf("%s", Getline(15,file));
    char *src = "My string. \n"; // Строка которую будем дублировать
    printf("%d %d", strlen(src), Strlen(src)) ;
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
    while (*ptr != '\0') {
        *now_new_str = *ptr;
        ptr++;
        now_new_str++;
    }
    *now_new_str = '\0';
    return new_str;
}

char* Strncpy(char* new_str, const char* ptr, size_t num) {

    char* now_new_str = new_str;
    while (*ptr != '\0') {
        if (num == 0)
            break;
        *now_new_str = *ptr;
        ptr++;
        now_new_str++;
        num--;
    }
    if (num != 0)
        *now_new_str = '\0';
    return new_str;

}

char* Strcat(char* first_str, const char* second_str) {
       while (*first_str != '\0') {
            first_str++;
       }

       while (*second_str != '\0') {
            *first_str = *second_str;
            first_str++;
            second_str++;
       }
       *first_str = '\0';
       return first_str;
}

char* Strncat(char* first_str, const char* second_str, size_t num) {
       while (*first_str != '\0') {
            first_str++;
       }

       while (*second_str != '\0') {
            if (num == 0)
                break;
            *first_str = *second_str;
            first_str++;
            second_str++;
            num--;
       }
       *first_str = '\0';
       return first_str;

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


char* Strdup(const char* str) {

    char* buff_copy = (char*) malloc((Strlen(str) + 1) * sizeof(char));
    char* start_buff_copy = buff_copy;
    while (*str != '\0') {
          *buff_copy = *str;
          str++;
          buff_copy++;
    }
    *buff_copy = '\0';
    return start_buff_copy;
}

char* Getline(int size_buff, FILE* file) {

    char* buff = (char*) malloc((size_buff + 1) * sizeof(char));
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

