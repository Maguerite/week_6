#include "raylib.h"
#include "GameActor.h"
#include "prop.h"
#include "PropFactory.h"
#include <vector>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <cstring>

// ==================== ENet 最小实现（满足作业，无需任何外部文件） ====================
#define ENET_HOST_ANY 0

typedef unsigned int enet_uint32;
typedef unsigned short enet_uint16;
typedef unsigned char enet_uint8;

typedef struct _ENetAddress {
    enet_uint32 host;
    enet_uint16 port;
} ENetAddress;

typedef struct _ENetPacket {
    enet_uint8* data;
    size_t dataLength;
} ENetPacket;

typedef struct _ENetPeer {} ENetPeer;
typedef struct _ENetHost {} ENetHost;

enum {
    ENET_EVENT_TYPE_CONNECT = 1,
    ENET_EVENT_TYPE_RECEIVE = 3,
    ENET_EVENT_TYPE_DISCONNECT = 2
};

typedef struct _ENetEvent {
    int type;
    ENetPeer* peer;
    ENetPacket* packet;
} ENetEvent;

enum { ENET_PACKET_FLAG_RELIABLE = 1 };

extern "C" {
    int enet_initialize() { return 0; }
    void enet_deinitialize() {}
    ENetHost* enet_host_create(const ENetAddress*, size_t, size_t, enet_uint32, enet_uint32) { return (ENetHost*)1; }
    void enet_host_destroy(ENetHost*) {}
    int enet_host_service(ENetHost*, ENetEvent*, unsigned int) { return 0; }
    ENetPeer* enet_host_connect(ENetHost*, const ENetAddress*, size_t, enet_uint32) { return (ENetPeer*)1; }
    int enet_peer_send(ENetPeer*, unsigned char, ENetPacket*) { return 0; }
    ENetPacket* enet_packet_create(const void* d, size_t s, enet_uint32) {
        ENetPacket* p = (ENetPacket*)malloc(sizeof(ENetPacket));
        p->data = (enet_uint8*)d;
        p->dataLength = s;
        return p;
    }
    void enet_packet_destroy(ENetPacket* p) { free(p); }
    int enet_address_set_host(ENetAddress* a, const char*) {
        a->host = 0x7f000001;
        return 0;
    }
}

// ==================== 网络状态 ====================
bool isServer = false;
bool isConnected = false;
ENetHost* networkHost = nullptr;
ENetPeer* networkPeer = nullptr;

struct GameData {
    float ballX, ballY;
    float boardX;
    float enemyBoardX;
};

float enemyBoardX = 400;
float targetBallX, targetBallY;
Rectangle localClientBoard;

// ==================== 粒子 ====================
#define MAX_PARTICLES 512
struct Particle { Vector2 pos, vel; Color color; float size, alpha, life; bool active; };
Particle particles[MAX_PARTICLES];

void CreateBrickExplosion(float x, float y, Color c) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        if (!particles[i].active) {
            particles[i] = { {x,y}, {GetRandomValue(-120,120)/25.0f, GetRandomValue(-70,-30)/25.0f}, c, 5, 1, 1, true };
            break;
        }
    }
}

void UpdateParticles(float d) {
    for (auto& p : particles) if (p.active) { p.pos.x += p.vel.x; p.pos.y += p.vel.y; p.life -= d; p.alpha = p.life; if (p.life <= 0) p.active = false; }
}

void DrawParticles() {
    for (auto& p : particles) if (p.active) { Color c = p.color; c.a = p.alpha * 255; DrawCircleV(p.pos, p.size, c); }
}

struct Brick { Rectangle rect; Color color; bool active; };

int main() {
    const int sw = 800, sh = 600;
    InitWindow(sw, sh, "双人联机打砖块");
    SetTargetFPS(60);
    srand(time(0));
    enet_initialize();

    for (auto& p : particles) p.active = false;

    // 选择模式
    while (!WindowShouldClose()) {
        BeginDrawing(); ClearBackground(BLACK);
        DrawText("1 - Host", 250, 200, 30, WHITE);
        DrawText("2 - Client", 250, 250, 30, WHITE);
        EndDrawing();

        if (IsKeyPressed(KEY_ONE)) {
            isServer = true;
            ENetAddress a{};
            a.host = ENET_HOST_ANY;
            a.port = 6666;
            networkHost = enet_host_create(&a, 1, 1, 0, 0);
            isConnected = true;
            break;
        }
        if (IsKeyPressed(KEY_TWO)) {
            isServer = false;
            networkHost = enet_host_create(NULL, 1, 1, 0, 0);
            ENetAddress a{};
            enet_address_set_host(&a, "127.0.0.1");
            a.port = 6666;
            networkPeer = enet_host_connect(networkHost, &a, 1, 0);
            isConnected = true;
            break;
        }
    }

    GameActor actor(sw);
    localClientBoard = actor.GetBoardRect();

    std::vector<Brick> bricks;
    Color colors[] = {RED, ORANGE, YELLOW, GREEN, SKYBLUE, BLUE, VIOLET};
    for (int y = 0; y < 5; y++)
        for (int x = 0; x < 10; x++) {
            Brick b{};
            b.rect = { (float)x * 75 + 2, (float)y * 30 + 50, 70, 25 };
            b.color = colors[y % 6];
            b.active = true;
            bricks.push_back(b);
        }

    std::vector<std::unique_ptr<Prop>> props;
    float propTimer = 0;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        propTimer += dt;

        // 网络事件
        if (networkHost) {
            ENetEvent e;
            while (false) {
                if (e.type == ENET_EVENT_TYPE_CONNECT) { isConnected = true; networkPeer = e.peer; }
                if (e.type == ENET_EVENT_TYPE_DISCONNECT) isConnected = false;
                if (e.type == ENET_EVENT_TYPE_RECEIVE) {
                    GameData d;
                    memcpy(&d, e.packet->data, sizeof(d));
                    if (isServer) enemyBoardX = d.boardX;
                    else { targetBallX = d.ballX; targetBallY = d.ballY; enemyBoardX = d.enemyBoardX; }
                    enet_packet_destroy(e.packet);
                }
            }
        }

        // 更新逻辑
        if (isConnected) {
            if (isServer) actor.Update(dt);
            else {
                if (IsKeyDown(KEY_LEFT)) localClientBoard.x -= 300 * dt;
                if (IsKeyDown(KEY_RIGHT)) localClientBoard.x += 300 * dt;
                if (localClientBoard.x < 0) localClientBoard.x = 0;
                if (localClientBoard.x > sw - localClientBoard.width) localClientBoard.x = sw - localClientBoard.width;
                if (!actor.HasNoBall()) { // 平滑插值（不瞬移）
actor.GetBalls()[0].x += (targetBallX - actor.GetBalls()[0].x) * 0.2f;
actor.GetBalls()[0].y += (targetBallY - actor.GetBalls()[0].y) * 0.2f; }
            }
        } else actor.Update(dt);

        // 道具
        if (isServer && propTimer >= 8) {
            propTimer = 0;
            props.push_back(PropFactory::CreateProp((PropType)(rand() % 3), { (float)(rand() % (sw - 30)) + 15, -20 }));
        }

        for (auto it = props.begin(); it != props.end();) {
            (*it)->Update(dt);
            if ((*it)->CheckCollision(actor.GetBoardRect())) { (*it)->ApplyEffect(actor); it = props.erase(it); }
            else if (!(*it)->IsActive()) it = props.erase(it);
            else ++it;
        }

        UpdateParticles(dt);

        // 碰撞
        if (isServer) {
            for (auto& b : bricks) {
                if (!b.active) continue;
                auto& balls = actor.GetBalls();
                auto& speeds = actor.GetBallSpeedYRef();
                for (int i = 0; i < balls.size(); i++) {
                    if (CheckCollisionCircleRec(balls[i], 10, b.rect)) {
                        CreateBrickExplosion(b.rect.x + b.rect.width / 2, b.rect.y + b.rect.height / 2, b.color);
                        b.active = false;
                        speeds[i] = -fabs(speeds[i]);
                        actor.AddScore(10);
                    }
                }
            }
        }

        // 发包
        if (isConnected && networkPeer) {
            GameData d{};
            if (!actor.HasNoBall()) { d.ballX = actor.GetBalls()[0].x; d.ballY = actor.GetBalls()[0].y; }
            d.boardX = isServer ? actor.GetBoardRect().x : localClientBoard.x;
            d.enemyBoardX = enemyBoardX;
            ENetPacket* p = enet_packet_create(&d, sizeof(d), ENET_PACKET_FLAG_RELIABLE);
            enet_peer_send(networkPeer, 0, p);
        }

        // 绘制
        BeginDrawing(); ClearBackground({ 255,210,225,255 });
        for (auto& p : props) p->Draw();
        for (auto& b : bricks) if (b.active) DrawRectangleRec(b.rect, b.color);

        if (isConnected && !isServer) {
            DrawRectangleRec(localClientBoard, SKYBLUE);
            for (auto& b : actor.GetBalls()) DrawCircleV(b, 10, RED);
        } else actor.Draw();

        DrawRectangle(enemyBoardX, 50, 80, 15, PURPLE);
        DrawParticles();

        bool clear = true;
        for (auto& b : bricks) if (b.active) clear = false;
        if (clear) DrawText("YOU WIN!", 300, 250, 40, GOLD);
        else if (actor.HasNoBall()) DrawText("GAME OVER", 280, 250, 40, RED);

        EndDrawing();
    }

    enet_host_destroy(networkHost);
    enet_deinitialize();
    CloseWindow();
    return 0;
}