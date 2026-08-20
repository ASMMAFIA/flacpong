#include <stdio.h>

void set_cursor(int x, int y) {
    printf("\033[%d;%dH", y, x);
}