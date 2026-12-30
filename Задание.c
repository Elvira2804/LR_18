#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SIDE_STARS 10
#define MAX_FLIGHTS 10


/* Структура для Задания 1 */
struct point {
    float x;
    float y;
    char name;
};
typedef struct point Point;

/* Структура для Задания 3 (Вариант 22: Рейс) */
struct Flight {
    char flight_no[20];     /* № Авиарейса */
    int dep_hour;           /* Час вылета */
    int dep_min;            /* Минута вылета */
    int arr_hour;           /* Час прилёта */
    int arr_min;            /* Минута прилёта */
    char destination[50];   /* Направление */
    char aircraft[30];      /* Марка самолёта */
    float distance;         /* Расстояние (км) */
};
typedef struct Flight Flight;

/* Прототипы для Задания 1 */
int put_point(Point z);
float dist(Point z, Point w);
Point middle_point(Point z, Point w);

/* Прототипы для Задания 2 (2.1, 2.2 п.10, 2.3) */
int format_month_roman(struct tm* t_info, char out_buf[]);
int make_border_line(char out_line[], char fill_ch);
int make_centered_row(char text[], char out_row[]);

/* Прототипы для Задания 3 (Вариант 22) */
int calc_flight_duration(Flight f);
int find_longest_flight(Flight list[], int count);


int main() {
    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    /* Переменные для Задания 1 */
    Point a, b, mid;
    float d;

    /* Переменные для Задания 2 */
    struct tm* mytime;
    time_t t;
    char time_msg[60];
    char date_msg[60];
    char top_bottom[SCREEN_WIDTH + 1];
    char empty_row[SCREEN_WIDTH + 1];
    char row_time[SCREEN_WIDTH + 1];
    char row_date[SCREEN_WIDTH + 1];

    /* Переменные для Задания 3 */
    Flight flights[MAX_FLIGHTS];
    int n, i, max_idx, max_dur;

    /* ЗАДАНИЕ 1 */
    printf(" ЗАДАНИЕ 1 \n");
    a.x = 1.0f;
    a.y = 2.0f;
    a.name = 'A';

    b.name = 'B';
    b.x = 5.0f;
    b.y = -3.0f;

    printf("Исходные точки:\n");
    put_point(a);
    printf("\n");
    put_point(b);
    printf("\n");

    d = dist(a, b);
    printf("Расстояние между %c и %c = %.2f\n\n", a.name, b.name, d);

    printf("Введите имя первой точки (символ) и координаты x, y: ");
    scanf(" %c %f %f", &a.name, &a.x, &a.y);

    printf("Введите имя второй точки (символ) и координаты x, y: ");
    scanf(" %c %f %f", &b.name, &b.x, &b.y);

    mid = middle_point(a, b);

    printf("Первая точка: ");
    put_point(a);
    printf("\nВторая точка: ");
    put_point(b);
    printf("\nСередина:     ");
    put_point(mid);
    printf("\n\n");

    /* ЗАДАНИЕ 2 */
    printf(" ЗАДАНИЕ 2 \n");
    t = time(NULL);
    mytime = localtime(&t);

    if (mytime != NULL) {
        sprintf(time_msg, "Московское время %02d:%02d:%02d",
            mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
        format_month_roman(mytime, date_msg);

        make_border_line(top_bottom, '*');
        make_centered_row("", empty_row);
        make_centered_row(time_msg, row_time);
        make_centered_row(date_msg, row_date);

        printf("%s\n", top_bottom);
        printf("%s\n", empty_row);
        printf("%s\n", row_time);
        printf("%s\n", row_date);
        printf("%s\n", empty_row);
        printf("%s\n\n", top_bottom);
    }
    else {
        printf("Ошибка получения системного времени.\n\n");
    }

    /* ЗАДАНИЕ 3 */
    printf(" ЗАДАНИЕ 3  (Вариант 22) \n");
    printf("Введите количество авиарейсов (от 5 до %d): ", MAX_FLIGHTS);
    scanf("%d", &n);

    if (n < 1 || n > MAX_FLIGHTS) {
        printf("Некорректное количество записей.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("\n--- Ввод данных для рейса %d ---\n", i + 1);

        printf("No Авиарейса (например, SU-1234): ");
        scanf("%19s", flights[i].flight_no);

        printf("Время вылета (часы и минуты через пробел): ");
        scanf("%d %d", &flights[i].dep_hour, &flights[i].dep_min);

        printf("Время прилета (часы и минуты через пробел): ");
        scanf("%d %d", &flights[i].arr_hour, &flights[i].arr_min);

        printf("Направление (одним словом или через _): ");
        scanf("%49s", flights[i].destination);

        printf("Марка самолета (например, Airbus_A320): ");
        scanf("%29s", flights[i].aircraft);

        printf("Расстояние (км): ");
        scanf("%f", &flights[i].distance);
    }

    printf("\n==================== СПИСОК АВИАРЕЙСОВ ====================\n");
    printf("| %-10s | %-6s | %-6s | %-15s | %-14s | %-8s |\n",
        "No Рейса", "Вылет", "Прилет", "Направление", "Самолет", "Дист.");
    printf("|------------|--------|--------|-----------------|----------------|----------|\n");

    for (i = 0; i < n; i++) {
        printf("| %-10s | %02d:%02d  | %02d:%02d  | %-15s | %-14s | %8.1f |\n",
            flights[i].flight_no,
            flights[i].dep_hour, flights[i].dep_min,
            flights[i].arr_hour, flights[i].arr_min,
            flights[i].destination,
            flights[i].aircraft,
            flights[i].distance);
    }

    max_idx = find_longest_flight(flights, n);
    max_dur = calc_flight_duration(flights[max_idx]);

    printf("\n=== АВИАРЕЙС С МАКСИМАЛЬНОЙ ДЛИТЕЛЬНОСТЬЮ ПОЛЕТА ===\n");
    printf("No Авиарейса:        %s\n", flights[max_idx].flight_no);
    printf("Направление:         %s\n", flights[max_idx].destination);
    printf("Марка самолета:      %s\n", flights[max_idx].aircraft);
    printf("Время вылета:        %02d:%02d\n", flights[max_idx].dep_hour, flights[max_idx].dep_min);
    printf("Время прилета:       %02d:%02d\n", flights[max_idx].arr_hour, flights[max_idx].arr_min);
    printf("Длительность полета: %d ч %02d мин (%d мин)\n", max_dur / 60, max_dur % 60, max_dur);
    printf("Расстояние:          %.1f км\n", flights[max_idx].distance);

    return 0;
}

/* Задание 1: отображение точки */
int put_point(Point z) {
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
    return 0;
}

/* Задание 1: декартово расстояние между двумя точками */
float dist(Point z, Point w) {
    float dx = w.x - z.x;
    float dy = w.y - z.y;
    return (float)sqrt(dx * dx + dy * dy);
}

/* Задание 1: середина отрезка между двумя точками */
Point middle_point(Point z, Point w) {
    Point res;
    res.x = (z.x + w.x) / 2.0f;
    res.y = (z.y + w.y) / 2.0f;
    res.name = 'M';
    return res;
}

/* Задание 2.2 (пункт 10): месяц римской цифрой и год */
int format_month_roman(struct tm* t_info, char out_buf[]) {
    char* months_roman[12] = {
        "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII"
    };

    return sprintf(out_buf, "Месяц и год: %s %d",
        months_roman[t_info->tm_mon], t_info->tm_year + 1900);
}

/* Задание 2.3: горизонтальная граница окна (80 символов) */
int make_border_line(char out_line[], char fill_ch) {
    int i;
    for (i = 0; i < SCREEN_WIDTH; i++) {
        out_line[i] = fill_ch;
    }
    out_line[SCREEN_WIDTH] = '\0';
    return SCREEN_WIDTH;
}

/* Задание 2.3: строка окна (80 символов) с рамкой по 10 '*' и текстом по центру */
int make_centered_row(char text[], char out_row[]) {
    int inner_width = SCREEN_WIDTH - 2 * SIDE_STARS;
    int text_len = (int)strlen(text);
    int left_pad, right_pad;
    int i, utf8_cyril_bytes = 0;

    for (i = 0; text[i] != '\0'; i++) {
        if ((unsigned char)text[i] >= 0x80) {
            utf8_cyril_bytes++;
        }
    }
    text_len -= utf8_cyril_bytes / 2;

    if (text_len > inner_width) {
        text_len = inner_width;
    }

    left_pad = (inner_width - text_len) / 2;
    right_pad = inner_width - text_len - left_pad;

    return sprintf(out_row, "**********%*s%s%*s**********",
        left_pad, "", text, right_pad, "");
}

/* Задание 3: длительность полёта в минутах */
int calc_flight_duration(Flight f) {
    int dep_total = f.dep_hour * 60 + f.dep_min;
    int arr_total = f.arr_hour * 60 + f.arr_min;

    if (arr_total < dep_total) {
        arr_total += 24 * 60;
    }

    return arr_total - dep_total;
}

/* Задание 3: поиск индекса рейса с максимальной длительностью */
int find_longest_flight(Flight list[], int count) {
    int i;
    int best_idx = 0;
    int best_dur = calc_flight_duration(list[0]);
    int cur_dur;

    for (i = 1; i < count; i++) {
        cur_dur = calc_flight_duration(list[i]);
        if (cur_dur > best_dur) {
            best_dur = cur_dur;
            best_idx = i;
        }
    }

    return best_idx;
}
