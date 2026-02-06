---
name: snake-game-dev
description: Windows game development best practices for C++ and Win32 API
license: MIT
compatibility: opencode
metadata:
  category: game-development
  platform: windows
  language: cpp
---

## 用途
这个 skill 帮助开发 Windows 桌面游戏（特别是贪吃蛇类游戏），提供 C++ 和 Win32 API 的最佳实践。

## 使用场景
- 创建 Windows GUI 应用程序
- 处理游戏循环和定时器
- 实现键盘输入控制
- 绘制图形和文字
- 优化游戏性能
- 编译和打包 Windows 应用

## 最佳实践

### 1. 窗口创建
- 使用 `AdjustWindowRect` 计算准确的窗口尺寸
- 设置合适的窗口样式（`WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU`）
- 初始化 GDI 资源（画刷、画笔、字体）

### 2. 游戏循环
- 使用 `SetTimer` + `WM_TIMER` 代替 `Sleep`
- 定时器间隔建议 60-120ms（约 8-16 FPS）
- 使用 `InvalidateRect` 触发重绘

### 3. 输入处理
- 在 `WM_KEYDOWN` 中处理键盘输入
- 支持多种控制方式（WASD + 方向键）
- 防止反向移动（蛇不能直接掉头）

### 4. 图形绘制
- 在 `WM_PAINT` 中使用双缓冲避免闪烁
- 使用 `FillRect` 绘制实心图形
- 使用 `TextOut` 显示文字（注意 `strlen` 计算）

### 5. 编译选项
- 使用 `-mwindows` 隐藏控制台窗口
- 链接必要的库：`-lgdi32 -luser32`

## 代码模板

```cpp
// 基本游戏框架
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_TIMER:
            // 游戏逻辑更新
            return 0;
        case WM_PAINT:
            // 绘制游戏画面
            return 0;
        case WM_KEYDOWN:
            // 处理输入
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
```

## 常见模式

### 游戏状态管理
```cpp
enum GameState { MENU, PLAYING, PAUSED, GAME_OVER };
```

### 穿透边界
```cpp
if (x < 0) x = GRID_SIZE - 1;
if (x >= GRID_SIZE) x = 0;
```

### 添加音效
```cpp
Beep(1000, 100); // 频率(Hz), 持续时间(ms)
```

## 调试技巧
- 使用 `MessageBox` 显示调试信息
- 在菜单界面添加明显的测试元素（如红色矩形）验证渲染
- 使用 `InvalidateRect` 强制初始绘制

## 参考资源
- Win32 API 文档：https://docs.microsoft.com/en-us/windows/win32/
- GDI 绘图：https://docs.microsoft.com/en-us/windows/win32/gdi/gdi
