#include "raylib.h"
#include "GameActor.h"
#include "Prop.h"
#include "PropFactory.h"
#include <vector>
#include <memory>
#include <cstdlib>
#include <ctime>
#include "PropFactory.h"

// ====================== 粒子系统 ======================
#define MAX_PARTICLES 512

struct Particle {
    Vector2 pos;
    Vector2 vel;
    Color color;
    float size;
    float alpha;
    float life;
    bool active;
};

Particle particles[MAX_PARTICLES];
// ======================================================

struct Brick {
    Rectangle rect;
    Color color;
    bool active;
};

// ====================== 粒子函数 ======================
void CreateBrickExplosion(float x, float y, Color color) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) {
            particles[i].pos = {x, y};
            particles[i].vel = {
                (GetRandomValue(-120, 120)) / 25.0f,
                (GetRandomValue(-70, -30)) / 25.0f
            };
            particles[i].color = color;
            particles[i].size = GetRandomValue(2, 5);
            particles[i].alpha = 1.0f;
            particles[i].life = 1.0f;
            particles[i].active = true;
        }
    }
}

void UpdateParticles(float delta) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i].active) {
            particles[i].pos.x += particles[i].vel.x;
            particles[i].pos.y += particles[i].vel.y + 0.2f;
            particles[i].life -= delta;
            particles[i].alpha = particles[i].life;

            if (particles[i].life <= 0) {
                particles[i].active = false;
            }
        }
    }
}

void DrawParticles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i].active) {
            Color c = particles[i].color;
            c.a = (unsigned char)(particles[i].alpha * 255);
            DrawCircleV(particles[i].pos, particles[i].size, c);
        }
    }
}
// ======================================================

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "打砖块 - 道具系统完整版");
    SetTargetFPS(60);
    std::srand(std::time(nullptr));

    // 初始化粒子
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].active = false;
    }

    GameActor actor(screenWidth);

    std::vector<Brick> bricks;
    const int rows = 5;
    const int cols = 10;
    const float brickWidth = (float)screenWidth / cols - 5.0f;
    const float brickHeight = 30.0f;

    Color brickColors[] = {
        RED, ORANGE, YELLOW, GREEN, SKYBLUE, BLUE, VIOLET
    };

    for(int y = 0; y < rows; y++) {
        for(int x = 0; x < cols; x++) {
            Brick b;
            b.rect = {
                (float)x * brickWidth + 2.0f,
                (float)y * brickHeight + 50.0f,
                brickWidth - 2.0f,
                brickHeight
            };
            b.color = brickColors[y % 7];
            b.active = true;
            bricks.push_back(b);
        }
    }

    std::vector<std::unique_ptr<Prop>> props;
    float propSpawnTimer = 0.0f;
    const float propSpawnInterval = 8.0f;

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();

        propSpawnTimer += deltaTime;
        if (propSpawnTimer >= propSpawnInterval) {
            propSpawnTimer = 0.0f;
            if (!actor.HasNoBall()) {
                int randType = std::rand() % 3;
                Vector2 spawnPos = {
                    (float)(std::rand() % (screenWidth - 30) + 15),
                    -20.0f
                };
                PropType type = static_cast<PropType>(randType);
                props.push_back(PropFactory::CreateProp(type, spawnPos));
            }
        }

        for (auto it = props.begin(); it != props.end();) {
            (*it)->Update(deltaTime);
            if ((*it)->CheckCollision(actor.GetBoardRect())) {
                (*it)->ApplyEffect(actor);
                it = props.erase(it);
                continue;
            }
            if (!(*it)->IsActive() || (*it)->IsApplied()) {
                it = props.erase(it);
            } else {
                ++it;
            }
        }

        actor.Update(deltaTime);
        UpdateParticles(deltaTime); // 更新粒子

        // 砖块碰撞 + 破碎特效
        for (auto& brick : bricks) {
            if (!brick.active) continue;
            auto& balls = actor.GetBalls();
            auto& speedsX = actor.GetBallSpeedXRef();
            auto& speedsY = actor.GetBallSpeedYRef();

            for (size_t i = 0; i < balls.size(); i++) {
                if (CheckCollisionCircleRec(balls[i], 10.0f, brick.rect)) {
                    // 砖块破碎粒子
                    CreateBrickExplosion(
                        brick.rect.x + brick.rect.width / 2,
                        brick.rect.y + brick.rect.height / 2,
                        brick.color
                    );

                    brick.active = false;
                    speedsY[i] = -fabsf(speedsY[i]);
                    actor.AddScore(10);
                    break;
                }
            }
        }

        BeginDrawing();
        ClearBackground(Color{ 255, 210, 225, 255 });

        for (const auto& p : props) p->Draw();

        for (const auto& b : bricks) {
            if (b.active) {
                DrawRectangleRec(b.rect, b.color);
                DrawRectangleLinesEx(b.rect, 1.0f, Fade(BLACK, 0.2f));
            }
        }

        actor.Draw();
        DrawParticles(); // 绘制粒子

        bool allBricksCleared = true;
        for (const auto& b : bricks) if (b.active) { allBricksCleared = false; break; }

        if (allBricksCleared) {
            DrawText("YOU WIN!", screenWidth/2 - 100, screenHeight/2, 40, GOLD);
        } else if (actor.HasNoBall()) {
            DrawText("GAME OVER", screenWidth/2 - 120, screenHeight/2, 40, RED);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}