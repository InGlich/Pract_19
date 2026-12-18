#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    char surname[50], name[50], patronymic[50];
    int sex;
    char position[50];
    Date birth;
} Employee;

void task1(void);
void task2(void);
void task3(void);

int main(void) {
    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");

    task1();
    task2();
    task3();

    return 0;
}

void task1(void) {
    FILE* f;
    int choice;

    printf("\nЗадание 1\n");
    printf("1 - создать файл, 2 - добавить число: ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2))
        return;

    f = fopen("number.txt", choice == 1 ? "w" : "a");
    if (f == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }

    if (choice == 1)
        fprintf(f, "%d\n", 7);
    else
        fprintf(f, "%.2f\n", 12.56);

    fclose(f);
    printf("Число записано в number.txt\n");
}

void task2(void) {
    FILE* f;
    double a, b, h, x, y;
    int choice;

    printf("\nЗадание 2\n");
    printf("y = 1.8*x*x - sin(10*x)\n");
    printf("Введите начало, конец и шаг (через точку): ");
    if (scanf("%lf %lf %lf", &a, &b, &h) != 3)
        return;
    if (!isfinite(a) || !isfinite(b) || !isfinite(h) ||
        a > b || h <= 0 || a + h == a || b + h == b) {
        printf("Неверный интервал или шаг\n");
        return;
    }

    printf("1 - запись, 2 - дозапись: ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2))
        return;

    f = fopen("temp.txt", choice == 1 ? "w" : "a");
    if (f == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }

    fprintf(f, "%10s %12s\n", "x", "f(x)");
    for (x = a; x <= b + h * 1e-9; x += h) {
        y = 1.8 * x * x - sin(10 * x);
        fprintf(f, "%10.4f %12.4f\n", x, y);
    }

    fclose(f);
    printf("Таблица записана в temp.txt\n");
}

void task3(void) {
    FILE* f;
    Employee e;

    printf("\nЗадание 3. Вариант 27\n");
    printf("Введите фамилию, имя, отчество, пол (1 - муж., 2 - жен.),\n");
    printf("должность (одно слово) и дату рождения (день месяц год):\n");
    if (scanf("%49s %49s %49s %d %49s %d %d %d",
        e.surname, e.name, e.patronymic, &e.sex, e.position,
        &e.birth.day, &e.birth.month, &e.birth.year) != 8)
        return;

    f = fopen("employee.txt", "a");
    if (f == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }

    fprintf(f, "%s %s %s %d %s %d %d %d\n",
        e.surname, e.name, e.patronymic, e.sex, e.position,
        e.birth.day, e.birth.month, e.birth.year);

    fclose(f);
    printf("Данные записаны в employee.txt\n");
}
