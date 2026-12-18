#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>

void task_1();
void task_2();
void task_3();

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    if (setlocale(LC_ALL, "Russian_Russia.1251") == NULL) {
        puts("Cannot set Russian locale.");
    }


    task_1();
    task_2();
    task_3();

    return 0;
}

void task_1()
{
    char name[200], greeting[250];
    wchar_t letters[50];
    int i, n;

    printf("\nЗадание 1\n");
    puts("Введите имя:");
    if (scanf("%49s", name) != 1)
        return;

    // 1.1
    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    strcat(greeting, "!");
    puts(greeting);

    // 1.2
    if (mbstowcs(letters, name, 50) == (size_t)-1)
        return;
    for (i = 0; letters[i] != L'\0'; i++)
        letters[i] = towupper(letters[i]);
    wcstombs(name, letters, sizeof(name));

    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    strcat(greeting, "!");
    puts(greeting);

    // 1.3
    n = (int)mbstowcs(NULL, greeting, 0);
    if (n > 40)
        puts("Приветствие уже длиннее 40 символов.");
    else {
        while (n < 40) {
            strcat(greeting, "!");
            n++;
        }
        puts(greeting);
    }
}

void task_2()
{
    char name[200];
    wchar_t letters[50];
    int c;

    printf("\nЗадание 2 (вариант 8)\n");
    puts("Введите имя:");
    if (scanf("%49s", name) != 1)
        return;

    // Убираем остаток строки перед fgets
    while ((c = getchar()) != '\n' && c != EOF) {
    }

    if (mbstowcs(letters, name, 50) == (size_t)-1)
        return;
    if (wcslen(letters) >= 3) {
        letters[3] = L'\0';
        wcstombs(name, letters, sizeof(name));
        strcat(name, "...");
    }
    printf("Привет, %s!\n", name);
}

void task_3()
{
    char s[202] = "";
    int i = 0, count = 0, j;

    printf("\nЗадание 3 (ДЗ, вариант 8)\n");
    puts("Введите строку:");
    fgets(s, sizeof(s) - 1, stdin);
    s[strcspn(s, "\r\n")] = '\0';

    while (s[i] != '\0' && count < 2) {
        // Проверяем, является ли символ концом слова
        if (s[i] != ' ' && s[i] != '\t' &&
            (s[i + 1] == ' ' || s[i + 1] == '\t' || s[i + 1] == '\0')) {
            count++;
        }
        i++;
    }

    if (count == 2) {
        for (j = (int)strlen(s); j >= i; j--)
            s[j + 1] = s[j];
        s[i] = '!';
    }

    puts(s);
}
