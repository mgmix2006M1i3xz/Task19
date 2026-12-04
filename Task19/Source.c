#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// ==========================================
// СТРУКТУРА ИЗ ЗАДАНИЯ 3 ЛАБ. 18 (ВАРИАНТ 16)
// ==========================================
typedef struct {
    char surname[50];      // Фамилия работника (без пробелов, напр. Иванов_И.И.)
    char position[50];     // Должность (без пробелов, напр. Инженер)
    int sign_day;          // Дата подписания (день)
    int sign_month;        // Дата подписания (месяц)
    int sign_year;         // Дата подписания (год)
    int duration_days;     // Срок действия контракта (в днях)
    double salary;         // Оклад
} Worker;

// ==========================================
// ЗАДАНИЕ 1. ЗАПИСЬ И ДОЗАПИСЬ В number.txt
// ==========================================
void task1() {
    printf("=== ЗАДАНИЕ 1 ===\n");
    char fname[20] = "number.txt";
    FILE* out;

    // 1.А: Создание нового файла ("wt") и запись цифры 5
    puts("Создание файла number.txt и запись числа 5...");
    if ((out = fopen(fname, "wt")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return;
    }
    fprintf(out, "%d\n", 5); // \n добавлен по пункту В (запись с новой строки)
    fclose(out);

    // 1.Б и 1.В: Дозапись ("at") числа 12.56 с новой строки
    puts("Дозапись числа 12.56 в файл number.txt с новой строки...");
    if ((out = fopen(fname, "at")) == NULL) {
        printf("Ошибка открытия файла для дозаписи\n");
        return;
    }
    fprintf(out, "%.2f\n", 12.56);
    fclose(out);

    printf("Файл %s успешно сформирован!\n\n", fname);
}

// ==========================================
// ЗАДАНИЕ 2. ТАБУЛИРОВАНИЕ ФУНКЦИИ В temp.txt
// Вариант 3 (фото 6): y = 1.8 * x^2 - sin(10 * x), интервал [0.2; 2.2]
// ==========================================
double calc_func(double x) {
    return 1.8 * x * x - sin(10.0 * x);
}

void task2() {
    printf("=== ЗАДАНИЕ 2 ===\n");
    printf("Вычисляемая функция (Вариант 3): y = 1.8 * x^2 - sin(10 * x)\n");
    printf("Рекомендуемый интервал по варианту: [0.2; 2.2]\n");

    double a, b, step;
    printf("Введите начало интервала (a): ");
    scanf("%lf", &a);
    printf("Введите конец интервала (b): ");
    scanf("%lf", &b);
    printf("Введите шаг табуляции (h): ");
    scanf("%lf", &step);

    if (step <= 0 || a > b) {
        printf("Некорректный интервал или шаг!\n\n");
        return;
    }

    int choice;
    printf("Выберите режим записи в temp.txt:\n");
    printf("1 - запись в новый файл (перезапись)\n");
    printf("2 - дозапись в существующий файл\n");
    printf("Ваш выбор: ");
    scanf("%d", &choice);

    const char* mode = (choice == 2) ? "at" : "wt";
    FILE* out = fopen("temp.txt", mode);
    if (out == NULL) {
        printf("Ошибка открытия файла temp.txt!\n\n");
        return;
    }

    fprintf(out, "----------------------\n");
    fprintf(out, "|   x    |   f(x)    |\n");
    fprintf(out, "----------------------\n");

    printf("\n----------------------\n");
    printf("|   x    |   f(x)    |\n");
    printf("----------------------\n");

    for (double x = a; x <= b + 1e-9; x += step) {
        double y = calc_func(x);
        fprintf(out, "| %6.2f | %9.4f |\n", x, y);
        printf("| %6.2f | %9.4f |\n", x, y);
    }

    fprintf(out, "----------------------\n\n");
    printf("----------------------\n");

    fclose(out);
    printf("Таблица успешно сохранена в temp.txt!\n\n");
}

// ==========================================
// ЗАДАНИЕ 3. ЗАПИСЬ ПОЛЕЙ СТРУКТУРЫ В ФАЙЛ
// ==========================================
int writefile(const char* fname, Worker* workers, int size) {
    FILE* out;
    if ((out = fopen(fname, "wt")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    for (int i = 0; i < size; i++) {
        // Форматируем без пробелов внутри строковых полей (согласно правилу на фото 4)
        fprintf(out, "Фамилия:%s ; Должность:%s ; Дата:%02d.%02d.%04d ; Срок:%d ; Оклад:%.2f\n",
            workers[i].surname,
            workers[i].position,
            workers[i].sign_day,
            workers[i].sign_month,
            workers[i].sign_year,
            workers[i].duration_days,
            workers[i].salary);
    }

    fclose(out);
    return 1;
}

void task3() {
    printf("=== ЗАДАНИЕ 3 (Запись структуры из Лаб. 18 в файл) ===\n");
    Worker w;

    printf("Введите фамилию работника (без пробелов, напр. Петров): ");
    scanf("%49s", w.surname);

    printf("Введите должность (без пробелов, напр. Программист): ");
    scanf("%49s", w.position);

    printf("Введите дату подписания контракта (ДД ММ ГГГГ через пробел): ");
    scanf("%d %d %d", &w.sign_day, &w.sign_month, &w.sign_year);

    printf("Введите срок действия контракта (в днях): ");
    scanf("%d", &w.duration_days);

    printf("Введите оклад: ");
    scanf("%lf", &w.salary);

    if (writefile("workers.txt", &w, 1)) {
        printf("Данные работника успешно записаны в файл workers.txt!\n");
    }
}

// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ
// ==========================================
int main() {
    task1();
    task2();
    task3();
    return 0;
}
