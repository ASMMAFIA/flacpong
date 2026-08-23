#include "pong.h"

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>
//#include <math.h>
#include <time.h>

// #define BALL_SPEED 2
#define FPS 14
#define BALL_FPS 2
#define BALL_MOVE_PER_GAME_FRAMES FPS/BALL_FPS 
#define FRAME_INTERVAL_NANOS 1000000000L / FPS

struct termios cooked_mode;
struct timespec ts = {0, FRAME_INTERVAL_NANOS};

void init(Game *g, Ball *b, struct termios *cooked_mode) {
    ball_init(b);
    game_init(g);

    // Terminal raw mode
    struct termios _termios;
    tcgetattr(STDIN_FILENO, &_termios);
    memcpy(cooked_mode, &_termios, sizeof(struct termios));
    cfmakeraw(&_termios);
    _termios.c_cc[VMIN] = 0; // non-blcoking read()
    _termios.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &_termios);

    // Unbuffered io
    // setvbuf(stdout, NULL, _IONBF, 0);
    //setvbuf(stdout, NULL, _IOFBF, BUFSIZ);
}

void terminate() {
    // return to cooked mode
    #ifndef DEBUG
        printf("\033[2J\033[1;1H");
    #endif
    // setvbuf(stdout, NULL, _IOLBF, BUFSIZ);
    tcsetattr(0, TCSANOW, &cooked_mode);
}

Move get_user_move() {

    char c;

    if (read(STDIN_FILENO, &c, 1) <= 0)
        return NO_MOVE;

    switch ((char)c) {
        case 'q':
            exit(0);
            break;
        case '\033': {
            char c_arr[2];

            if (read(STDIN_FILENO, &c_arr[0], 1) <= 0)
                return NO_MOVE;

            if (c_arr[0] != '[')
                return NO_MOVE;

            if (read(STDIN_FILENO, &c_arr[1], 1) <= 0)
                return NO_MOVE;


            switch (c_arr[1]) {
                case 'C':
                    return LOWER_PADDLE_MOVE_RIGHT;
                case 'D':
                    return LOWER_PADDLE_MOVE_LEFT;
            }
            break;
        }
        case 'a':
            return UPPER_PADDLE_MOVE_LEFT;
        case 'd':
            return UPPER_PADDLE_MOVE_RIGHT;
    };
    return NO_MOVE;
}

void loop(Game *g, Ball *b) {
    int frame_counter = 0;
    while (1) {
        frame_counter++;
        draw(g, b);
        printf("frame: %d\n", frame_counter);
        //fflush(stdout);
        Move m = get_user_move();
        nanosleep(&ts, NULL);
        move_paddle(g, m);
        if (!(frame_counter % BALL_MOVE_PER_GAME_FRAMES))
            move_ball(b);
        handle_collision(g, b);
        //fprintf(stderr, "SB: %d, BALL=(%d, %d)\n", SCREEN_BASE, b->x, b->y);
    }
}

int main() {
    atexit(terminate);
    Game g;
    Ball b;
    init(&g, &b, &cooked_mode);
    loop(&g, &b);
    //draw(&g, &b);
    return 0;
}
