#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define NOMINMAX
#include <windows.h>
#include <time.h>
#include <math.h>
#include <string.h>

typedef struct {
    char name;
    float x, y;
} Point;

void put_point(Point p)
{
    printf("%c (%g, %g) ", p.name, p.x, p.y);
}

float dist(Point a, Point b)
{
    return hypotf(a.x-b.x, a.y-b.y);
}

Point middle(Point a, Point b)
{
    Point c = {'M', (a.x+b.x)/2, (a.y+b.y)/2};
    return c;
}

int quarter(Point p)
{
    if (!p.x || !p.y) return 0;
    if (p.y > 0) return p.x > 0 ? 1 : 2;
    return p.x < 0 ? 3 : 4;
}

int days(int m, int y);

void line(const char *s)
{
    int n = 0;
    for (int i = 0; s[i]; i++)
        if ((s[i] & 192) != 128) n++;
    int left = (80-n)/2;
    for (int i = 0; i < left; i++) putchar('*');
    printf("%s", s);
    for (int i = left+n; i < 80; i++) putchar('*');
    puts("");
}

void clock_box(struct tm t)
{
    const char *week[] = {"воскресенье","понедельник","вторник","среда","четверг","пятница","суббота"};
    const char *month[] = {"января","февраля","марта","апреля","мая","июня",
        "июля","августа","сентября","октября","ноября","декабря"};
    const char *roman[] = {"I","II","III","IV","V","VI","VII","VIII","IX","X","XI","XII"};
    const char *season[] = {"зима","весна","лето","осень"};
    const char *part[] = {"зимы","весны","лета","осени"};
    int y = t.tm_year+1900, m = t.tm_mon+1, d = t.tm_mday;
    int now = 3600*t.tm_hour + 60*t.tm_min + t.tm_sec;
    int hours = ((7-t.tm_wday)*86400-now)/3600;
    int left = days(m,y)-d;
    int q = m%12/3, day = d;
    if (m <= 2) day += 31;
    for (int j = q ? q*3 : 1; j < m && m != 12; j++) day += days(j,y);
    int h1, m1, h2, m2;
    printf("Начало первой пары и конец текущей (чч:мм чч:мм): ");
    if (scanf("%d:%d%d:%d",&h1,&m1,&h2,&m2) != 4 ||
        h1 < 0 || h1 > 23 || h2 < 0 || h2 > 23 ||
        m1 < 0 || m1 > 59 || m2 < 0 || m2 > 59) {
        puts("Неверное время");
        return;
    }
    int passed = now/60-h1*60-m1;
    int remain = h2*3600+m2*60-now;
    char s[200];
    line("");
    sprintf(s," %02d:%02d:%02d   %s   %02d.%02d.%04d ",t.tm_hour,t.tm_min,t.tm_sec,week[t.tm_wday],d,m,y);
    line(s);
    sprintf(s," %d %s, %s %d, %s %02d ",d,month[m-1],roman[m-1],y,season[q],y%100);
    line(s);
    sprintf(s," Сегодня %d-й день %d года, %d-й день %s ",t.tm_yday+1,y,day,part[q]);
    line(s);
    sprintf(s," До следующего воскресенья %d дн. %d ч. ",hours/24,hours%24);
    line(s);
    if (passed >= 0) sprintf(s," С начала первой пары прошло %d ч. %d мин. ",passed/60,passed%60);
    else strcpy(s," Первая пара ещё не началась ");
    line(s);
    if (remain > 0) sprintf(s," До конца пары %d мин. %d сек. ",remain/60,remain%60);
    else strcpy(s," Пара закончилась ");
    line(s);
    sprintf(s," До Нового года %d мес. и %d дн. ",12-m,left+1);
    line(s);
    sprintf(s," До конца месяца %d дн., до конца года %d полных мес. ",left,12-m);
    line(s);
    line("");
}

typedef struct {
    char last[50], name[50], middle[50], job[80], sex[20];
    int d, m, y;
} Employee;

int days(int m, int y)
{
    int a[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (m < 1 || m > 12) return 0;
    if (m == 2 && y%4 == 0 && (y%100 != 0 || y%400 == 0)) return 29;
    return a[m-1];
}

int read(Employee *a, int n)
{
    puts("Фамилия имя отчество должность пол дд.мм.гггг (вместо пробелов внутри поля вводите _)");
    for (int i = 0; i < n; i++) {
        printf("%d: ", i+1);
        if (scanf("%49s%49s%49s%79s%19s%d.%d.%d", a[i].last, a[i].name,
            a[i].middle, a[i].job, a[i].sex, &a[i].d, &a[i].m, &a[i].y) != 8) return 0;
        if (a[i].m < 1 || a[i].m > 12 || a[i].d < 1 || a[i].y < 1 ||
            a[i].d > days(a[i].m,a[i].y)) {
            puts("Неверная дата");
            return 0;
        }
    }
    return 1;
}

void print(FILE *f, Employee a)
{
    fprintf(f, "%s %s %s %s %s %02d.%02d.%04d\n", a.last, a.name, a.middle,
        a.job, a.sex, a.d, a.m, a.y);
}

int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    Point a = {'A',0,0}, b = {'B',0,0}, c;
    Employee staff[10];
    time_t now = time(NULL);
    struct tm t = *localtime(&now);
    int n, count = 0;
    puts("Координаты двух точек x1 y1 x2 y2");
    if (scanf("%f%f%f%f", &a.x, &a.y, &b.x, &b.y) != 4) return 1;
    c = middle(a, b);
    put_point(a);
    put_point(b);
    put_point(c);
    printf("\nРасстояние = %g\n", dist(a,b));
    printf("Четверти (0 на оси): %d %d %d\n", quarter(a), quarter(b), quarter(c));
    clock_box(t);
    printf("Вариант 23. Количество сотрудников (5-10): ");
    if (scanf("%d", &n) != 1 || n < 5 || n > 10 || !read(staff,n)) return 1;
    puts("Стаж больше 10 лет:");
    for (int i = 0; i < n; i++) {
        Employee e = staff[i];
        int years = t.tm_year+1900-e.y;
        if (years > 10 || (years == 10 && (t.tm_mon+1 > e.m ||
            (t.tm_mon+1 == e.m && t.tm_mday > e.d)))) {
            print(stdout,e);
            count++;
        }
    }
    if (!count) puts("Таких сотрудников нет");
    return 0;
}
