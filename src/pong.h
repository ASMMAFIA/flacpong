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

typedef enum {
    NO_COLLISION,
    UPPER_HIT,
    LOWER_HIT,
    UPPER_MISS,
    LOWER_MISS
} Collision;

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

Collision has_ball_collided_paddle(Game *g, Ball *b);
bool has_ball_collided_wall(Ball *b);
void move_ball(Ball *b);
