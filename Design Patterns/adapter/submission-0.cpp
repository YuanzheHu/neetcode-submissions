#include <iostream>

// ============================================================
// Target（目标接口）：方孔只认"能回答边长"的对象
// ============================================================
class Square {
    double sideLength;

public:
    Square() : sideLength(0) {}

    Square(double sideLength) : sideLength(sideLength) {}

    // 必须是 virtual，否则适配器重写后无法通过 Square& 动态绑定
    virtual double getSideLength() {
        return sideLength;
    }

    // 通过基类指针删除派生对象时必须虚析构，避免未定义行为
    virtual ~Square() = default;
};

// ============================================================
// Client（客户）：只接受 Square 接口
// ============================================================
class SquareHole {
    double sideLength;

public:
    SquareHole(double sideLength) : sideLength(sideLength) {}

    // 注意：参数是 Square&（引用），不拷贝、不切片，多态可正常生效
    bool canFit(Square& square) {
        return sideLength >= square.getSideLength();
    }
};

// ============================================================
// Adaptee（被适配者）：圆有自己的接口，但不兼容 Square
// ============================================================
class Circle {
    double radius;

public:
    Circle(double radius) : radius(radius) {}

    double getRadius() {
        return radius;
    }
};

// ============================================================
// Adapter（适配器）：把 Circle 的接口翻译成 Square 的接口
// ============================================================
class CircleToSquareAdapter : public Square {
    Circle circle;   // ① 持有被适配者（对象适配器：组合，而非继承 Circle）

public:
    // ② 构造：用传入的圆初始化内部成员
    CircleToSquareAdapter(Circle& c)
        : Square(),        // 基类先用默认构造占位（边长由 getSideLength 动态计算）
          circle(c) {}     // 拷贝构造内部 Circle（这里按值拷贝，避免悬垂引用）

    // ③ 重写 Target 接口：当方孔问"你边长多少"时，
    //    去问圆的半径，再换算成圆的外接正方形边长 2r 回答
    double getSideLength() override {
        return 2 * circle.getRadius();   // 圆半径 → 正方形边长
    }
};

// ============================================================
// 测试
// ============================================================
// int main() {
//     Circle circle(5);                      // 半径 5 的圆
//     CircleToSquareAdapter adapter(circle); // 用转换插头包住它

//     SquareHole hole(12);                   // 边长 12 的方孔

//     // canFit(Square&) 接收 adapter：引用绑定不切片，virtual 动态绑定到适配器版本
//     // 适配器返回 2 * 5 = 10，10 <= 12 → 放得下
//     std::cout << (hole.canFit(adapter) ? "fits" : "does not fit") << std::endl;

//     return 0;
// }
