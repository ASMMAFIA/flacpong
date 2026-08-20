#include <sys/ioctl.h>
#include <stdbool.h>

#define PI 3.14159265358979323846

#define PADDLE_C '#'
#define BALL_C '0'
#define X_WALL_C '|'

#define PADDLE_LENGTH 3
// screen size for the game is 1:1
#define SCREEN_SIZE 14
#define SCREEN_BASE 1
//collision macros
#define NO_COLLISION 0
#define UPPER_HIT 1
#define LOWER_HIT 2
#define UPPER_MISS 3
#define LOWER_MISS 4

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

typedef struct {
    int left_paddle_score, right_paddle_score;
    int upper_paddle_x, lower_paddle_x;
} Game;

void ball_init(Ball *b, int speed);
void game_init(Game *g);

void draw(Game *g, Ball *b);

short int has_ball_collided_paddle(Game *g, Ball *b);
bool has_ball_collided_wall(Ball *b);
void move_ball(Ball *b);
