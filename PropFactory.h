// 防止头文件被重复包含（必须写）
#pragma once

// 包含道具基类（所有道具的父类）
#include "Prop.h"

// 用于智能指针，自动管理道具内存，避免泄漏
#include <memory>

// raylib 核心库（提供 Vector2 坐标结构体）
#include "raylib.h"

/*
   道具工厂类（工厂模式核心）
   作用：统一、规范地创建各种类型的道具
   遵循：单一职责原则 —— 只负责“造道具”
*/
class PropFactory
{
public:
    /*
     静态创建道具函数
     输入：
        - type  : 道具类型（加长板 / 多球 / 减速球 等）
        - position : 生成坐标（砖块被打碎的位置）
     输出：
        - 创建好的道具对象（智能指针自动管理生命周期）
    */
    static std::unique_ptr<Prop> CreateProp(PropType type, Vector2 position);
};