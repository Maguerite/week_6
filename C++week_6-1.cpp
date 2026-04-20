// 1. 包含标准输入输出头文件，cout需要这个头文件才能用
#include <iostream>
// 2. 包含vector头文件，第2题需要用vector存储指针
#include <vector>
// 3. 使用std命名空间，避免每次写std::cout，简化代码（新手友好）
using namespace std;

// ===================== 第1题：工具类ScoreCalculator，函数重载 =====================
// 4. 定义工具类ScoreCalculator，专门用来计算打砖块的得分
class ScoreCalculator {
public:
    // 5. 重载函数1：仅传入砖块类型，计算基础得分
    // 参数说明：type - 砖块类型，1=普通砖块，2=金色砖块，3=炸弹砖块
    int CalculateScore(int type) {
        // 6. 根据砖块类型，用switch分支判断得分
        switch (type) {
            case 1:  // 7. 普通砖块，加10分
                return 10;
            case 2:  // 8. 金色砖块，加20分
                return 20;
            case 3:  // 9. 炸弹砖块，扣5分（返回-5）
                return -5;
            default:  // 10. 非法类型（比如输入0/4等），返回0分
                return 0;
        }
    }

    // 11. 重载函数2：传入砖块类型+连击数，计算最终得分（基础分+额外奖励）
    // 参数说明：type - 砖块类型，combo - 连击数
    int CalculateScore(int type, int combo) {
        // 12. 先计算基础得分，复用单参数函数的逻辑，避免重复写代码
        int baseScore = CalculateScore(type);
        // 13. 额外奖励规则：基础分 + 连击数×2，返回最终得分
        return baseScore + combo * 2;
    }
};

// ===================== 第2题：抽象基类+派生类，多态实现 =====================
// 14. 定义抽象基类GameObject，所有游戏对象的父类
class GameObject {
public:
    // 15. 纯虚函数Update() = 0，让类成为抽象类（不能实例化），子类必须实现
    // 作用：每帧执行对象的更新逻辑（比如球的位置更新、板的位置更新）
    virtual void Update() = 0;
    // 16. 纯虚函数Draw() = 0，子类必须实现
    // 作用：每帧执行对象的绘制逻辑（比如在屏幕上画球、画板、画砖块）
    virtual void Draw() = 0;
    // 17. 虚析构函数，必须加virtual！
    // 作用：当用基类指针delete子类对象时，能正确调用子类的析构函数，避免内存泄漏
    virtual ~GameObject() {}
};

// 18. 派生类Ball（球），公有继承GameObject
class Ball : public GameObject {
public:
    // 19. 覆盖基类的Update函数，override关键字显式说明（C++11及以上支持，新手必加）
    // 作用：实现球的更新逻辑，题目不要求具体逻辑，仅打印标识即可
    void Update() override {
        cout << "Ball Update: 更新球的位置" << endl;
    }
    // 20. 覆盖基类的Draw函数，实现球的绘制逻辑
    void Draw() override {
        cout << "Ball Draw: 绘制球" << endl;
    }
    // 21. Ball的析构函数，销毁对象时打印标识
    ~Ball() {
        cout << "Ball 析构：销毁球对象" << endl;
    }
};

// 22. 派生类Paddle（板），公有继承GameObject
class Paddle : public GameObject {
public:
    // 23. 覆盖Update函数，实现板的更新逻辑
    void Update() override {
        cout << "Paddle Update: 更新板的位置" << endl;
    }
    // 24. 覆盖Draw函数，实现板的绘制逻辑
    void Draw() override {
        cout << "Paddle Draw: 绘制板" << endl;
    }
    // 25. Paddle的析构函数
    ~Paddle() {
        cout << "Paddle 析构：销毁板对象" << endl;
    }
};

// 26. 派生类Brick（砖块），公有继承GameObject
class Brick : public GameObject {
public:
    // 27. 覆盖Update函数，实现砖块的更新逻辑
    void Update() override {
        cout << "Brick Update: 更新砖块状态" << endl;
    }
    // 28. 覆盖Draw函数，实现砖块的绘制逻辑
    void Draw() override {
        cout << "Brick Draw: 绘制砖块" << endl;
    }
    // 29. Brick的析构函数
    ~Brick() {
        cout << "Brick 析构：销毁砖块对象" << endl;
    }
};

// 30. 主函数，程序的入口，所有代码从这里开始执行
int main() {
    // ===================== 第1题：函数重载测试 =====================
    // 31. 创建ScoreCalculator类的对象sc，用来调用得分计算函数
    ScoreCalculator sc;
    // 32. 调用单参数重载函数，计算普通砖块（类型1）的得分
    int normalScore = sc.CalculateScore(1);
    // 33. 打印普通砖块的得分，endl表示换行
    cout << "打到普通砖块的得分：" << normalScore << "分" << endl;

    // 34. 调用双参数重载函数，计算金色砖块（类型2）+3连击的得分
    int goldComboScore = sc.CalculateScore(2, 3);
    // 35. 打印金色砖块+3连击的得分，换行分隔
    cout << "打到金色砖块+3连击的得分：" << goldComboScore << "分" << endl << endl;

    // ===================== 第2题：多态测试 =====================
    // 36. 创建vector容器，存储GameObject*类型的指针（基类指针）
    vector<GameObject*> gameObjects;
    // 37. 动态创建Ball对象，用new分配内存，将指针存入vector
    gameObjects.push_back(new Ball());
    // 38. 动态创建Paddle对象，将指针存入vector
    gameObjects.push_back(new Paddle());
    // 39. 动态创建Brick对象，将指针存入vector
    gameObjects.push_back(new Brick());

    // 40. 打印标题，模拟游戏一帧的更新与绘制
    cout << "===== 模拟游戏一帧更新与绘制 =====" << endl;
    // 41. 遍历vector容器，范围for循环（C++11及以上，新手友好）
    for (GameObject* obj : gameObjects) {
        // 42. 调用Update()，通过基类指针自动调用对应子类的Update（多态核心）
        obj->Update();
        // 43. 调用Draw()，同理，自动匹配子类的Draw函数
        obj->Draw();
        // 44. 每处理完一个对象，换行分隔，输出更清晰
        cout << endl;
    }

    // 45. 打印标题，释放所有动态分配的对象，避免内存泄漏
    cout << "===== 释放所有游戏对象 =====" << endl;
    // 46. 遍历vector，逐个销毁动态分配的对象
    for (GameObject* obj : gameObjects) {
        // 47. 通过基类指针delete，调用虚析构函数，正确销毁子类对象
        delete obj;
    }
    // 48. 清空vector容器，避免野指针
    gameObjects.clear();

    // 49. 主函数正常结束，返回0
    return 0;
}

