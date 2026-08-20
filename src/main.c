#include "pong.h"

#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>

#define BALL_SPEED 2


void init(Game *g, Ball *b, struct termios *cooked_mode) {
    ball_init(b, BALL_SPEED);
    game_init(g);

    // Terminal raw mode
    struct termios _termios;
    tcgetattr(STDIN_FILENO, &_termios);
    memcpy(cooked_mode, &_termios, sizeof(struct termios));
    cfmakeraw(&_termios);
    tcsetattr(STDIN_FILENO, TCSANOW, &_termios);

    // Unbuffered io
    setvbuf(stdout, NULL, _IOFBF, BUFSIZ);
}

int terminate(struct termios *termios) {
    // return to cooked mode
    #ifndef DEBUG
        printf("\033[2J\033[1;1H");
    #endif
    tcsetattr(0, TCSANOW, termios);

    return 0;
}

int main() {
    Game g;
    Ball b;
    struct termios cooked_mode;
    init(&g, &b, &cooked_mode);
    draw(&g, &b);
    terminate(&cooked_mode);
    return 0;
}