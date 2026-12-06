#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <stdio.h>
#include <string.h>

using namespace std;

const int MAXLINE = 255; // максимальная длина строки по методичке

// 1. Функция формирования файла F1 (записываем 10 строк)
// 1. Функция формирования файла F1 (записываем 10 строк со случайными словами)
void create_file(const char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        cout << "Ошибка открытия файла " << filename << endl;
        return;
    }

    // Записываем 10 строк (часть из 1-2 слов, часть из 3 и более)
    fputs("яблоко груша\n", f);
    fputs("стол книга ручка тетрадь\n", f);
    fputs("окно\n", f);
    fputs("машина дерево дорога небо облако\n", f);
    fputs("кот собака\n", f);
    fputs("телефон клавиатура монитор мышка\n", f);
    fputs("лампа\n", f);
    fputs("чашка ложка тарелка вилка\n", f);
    fputs("дом улица город\n", f);
    fputs("рука нога\n", f);

    fclose(f);
}


// 2. Функция печати содержимого файла на экран
void print_file(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        cout << "Ошибка открытия файла " << filename << endl;
        return;
    }

    char buf[MAXLINE];
    cout << "--- Содержимое файла " << filename << " ---" << endl;
    while (fgets(buf, MAXLINE, f) != NULL) {
        cout << buf;
    }
    cout << "---------------------------------" << endl << endl;

    fclose(f);
}

// Вспомогательная функция: подсчет количества слов в строке
int count_words(const char* str) {
    int count = 0;
    int in_word = 0; // флаг: находимся ли мы сейчас внутри слова

    for (int i = 0; str[i] != '\0'; i++) {
        // Если символ не пробел, не табуляция и не перенос строки
        if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n' && str[i] != '\r') {
            if (in_word == 0) {
                in_word = 1;
                count++;
            }
        }
        else {
            in_word = 0;
        }
    }
    return count;
}

// 3. Функция копирования строк, в которых более 2 слов, из F1 в F2
void copy_lines(const char* file1, const char* file2) {
    FILE* in = fopen(file1, "r");
    FILE* out = fopen(file2, "w");

    if (in == NULL || out == NULL) {
        cout << "Ошибка при открытии файлов для копирования!" << endl;
        return;
    }

    char buf[MAXLINE];
    while (fgets(buf, MAXLINE, in) != NULL) {
        if (count_words(buf) > 2) {
            fputs(buf, out);
        }
    }

    fclose(in);
    fclose(out);
}

// Вспомогательная функция: проверка, является ли символ гласной буквой
bool is_vowel(char c) {
    char vowels[] = "AEIOUYaeiouyАЕЁИОУЫЭЮЯаеёиоуыэюя";
    for (int i = 0; vowels[i] != '\0'; i++) {
        if (c == vowels[i]) {
            return true;
        }
    }
    return false;
}

// 4. Функция поиска номера слова в файле F2 с максимальным числом гласных
void find_max_vowels_word(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        cout << "Ошибка открытия файла " << filename << endl;
        return;
    }

    char buf[MAXLINE];
    int word_num = 0;       // сквозной номер текущего слова в файле
    int best_word_num = 0;  // номер слова-рекордсмена
    int max_vowels = -1;    // максимальное количество гласных
    char best_word[MAXLINE] = ""; // само слово (для наглядности при выводе)

    while (fgets(buf, MAXLINE, f) != NULL) {
        int i = 0;
        while (buf[i] != '\0') {
            // Пропускаем разделители (пробелы, переносы строк)
            while (buf[i] == ' ' || buf[i] == '\t' || buf[i] == '\n' || buf[i] == '\r') {
                i++;
            }
            if (buf[i] == '\0') break;

            // Началось новое слово
            word_num++;
            int current_vowels = 0;
            char current_word[MAXLINE];
            int k = 0;

            // Читаем слово до следующего пробела или конца строки
            while (buf[i] != ' ' && buf[i] != '\t' && buf[i] != '\n' && buf[i] != '\r' && buf[i] != '\0') {
                if (is_vowel(buf[i])) {
                    current_vowels++;
                }
                current_word[k++] = buf[i];
                i++;
            }
            current_word[k] = '\0';

            // Если в этом слове гласных больше, чем в предыдущем лучшем
            if (current_vowels > max_vowels) {
                max_vowels = current_vowels;
                best_word_num = word_num;
                strcpy(best_word, current_word);
            }
        }
    }

    fclose(f);

    if (best_word_num > 0) {
        cout << "Номер слова с наибольшим количеством гласных в F2: " << best_word_num << endl;
        cout << "Это слово: \"" << best_word << "\" (гласных букв: " << max_vowels << ")" << endl;
    }
    else {
        cout << "В файле F2 нет слов." << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    const char* f1_name = "F1.txt";
    const char* f2_name = "F2.txt";

    // Шаг 1: Создаем F1 и печатаем его
    create_file(f1_name);
    print_file(f1_name);

    // Шаг 2: Копируем подходящие строки в F2 и печатаем F2
    copy_lines(f1_name, f2_name);
    print_file(f2_name);

    // Шаг 3: Выполняем поиск слова с макс. количеством гласных в F2
    find_max_vowels_word(f2_name);

    return 0;
}
