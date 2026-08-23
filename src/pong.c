#include "pong.h"

#include "utils.h"
#include <termios.h>
#include <unistd.h>
//#include <time.h>
//#include <stdlib.h>
#include <stdbool.h>
//#include <math.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <string.h>

void ball_position_center(Ball *b) {
    b->x = SCREEN_SIZE/2; b->y = b->x;
}

void ball_init(Ball *b) {
    /* Random direction
    srand(time(NULL));
    int angle = ((float)rand() / RAND_MAX) * 2.0f * PI;
    b->dx = speed * (int)cos(angle);
    b->dy = speed * (int)sin(angle);*/

    b->dx = 2; b->dy = 1;

    ball_position_center(b);
}

void game_init(Game *g) {
    g->upper_paddle_score = 0; g->lower_paddle_score = 0;
    g->upper_paddle_x = SCREEN_SIZE/2; g->lower_paddle_x = SCREEN_SIZE/2;
}

void draw(Game *g, Ball *b) {
    char paddle[PADDLE_LENGTH];
    memset(paddle, PADDLE_C, PADDLE_LENGTH);

    char screen_buffer[SCREEN_SIZE * SCREEN_SIZE];
    memset(screen_buffer, ' ', SCREEN_SIZE * SCREEN_SIZE);
    for (int i=SCREEN_SIZE; i<(SCREEN_SIZE * SCREEN_SIZE)-SCREEN_SIZE;i+=SCREEN_SIZE) {
        screen_buffer[i] = X_WALL_C;
        screen_buffer[i+SCREEN_SIZE-1] = X_WALL_C;
    }
    memcpy(&screen_buffer[g->upper_paddle_x-1], paddle, PADDLE_LENGTH);
    memcpy(&screen_buffer[SCREEN_SIZE*(SCREEN_SIZE-1) + g->lower_paddle_x-1], paddle, PADDLE_LENGTH);
    screen_buffer[SCREEN_SIZE*(b->y-1)+b->x-1] = BALL_C;
    set_cursor(1, 1);
    printf("\033[2J");
    for (int i=0, l=1; i<SCREEN_SIZE * SCREEN_SIZE; i++) {
        if (!(i%SCREEN_SIZE) && i) {
            l++;
            set_cursor(0, l);
        }
        putchar(screen_buffer[i]);
    }
    printf("\n\rUp Score: %d\n\rLow Score: %d\n\r", g->upper_paddle_score, g->lower_paddle_score);

    fflush(stdout);
}


Collision has_ball_collided_paddle(Game *g, Ball *b) {
    if (b->y==SCREEN_SIZE-1 && (b->x >= g->lower_paddle_x && b->x <= (g->lower_paddle_x+PADDLE_LENGTH-1)))
        return UPPER_HIT;
    else if (b->y == SCREEN_BASE+1 && (b->x >= g->upper_paddle_x && b->x <= (g->upper_paddle_x+PADDLE_LENGTH-1)))
        return LOWER_HIT;
    else if (b->y==SCREEN_SIZE-1)
        return LOWER_MISS; 
    else if (b->y==SCREEN_BASE+1)
        return UPPER_MISS;
    return NO_COLLISION;
}

bool has_ball_collided_wall(Ball *b) {
    return (bool)((b->x < SCREEN_SIZE && b->x >= (SCREEN_SIZE - b->dx))
        || (b->x > SCREEN_BASE && b->x <= (SCREEN_BASE - b->dx)));
}

void ball_dy_reverse(Ball *b) {
    b->dy = -b->dy;
};

void ball_dx_reverse(Ball *b) {
    b->dx = -b->dx;
}

void handle_collision(Game *g, Ball *b) {
    Collision c = has_ball_collided_paddle(g, b);
    if (c==UPPER_HIT || c==LOWER_HIT) {
        ball_dy_reverse(b);
    } else if (c==LOWER_MISS) {
        g->upper_paddle_score++;
        sleep(1);
        tcflush(STDIN_FILENO, TCIFLUSH);
        ball_position_center(b);
        //fprintf(stderr, "(%d, %d) is ball and %d is Lower paddle\n", b->x, b->y, g->lower_paddle_x);
    }
    else if (c==UPPER_MISS) {
        g->lower_paddle_score++;
        sleep(1);
        tcflush(STDIN_FILENO, TCIFLUSH);
        ball_position_center(b);
    }

    if (has_ball_collided_wall(b)) { 
        ball_dx_reverse(b);
        // fprintf(stderr, "wall hit with: %d", b->x);
    }
}

void move_ball(Ball *b) {
    b->x += b->dx;
    b->y += b->dy;
}

void move_paddle(Game *g, Move m) {
    if (m==NO_MOVE) return;
    if (m == LOWER_PADDLE_MOVE_LEFT && g->lower_paddle_x==1) return;
    else if (m == LOWER_PADDLE_MOVE_RIGHT && SCREEN_SIZE - g->lower_paddle_x == PADDLE_LENGTH) return;
    else if (m == UPPER_PADDLE_MOVE_LEFT && g->upper_paddle_x==1) return;
    else if (m == UPPER_PADDLE_MOVE_RIGHT && SCREEN_SIZE - g->upper_paddle_x == PADDLE_LENGTH) return;
    switch (m){
        case (LOWER_PADDLE_MOVE_LEFT):
            g->lower_paddle_x--;
            break;
        case (LOWER_PADDLE_MOVE_RIGHT):
            g->lower_paddle_x++;
            break;
        case (UPPER_PADDLE_MOVE_LEFT):
            g->upper_paddle_x--;
            break;
        case (UPPER_PADDLE_MOVE_RIGHT):
            g->upper_paddle_x++;
            break;
    }
}
