#pragma once
#include "raylib.h"
#include "GameActor.h"

enum PropType {
    PROP_LONG_BOARD,
    PROP_MULTI_BALL,
    PROP_SLOW_BALL
};

class Prop {
protected:
    Vector2 position;
    bool isActive;
    bool isApplied;
    PropType type;

public:
    Prop(Vector2 pos, PropType t)
        : position(pos), type(t), isActive(true), isApplied(false) {}

    virtual ~Prop() = default;
    virtual void Update(float deltaTime) = 0;
    virtual void Draw() const = 0;
    virtual void ApplyEffect(GameActor& actor) = 0;
    virtual void RemoveEffect(GameActor& actor) = 0;

    // 修复 Brick.cpp 报错
    bool CheckCollision(Rectangle rect) {
        return CheckCollisionCircleRec(position, 12, rect);
    }

    bool IsActive() const  { return isActive; }
    bool IsApplied() const { return isApplied; }
    Vector2 GetPosition() const { return position; }
    void SetInactive() { isActive = false; }
};