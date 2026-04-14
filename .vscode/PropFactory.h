#pragma once

#include "Prop.h"
#include <memory>

// 道具工厂：根据砖块位置随机生成道具
class PropFactory {
public:
    static std::unique_ptr<Prop> CreateRandomProp(float x, float y);
};