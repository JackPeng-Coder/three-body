#include <iostream>
#include <graphics.h>
#include <time.h>
#include <windows.h>
#include <chrono>
#include <vector>
#include <cmath>

struct vector2 {
    double x;
    double y;

	// 向量运算

    vector2 operator+ (const vector2& other) const {
        return { x + other.x, y + other.y };
    }

    vector2 operator- (const vector2& other) const {
        return { x - other.x, y - other.y };
    }

    vector2 operator* (double scalar) const {
        return { x * scalar, y * scalar };
    }

    vector2 operator/ (double scalar) const {
        return { x / scalar, y / scalar };
    }

    double length() const {
        return sqrt(x * x + y * y);
    }

    vector2 normalize() const {
        double len = length();
        if (len == 0) return {0, 0};
        return { x / len, y / len };
    }
};

struct vector3 {
    double x;
    double y;
    double z;

	// 向量运算

    vector3 operator+ (const vector3& other) const {
        return { x + other.x, y + other.y, z + other.z };
    }

    vector3 operator- (const vector3& other) const {
        return { x - other.x, y - other.y, z - other.z };
    }

    vector3 operator* (double scalar) const {
        return { x * scalar, y * scalar, z * scalar };
    }

    vector3 operator/ (double scalar) const {
        return { x / scalar, y / scalar, z / scalar };
    }

    double length() const {
        return sqrt(x * x + y * y + z * z);
    }

    vector3 normalize() const {
        double len = length();
        if (len == 0) return {0, 0, 0};
        return { x / len, y / len, z / len };
	}
};

vector2 project(const vector3& v3, double screenWidth, double screenHeight, double fov, double viewerDistance) {
    double factor = fov / (viewerDistance + v3.z);
    double x2d = v3.x * factor + screenWidth / 2;
    double y2d = -v3.y * factor + screenHeight / 2; // Y轴向下为正
    return { x2d, y2d };
}

struct planet {
    vector3 position;
    double radius;
	COLORREF color;

	vector3 velocity;
	vector3 acceleration;

    void update(double deltaTime) {
        position = position + velocity * deltaTime;
        velocity = velocity + acceleration * deltaTime;
	}

    void draw(double screenWidth, double screenHeight, double fov, double viewerDistance) {
        vector2 projectedPos = project(position, screenWidth, screenHeight, fov, viewerDistance);
        setfillcolor(color);
        fillcircle((int)projectedPos.x, (int)projectedPos.y, (int)(radius * (fov / (viewerDistance + position.z))));
	}
};

int main() {

    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	// 无边框全屏窗口
    initgraph(screenWidth, screenHeight);
    HWND hwnd = GetHWnd();
    SetWindowLongPtr(hwnd, GWL_STYLE, WS_POPUP);
    SetWindowPos(hwnd, 0, 0, 0, screenWidth, screenHeight, SWP_SHOWWINDOW);

    setlinecolor(BLACK);
    BeginBatchDraw();

    // 使用高精度时钟
    std::chrono::high_resolution_clock::time_point lastTime = std::chrono::high_resolution_clock::now();
    double deltaTime = 0;
    double cx = screenWidth / 2;
    double cy = screenHeight / 2;
	double radius = 50;

	std::vector<planet> planets;
	planets.push_back({ {0, 0, 500}, 20, RED, {0, 0, 0}, {0, 0, 0} }); // 示例恒星

    while (true) {
        // 使用高精度计时，计算本帧耗时
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> frameDur = now - lastTime;
        deltaTime = frameDur.count();
        lastTime = now;

        cleardevice();

        // 渲染逻辑

        for (auto& planet : planets) {
            planet.update(deltaTime);
            planet.draw(screenWidth, screenHeight, 500, 1000);
        }

        FlushBatchDraw();

		// 退出条件
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
            break;
        } else if ((GetAsyncKeyState(VK_F4) & 0x8000) && (GetAsyncKeyState(VK_MENU) & 0x8000)) {
            break;
		}
    }

    //EndBatchDraw();
    //closegraph();
    return 0;
}