#include "Prop.h"
#include "GameActor.h"

// 加长挡板
class LongBoardProp : public Prop {
public:
    LongBoardProp(Vector2 pos) : Prop(pos, PROP_LONG_BOARD) {}

    void Update(float dt) override {
        position.y += 120.0f * dt;
        if (position.y > GetScreenHeight()) isActive = false;
    }

    void Draw() const override {
        if (!isActive) return;
        DrawRectangle(position.x, position.y, 40, 10, BLUE);
    }

    void ApplyEffect(GameActor& actor) override {
        if (!isApplied) {
            actor.EnlargeBoard();
            isApplied = true;
        }
    }

    void RemoveEffect(GameActor& actor) override {
        actor.RestoreBoard();
    }
};

// 多球
class MultiBallProp : public Prop {
public:
    MultiBallProp(Vector2 pos) : Prop(pos, PROP_MULTI_BALL) {}

    void Update(float dt) override {
        position.y += 120.0f * dt;
        if (position.y > GetScreenHeight()) isActive = false;
    }

    void Draw() const override {
        if (!isActive) return;
        DrawCircle(position.x + 20, position.y + 10, 12, YELLOW);
    }

    void ApplyEffect(GameActor& actor) override {
        if (!isApplied) {
            actor.SpawnExtraBalls();
            isApplied = true;
        }
    }

    void RemoveEffect(GameActor& actor) override {}
};

// 减速球
class SlowBallProp : public Prop {
public:
    SlowBallProp(Vector2 pos) : Prop(pos, PROP_SLOW_BALL) {}

    void Update(float dt) override {
        position.y += 120.0f * dt;
        if (position.y > GetScreenHeight()) isActive = false;
    }

    void Draw() const override {
        if (!isActive) return;
        DrawCircle(position.x + 20, position.y + 10, 12, SKYBLUE);
    }

    void ApplyEffect(GameActor& actor) override {
        if (!isApplied) {
            actor.SlowDownBalls();
            isApplied = true;
        }
    }

    void RemoveEffect(GameActor& actor) override {
        actor.SpeedUpBalls();
    }
};