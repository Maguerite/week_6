#include "PropFactory.h"
#include "raylib.h"

std::unique_ptr<Prop> PropFactory::CreateRandomProp(float x, float y) {
    // 30%概率掉落道具
    if (GetRandomValue(0, 99) >= 30) {
        return nullptr;
    }

    // 随机一种道具
    int type = GetRandomValue(0, 2);

    switch (type) {
        case 0:
            // 加长挡板
            return std::make_unique<Prop>(x, y, PROP_PADDLE_EXTEND, 10.0f);
        case 1:
            // 多球
            return std::make_unique<Prop>(x, y, PROP_MULTI_BALL, 0.0f);
        case 2:
            // 减速球
            return std::make_unique<Prop>(x, y, PROP_BALL_SLOW, 8.0f);
        default:
            return nullptr;
    }
}