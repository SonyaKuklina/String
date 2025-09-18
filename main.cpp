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
#define SIZE_ARR_N 100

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
int Strcmp(char* first_string, char* second_string);
int BackStrcmp(char* first_string, char* second_string);
char** ReadText(char** text);
void ChangeStrings(char** string1, char** string2);

struct TextPr {
        char* text;
        long int size_text;
    };

void BubbleSort(char** ptr, TextPr* ptr_text);
long int SizeOfFile(void); //пределяет размер файла в байтах (для последующего создания буфера)
long int CountNewStr(char* bufer, long int size_f); //считает количество строк в файле (чтобы создать массив указателей)
void FillText(char* bufer, TextPr* ptr_text, char** ptr, long int size_f); //заполняем массив text указателями
bool CorrectSymb(char* str, int index); //проверяет, является ли символ буквой
bool EqualSymb(char* string1, char* string2, int index_first, int index_second);//проверяет равенство тек символов, с учётом прописных букв


int main(void) {


    TextPr text_pr;
    TextPr *ptr_text = &text_pr;//указатель на переменную типа структуры
    char** ptr = &text_pr.text;
    long int size_f = SizeOfFile(); //количество элементов в файле
    if ( size_f == -1 )
        return -1;
    printf("%ld\n", size_f);
    FILE* file_in = fopen("test.txt", "r");
    char* bufer = (char*) malloc(sizeof(char) * (size_f + 1));//для нулевого символа

    if (bufer == NULL)
        return -1;
    size_t size_read = fread(bufer, sizeof(char), size_f, file_in); //количество считанных символов
    printf("%zu\n", size_read);
    *(bufer + size_read) = '\0';
    //if (size_read != size_f)
        //return -1;//неудачное выделение памяти
    size_f = (long int)size_read;//кол-во строк
    (*ptr_text).size_text = CountNewStr(bufer, size_f); //получаем доступ к элементу структуры
    printf("%ld\n", (*ptr_text).size_text );
    ptr = (char**) calloc(text_pr.size_text, sizeof(char*) );//создаём массив указателей нужного размера
    FillText(bufer, ptr_text, ptr, size_f);//заполнили массив text и записали его длину
    printf("%ld", text_pr.size_text);
    BubbleSort(ptr, ptr_text);

    FILE* file_out = fopen("OneginOut.txt", "w");
    if (file_out == NULL)
        return -1;
    int index = 0;
    while (index < (*ptr_text).size_text) {
        fputs(*ptr, file_out);
        fputc('\n', file_out);
        index++;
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

int Strcmp(char* first_string, char* second_string) {

    int index1 = 0, index2 = 0;

    while (!CorrectSymb(first_string, index1))
        index1++;

    while (!CorrectSymb(second_string, index2))
        index2++;

    while ((*(first_string + index1) != '\0') && (*(second_string + index2) != '\0')) {

        if (*(first_string + index1) != *(second_string + index2)) {

            if (!(EqualSymb(first_string, second_string, index1, index2))) {
                if (*(first_string + index1) > *(second_string + index2))
                    return 1;
                if (*(first_string + index1) < *(second_string + index2))
                    return -1;
            }

        }
        index1++;
        index2++;

    }

    if (*(first_string + index1) == '\0' && *(second_string + index2) == '\0')
        return 0;
    else if (*(first_string + index1) == '\0' && *(second_string + index2) != '\0')
        return -1;
    else
        return 1;

}

int BackStrcmp(char* first_string, char* second_string) {  //возвращает 1 если первая строка больше второй

    int index1 = Strlen(first_string) - 1;
    int index2 = Strlen(second_string) - 1;

    while (!CorrectSymb(first_string, index1))
        index1--;

    while (!CorrectSymb(second_string, index2))
        index2--;

    while ((index1 != -1) && (index2 != -1)) {

        if (*(first_string + index1) != *(second_string + index2)) {

            if (!(EqualSymb(first_string, second_string, index1, index2))) {
                if (*(first_string + index1) > *(second_string + index2))
                    return 1;
                if (*(first_string + index1) < *(second_string + index2))
                    return -1;
            }

        }
        index1--;
        index2--;
    }
    if ((index1 == -1) && (index2 == -1))
        return 0;
    else if ((index1 != -1) && (index2 == -1))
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

void BubbleSort(char** ptr, TextPr* ptr_text) {

    assert(ptr != NULL);

    for (int i = 0; i < (*ptr_text).size_text - 1; i++) {
        for (int j = 0; j < (*ptr_text).size_text - 1; j++) {
            if (Strcmp(ptr[j], ptr[j + 1] ) == 1) {
                ChangeStrings(ptr + j, ptr + j + 1);
            }
        }
    }
    for (int i = 0; i < (*ptr_text).size_text; i++)
        printf("%p ", *(ptr + i));
     printf("\n");

}

long int SizeOfFile(void) {

    //FILE* file_open = fopen("test.txt", "rb")


    /*fseek(file_open, 0, SEEK_END);
    long int size_of_file = ftell(file_open);
    rewind(file_open);
    fclose(file_open);
    return size_of_file;*/
    struct stat file_inf;
    const char* file_name = "test.txt";
    if (stat(file_name, &file_inf) == -1)
        return -1;
    return ((long int) file_inf.st_size);



}

long int CountNewStr(char* bufer, long int size_f) { //находим первое вхождение '\n' и заменяем на '\0'

    long int count_str = 0;
    long long int c = Strchr(bufer,'\n');
    printf("%lld ", c);
    int index = 0;
    while (c != 0) {
        count_str++;
        *(bufer + c) = '\0';
        c = Strchr(bufer + c + 1,'\n');
        printf("%lld ", c);
    }
    printf("%ld\n", count_str);
    return count_str;
    /*long int count_str = 1, index = 0;
    while ( (index + 1) != (size_f - 1) ) {

        if (bufer[index] == '\n') {
            count_str++;
        }
        index++;
    }
    return count_str; */

}

void FillText(char* bufer, TextPr* ptr_text, char** ptr, long int size_f) {

     long int text_index = 1;
     *ptr = bufer;//первый элемент массива text
     for (int index = 1; index < size_f - 1; index++) {
         if (*(bufer + index) == '\0') {
              *(ptr + text_index) = (bufer + index + 1);
              text_index++;
         }
     }
     (*ptr_text).size_text = text_index;
     //printf("%ld", text_index);
     for (int i = 0; i < text_index; i++)
        printf("%p ", *(ptr + i));
     printf("\n");
}

bool CorrectSymb(char* str, int index) { //проверяет, является ли текущий символ буквой или нет

    if (isalpha(*(str + index)) == 0)
        return false;
    return true;
}

bool EqualSymb(char* string1, char* string2, int index_first, int index_second) {

    char* string1_copy = string1;
    char* string2_copy = string2;
    if (tolower(*(string1_copy + index_first)) == tolower(*(string2_copy + index_second)))
        return true;
    else
        return false;
}




