#include <math.h>        /* for fabsf() */
#include "raylib.h"

#define WIDTH          800
#define HEIGHT         450
#define WINNING_SCORE  5

/* The three screens of the game. An enum gives names to the numbers 0, 1, 2. */
typedef enum { MENU, PLAYING, GAME_OVER } GameState;

typedef struct {
    Rectangle rect;   /* raylib's Rectangle has x, y, width, height */
    float speed;      /* pixels per second */
    int score;
} Paddle;

typedef struct {
    Vector2 pos;      /* raylib's Vector2 has x and y */
    Vector2 vel;
    float radius;
} Ball;

/* Put the ball back in the centre, moving towards the player who just
   lost the point (direction = +1 for right, -1 for left). */
void reset_ball(Ball *b, int direction)
{
    b->pos = (Vector2){ WIDTH / 2.0f, HEIGHT / 2.0f };
    b->vel = (Vector2){ 300.0f * direction, (float)GetRandomValue(-200, 200) };
}

/* Move a paddle up or down while a key is held, but keep it on screen. */
void move_paddle(Paddle *p, int keyUp, int keyDown, float dt)
{
    if (IsKeyDown(keyUp))   p->rect.y -= p->speed * dt;
    if (IsKeyDown(keyDown)) p->rect.y += p->speed * dt;

    if (p->rect.y < 0) p->rect.y = 0;
    if (p->rect.y + p->rect.height > HEIGHT) p->rect.y = HEIGHT - p->rect.height;
}

int main(void)
{
    Paddle left  = { { 30, HEIGHT / 2 - 50, 15, 100 }, 400, 0 };
    Paddle right = { { WIDTH - 45, HEIGHT / 2 - 50, 15, 100 }, 400, 0 };
    Ball ball = { 0 };
    GameState state = MENU;

    ball.radius = 10;
    reset_ball(&ball, 1);

    InitWindow(WIDTH, HEIGHT, "Pong");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        /* ================= UPDATE ================= */
        if (state == MENU) {
            if (IsKeyPressed(KEY_ENTER)) state = PLAYING;
        }
        else if (state == PLAYING) {
            move_paddle(&left, KEY_W, KEY_S, dt);
            move_paddle(&right, KEY_UP, KEY_DOWN, dt);

            ball.pos.x += ball.vel.x * dt;
            ball.pos.y += ball.vel.y * dt;

            /* bounce off the top and bottom walls */
            if (ball.pos.y - ball.radius < 0) {
                ball.pos.y = ball.radius;
                ball.vel.y = -ball.vel.y;
            }
            if (ball.pos.y + ball.radius > HEIGHT) {
                ball.pos.y = HEIGHT - ball.radius;
                ball.vel.y = -ball.vel.y;
            }

            /* bounce off the paddles, and speed up a little each time */
            if (CheckCollisionCircleRec(ball.pos, ball.radius, left.rect))
                ball.vel.x = fabsf(ball.vel.x) * 1.05f;     /* now moving right */
            if (CheckCollisionCircleRec(ball.pos, ball.radius, right.rect))
                ball.vel.x = -fabsf(ball.vel.x) * 1.05f;    /* now moving left  */

            /* a point is scored when the ball leaves the screen */
            if (ball.pos.x < 0) {
                right.score++;
                reset_ball(&ball, -1);
            }
            if (ball.pos.x > WIDTH) {
                left.score++;
                reset_ball(&ball, 1);
            }

            if (left.score == WINNING_SCORE || right.score == WINNING_SCORE)
                state = GAME_OVER;
        }
        else if (state == GAME_OVER) {
            if (IsKeyPressed(KEY_ENTER)) {
                left.score = 0;
                right.score = 0;
                reset_ball(&ball, 1);
                state = PLAYING;
            }
        }

        /* ================= DRAW ================= */
        BeginDrawing();
        ClearBackground(BLACK);

        if (state == MENU) {
            DrawText("PONG", 330, 120, 60, WHITE);
            DrawText("Left player: W / S      Right player: UP / DOWN", 150, 230, 20, GRAY);
            DrawText("Press ENTER to start", 290, 300, 20, YELLOW);
        }
        else {
            DrawLine(WIDTH / 2, 0, WIDTH / 2, HEIGHT, DARKGRAY);
            DrawRectangleRec(left.rect, WHITE);
            DrawRectangleRec(right.rect, WHITE);
            DrawCircleV(ball.pos, ball.radius, YELLOW);
            DrawText(TextFormat("%d", left.score), WIDTH / 2 - 60, 20, 40, WHITE);
            DrawText(TextFormat("%d", right.score), WIDTH / 2 + 40, 20, 40, WHITE);

            if (state == GAME_OVER) {
                const char *winner = (left.score > right.score) ? "LEFT PLAYER WINS!"
                                                                : "RIGHT PLAYER WINS!";
                DrawText(winner, 230, 180, 36, GREEN);
                DrawText("Press ENTER to play again, ESC to quit", 200, 240, 20, GRAY);
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
