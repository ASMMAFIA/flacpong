#include "pong.h"

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>

#define BALL_SPEED 2


struct termios cooked_mode;

typedef enum {
    NO_MOVE,
    UPPER_USER_MOVE_RIGHT,
    UPPER_USER_MOVE_LEFT,
    LOWER_USER_MOVE_RIGHT,
    LOWER_USER_MOVE_LEFT,
} Move;

void init(Game *g, Ball *b, struct termios *cooked_mode) {
    ball_init(b, BALL_SPEED);
    game_init(g);

    // Terminal raw mode
    struct termios _termios;
    tcgetattr(STDIN_FILENO, &_termios);
    memcpy(cooked_mode, &_termios, sizeof(struct termios));
    cfmakeraw(&_termios);
    _termios.c_cc[VMIN] = 0; // non-blcoking read()
    tcsetattr(STDIN_FILENO, TCSANOW, &_termios);

    // Unbuffered io
    setvbuf(stdout, NULL, _IONBF, 0);
    //setvbuf(stdout, NULL, _IOFBF, BUFSIZ);
}

void terminate() {
    // return to cooked mode
    #ifndef DEBUG
        printf("\033[2J\033[1;1H");
    #endif
    setvbuf(stdout, NULL, _IOLBF, BUFSIZ);
    tcsetattr(0, TCSANOW, &cooked_mode);
}

Move get_user_move() {
    char c = getchar();

    switch (c) {
        case '\033':
            scanf("[%c", &c);
            switch (c) {
                case 'C':
                    return LOWER_USER_MOVE_RIGHT;
                case 'D':
                    return LOWER_USER_MOVE_LEFT;
            }
            break;
        case 'a':
            return UPPER_USER_MOVE_LEFT;
        case 'd':
            return UPPER_USER_MOVE_RIGHT;
    };
    return NO_MOVE;
}

int main() {
    atexit(terminate);
    Game g;
    Ball b;
    init(&g, &b, &cooked_mode);
    draw(&g, &b);
    return 0;
}