#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <ctype.h>

#define MAXPATH 120
#define MAXLINE 256

double sredfile(const char *fname, int *cnt);
int newfname(const char *src, const char *suf, char *dst);
int preobrzad2(const char *finname, const char *foutname);
int zamenapunk(const char *finname, const char *foutname);

int main()
{
    int choice, cnt;
    double avg;
    char fname[MAXPATH];
    char outname[MAXPATH];

    setlocale(LC_ALL, ".UTF8");

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА (ЧТЕНИЕ ИЗ ФАЙЛА) =====\n");
        printf("1 - Задание 1 (Среднее арифметическое целых чисел из файла)\n");
        printf("2 - Задание 2, вар.3 (Положительные числа уменьшить в 4 раза)\n");
        printf("3 - Задание 3 / ДЗ (winter.txt: заменить знаки препинания пробелами)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка ввода. Программа завершена.\n");
            return 0;
        }

        switch (choice)
        {
            case 1:
                printf("\nУкажите имя файла для чтения: ");
                if (scanf("%99s", fname) != 1)
                {
                    printf("Ошибка ввода имени файла.\n");
                    break;
                }

                avg = sredfile(fname, &cnt);
                if (cnt == -1)
                {
                    printf("Ошибка открытия файла %s\n", fname);
                }
                else if (cnt == 0)
                {
                    printf("В файле %s не найдено целых чисел\n", fname);
                }
                else
                {
                    printf("Считано чисел: %d, среднее арифметическое: %.4lf\n", cnt, avg);
                }
                break;

            case 2:
                printf("\nУкажите имя файла с числами: ");
                if (scanf("%99s", fname) != 1)
                {
                    printf("Ошибка ввода имени файла.\n");
                    break;
                }

                newfname(fname, "div4", outname);
                if (preobrzad2(fname, outname) == 0)
                {
                    printf("Ошибка открытия файла %s или %s\n", fname, outname);
                }
                else
                {
                    printf("Результат записан в файл %s\n", outname);
                }
                break;

            case 3:
                printf("\nУкажите имя нового файла для сохранения результата: ");
                if (scanf("%99s", outname) != 1)
                {
                    printf("Ошибка ввода имени файла.\n");
                    break;
                }
                if (strcmp(outname, "winter.txt") == 0)
                {
                    printf("Ошибка: имя нового файла не должно совпадать с winter.txt\n");
                    break;
                }

                if (zamenapunk("winter.txt", outname) == 0)
                {
                    printf("Ошибка открытия файла winter.txt или %s\n", outname);
                }
                else
                {
                    printf("Преобразованный текст записан в файл %s\n", outname);
                }
                break;

            case 0:
                printf("Завершение работы.\n");
                break;

            default:
                printf("Ошибка: неверный пункт меню.\n");
                break;
        }
    } while (choice != 0);
    return 0;
}

double sredfile(const char *fname, int *cnt)
{
    FILE *in;
    int a, n;
    long sum;

    if ((in = fopen(fname, "rt")) == NULL)
    {
        *cnt = -1;
        return 0.0;
    }
    sum = 0;
    n = 0;
    while (fscanf(in, "%d", &a) == 1)
    {
        sum += a;
        n++;
    }
    fclose(in);
    *cnt = n;
    return (n > 0) ? ((double)sum / n) : 0.0;
}

int newfname(const char *src, const char *suf, char *dst)
{
    const char *dot;

    dot = strrchr(src, '.');
    if (dot != NULL)
    {
        sprintf(dst, "%.*s%s%s", (int)(dot - src), src, suf, dot);
    }
    else
    {
        sprintf(dst, "%s%s", src, suf);
    }
    return 0;
}

int preobrzad2(const char *finname, const char *foutname)
{
    FILE *in, *out;
    double x;

    if ((in = fopen(finname, "rt")) == NULL)
    {
        return 0;
    }
    if ((out = fopen(foutname, "wt")) == NULL)
    {
        fclose(in);
        return 0;
    }
    while (fscanf(in, "%lf", &x) == 1)
    {
        if (x > 0.0)
        {
            x = x / 4.0;
        }
        fprintf(out, "%.4lf\n", x);
    }
    fclose(in);
    fclose(out);
    return 1;
}

int zamenapunk(const char *finname, const char *foutname)
{
    FILE *in, *out;
    char buf[MAXLINE];
    int i;

    if ((in = fopen(finname, "rt")) == NULL)
    {
        return 0;
    }
    if ((out = fopen(foutname, "wt")) == NULL)
    {
        fclose(in);
        return 0;
    }
    while (fgets(buf, MAXLINE, in) != NULL)
    {
        for (i = 0; buf[i] != '\0'; i++)
        {
            if (ispunct((unsigned char)buf[i]))
            {
                buf[i] = ' ';
            }
        }
        fputs(buf, out);
    }
    fclose(in);
    fclose(out);
    return 1;
}