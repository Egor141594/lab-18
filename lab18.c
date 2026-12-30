#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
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

void line(char *s)
{
    int n = (int)strlen(s);
    int left = (80-n)/2;
    for (int i = 0; i < left; i++) putchar('*');
    printf("%s", s);
    for (int i = left+n; i < 80; i++) putchar('*');
    puts("");
}

void clock_box(struct tm t)
{
    char s[80];
    int hours = ((7-t.tm_wday)%7)*24 - t.tm_hour;
    if (hours < 0 || (!hours && (t.tm_min || t.tm_sec))) hours += 168;
    if (t.tm_min || t.tm_sec) hours--;
    for (int i = 0; i < 4; i++) line("");
    sprintf(s, " Time %02d:%02d:%02d ", t.tm_hour, t.tm_min, t.tm_sec);
    line(s);
    sprintf(s, " Until Sunday: %d days %d hours ", hours/24, hours%24);
    line(s);
    for (int i = 0; i < 4; i++) line("");
}

typedef struct {
    char last[50], name[50], middle[50], job[80], sex[20];
    int d, m, y;
} Employee;

int read(Employee *a, int n)
{
    puts("Last name, first name, middle name, job, sex, dd.mm.yyyy (use _ for spaces)");
    for (int i = 0; i < n; i++) {
        printf("%d: ", i+1);
        if (scanf("%49s%49s%49s%79s%19s%d.%d.%d", a[i].last, a[i].name,
            a[i].middle, a[i].job, a[i].sex, &a[i].d, &a[i].m, &a[i].y) != 8) return 0;
        if (a[i].m < 1 || a[i].m > 12 || a[i].d < 1 || a[i].d > 31) return 0;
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
    Point a = {'A',0,0}, b = {'B',0,0}, c;
    Employee staff[10];
    time_t now = time(NULL);
    struct tm t = *localtime(&now);
    int n, count = 0;
    puts("Enter x1 y1 x2 y2");
    if (scanf("%f%f%f%f", &a.x, &a.y, &b.x, &b.y) != 4) return 1;
    c = middle(a, b);
    put_point(a);
    put_point(b);
    put_point(c);
    printf("\nDistance = %g\n", dist(a,b));
    printf("Quadrants (0 on axis): %d %d %d\n", quarter(a), quarter(b), quarter(c));
    clock_box(t);
    printf("Employees (5-10): ");
    if (scanf("%d", &n) != 1 || n < 5 || n > 10 || !read(staff,n)) return 1;
    puts("More than 10 years:");
    for (int i = 0; i < n; i++) {
        Employee e = staff[i];
        int years = t.tm_year+1900-e.y;
        if (years > 10 || (years == 10 && (t.tm_mon+1 > e.m ||
            (t.tm_mon+1 == e.m && t.tm_mday > e.d)))) {
            print(stdout,e);
            count++;
        }
    }
    if (!count) puts("None");
    return 0;
}
