#include "pong.h"

#include "utils.h"
#include <termios.h>
#include <unistd.h>
//#include <time.h>
//#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <string.h>


void ball_init(Ball *b, int speed) {
    /* Random direction
    srand(time(NULL));
    int angle = ((float)rand() / RAND_MAX) * 2.0f * PI;
    b->dx = speed * (int)cos(angle);
    b->dy = speed * (int)sin(angle);*/

    b->dx = 2; b->dy = 1;

    // Center the ball
    b->x = SCREEN_SIZE / 2; b->y = b->x;
}

void game_init(Game *g) {
    g->left_paddle_score = 0; g->right_paddle_score = 0;
    g->upper_paddle_x = SCREEN_SIZE/2; g->lower_paddle_x = SCREEN_SIZE/2;
}

void draw(Game *g, Ball *b) {
    char paddle[4], y_wall[SCREEN_SIZE+1], x_wall[SCREEN_SIZE+1];
    paddle[3] = '\0';
    memset(y_wall, '-', SCREEN_SIZE);
    memset(x_wall, '-', SCREEN_SIZE);
    memset(paddle, PADDLE_C, PADDLE_LENGTH);

    char screen_buffer[(int)pow(SCREEN_SIZE, 2)];
    memset(screen_buffer, ' ', (int)pow(SCREEN_SIZE, 2));
    for (int i=SCREEN_SIZE; i<pow(SCREEN_SIZE, 2)-SCREEN_SIZE;i+=SCREEN_SIZE) {
        screen_buffer[i] = X_WALL_C;
        screen_buffer[i+SCREEN_SIZE-1] = X_WALL_C;
    }
    strcpy(&screen_buffer[g->upper_paddle_x-1], paddle);
    strcpy(&screen_buffer[SCREEN_SIZE*(SCREEN_SIZE-1) + g->lower_paddle_x-1], paddle);
    screen_buffer[SCREEN_SIZE*(b->y-1)+b->x-1] = BALL_C;
    set_cursor(1, 1);
    printf("\033[2J");
    for (int i=0, l=1; i<pow(SCREEN_SIZE, 2); i++) {
        if (!(i%SCREEN_SIZE) && i) {
            l++;
            set_cursor(0, l);
        }
        putchar(screen_buffer[i]);
    }

    /*set_cursor(0, SCREEN_SIZE);
    printf("\033[2J");
    set_cursor(b->x, b->y);
    putchar(BALL_C);

    set_cursor(g->left_paddle_x, 0);
    putchar(PADDLE_C);
    set_cursor(g->right_paddle_x, SCREEN_SIZE);
    putchar(PADDLE_C);
    */
}

Collision has_ball_collided_paddle(Game *g, Ball *b) {
    if (b->y==SCREEN_BASE && (b->x >= g->lower_paddle_x && b->x <= (g->lower_paddle_x+2)))
        return UPPER_HIT;
    else if (b->y == SCREEN_BASE && (b->x >= g->upper_paddle_x && b->x <= (g->upper_paddle_x+2)))
        return LOWER_HIT;
    else if (b->y==SCREEN_SIZE)
        return UPPER_MISS; 
    else if (b->y==SCREEN_BASE)
        return LOWER_MISS;
    return NO_COLLISION;
}

bool has_ball_collided_wall(Ball *b) {
    return (bool)((b->x == SCREEN_SIZE) || (b->x == SCREEN_BASE));
}

void move_ball(Ball *b) {
    b->x += b->dx;
    b->y += b->dy;
}
