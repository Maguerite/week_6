#pragma once
#include "Prop.h"
#include <memory>
#include "raylib.h"

class PropFactory
{
public:
    static std::unique_ptr<Prop> CreateProp(PropType type, Vector2 position);
};