#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H

#include "raylib.h"
#include <vector>
#include <cmath>
#include <cstdlib>

class GameActor {
private:
    Rectangle board;
    float originalBoardWidth;
    std::vector<Vector2> balls;
    std::vector<float> ballSpeedsX;
    std::vector<float> ballSpeedsY;
    int score;
    bool isBoardLong;

    
    // 减速计时
    bool isBallSlow;
    float slowTimer;
    const float slowDuration = 5.0f; // 减速持续5秒

public:
    GameActor(float screenWidth) {
        board.x = screenWidth / 2.0f - 40.0f;
        board.y = (float)GetScreenHeight() - 40.0f;
        board.width = 80.0f;
        board.height = 15.0f;

        originalBoardWidth = board.width;
        score = 0;
        isBoardLong = false;

        isBallSlow = false;
        slowTimer = 0.0f;

        Vector2 initialBall;
        initialBall.x = screenWidth / 2.0f;
        initialBall.y = (float)GetScreenHeight() / 2.0f + 100.0f;
        balls.push_back(initialBall);

        ballSpeedsX.push_back(220.0f);
        ballSpeedsY.push_back(220.0f);
    }

    void EnlargeBoard() {
        board.width += 22.0f;
    }

    void RestoreBoard() {
        board.width = originalBoardWidth;
    }

    void SpawnExtraBalls() {
        Vector2 pos = balls[0];
        balls.push_back(pos);
        ballSpeedsX.push_back(200.0f);
        ballSpeedsY.push_back(-200.0f);
        balls.push_back(pos);
        ballSpeedsX.push_back(-200.0f);
        ballSpeedsY.push_back(-200.0f);
    }

    // 开启减速（有时间限制）
    void SlowDownBalls() {
        if (!isBallSlow) {
            for (size_t i = 0; i < ballSpeedsX.size(); i++) {
                float len = sqrtf(ballSpeedsX[i] * ballSpeedsX[i] + ballSpeedsY[i] * ballSpeedsY[i]);
                ballSpeedsX[i] = ballSpeedsX[i] / len * 150.0f;
                ballSpeedsY[i] = ballSpeedsY[i] / len * 150.0f;
            }
            isBallSlow = true;
            slowTimer = slowDuration;
        }
    }

    // 恢复速度
    void SpeedUpBalls() {
        if (isBallSlow) {
            for (size_t i = 0; i < ballSpeedsX.size(); i++) {
                float len = sqrtf(ballSpeedsX[i] * ballSpeedsX[i] + ballSpeedsY[i] * ballSpeedsY[i]);
                ballSpeedsX[i] = ballSpeedsX[i] / len * 250.0f;
                ballSpeedsY[i] = ballSpeedsY[i] / len * 250.0f;
            }
            isBallSlow = false;
            slowTimer = 0.0f;
        }
    }

    void Update(float deltaTime) {
        if (IsKeyDown(KEY_LEFT)) {
            board.x -= 300.0f * deltaTime;
            if (board.x < 0.0f) board.x = 0.0f;
        }
        if (IsKeyDown(KEY_RIGHT)) {
            board.x += 300.0f * deltaTime;
            float maxX = (float)GetScreenWidth() - board.width;
            if (board.x > maxX) board.x = maxX;
        }

        // 减速计时
        if (isBallSlow) {
            slowTimer -= deltaTime;
            if (slowTimer <= 0) {
                SpeedUpBalls();
            }
        }

        for (size_t i = 0; i < balls.size(); i++) {
            balls[i].x += ballSpeedsX[i] * deltaTime;
            balls[i].y += ballSpeedsY[i] * deltaTime;

            if (balls[i].x < 0.0f || balls[i].x > (float)GetScreenWidth())
                ballSpeedsX[i] *= -1.0f;
            if (balls[i].y < 0.0f)
                ballSpeedsY[i] *= -1.0f;

            if (CheckCollisionCircleRec(balls[i], 10.0f, board)) {
                ballSpeedsY[i] = -fabsf(ballSpeedsY[i]);
            }

            if (balls[i].y > (float)GetScreenHeight()) {
                balls.erase(balls.begin() + i);
                ballSpeedsX.erase(ballSpeedsX.begin() + i);
                ballSpeedsY.erase(ballSpeedsY.begin() + i);

                if (balls.empty()) {
                    Vector2 newBall;
                    newBall.x = (float)GetScreenWidth() / 2.0f;
                    newBall.y = (float)GetScreenHeight() / 2.0f + 100.0f;
                    balls.push_back(newBall);
                    ballSpeedsX.push_back(220.0f);
                    ballSpeedsY.push_back(220.0f);
                    isBallSlow = false; // 重置减速状态
                }
                i--;
            }
        }
    }

    void Draw() const {
        DrawRectangleRec(board, SKYBLUE);
        for (auto& b : balls) {
            DrawCircleV(b, 10.0f, RED);
        }
        DrawText(TextFormat("Score: %d", score), 10, 10, 20, WHITE);
    }

    Rectangle GetBoardRect() const { return board; }
    void AddScore(int s) { score += s; }
    std::vector<Vector2>& GetBalls() { return balls; }
    std::vector<float>& GetBallSpeedXRef() { return ballSpeedsX; }
    std::vector<float>& GetBallSpeedYRef() { return ballSpeedsY; }
    bool HasNoBall() const { return balls.empty(); }
};

#endif