# Zean_UI

一个面向 STM32 + SSD1306 的轻量级窗口 UI 库，纯静态内存、无动态分配、无操作系统依赖。

- **版本**：2.0
- **更新日期**：2026/08/30
- **作者**：Zean

---

## 一、这个库是什么

Zean_UI 把"往 OLED 上画东西"这件事拆成了四层，越往上越贴近业务，越往下越贴近硬件。
你可以整包拿走，也可以只取其中一层。

最常见的三种用法：

| 你想要的 | 该怎么做 |
|---|---|
| 完整的窗口 + 菜单 UI | 全部拿走，改 `UI_Core.c` 对接你的屏幕 |
| 只要一个图形库 | 只拿 `App/UI`，自己实现 `UI_DrawPixel` |
| 只要 OLED 驱动 | 只拿 `Device/ssd1306_device` + `Module/OLED` |

设计上的两个基本取向：

- **不做动态内存分配**。窗口、菜单节点、文本框全部由使用者以静态变量提供，本库只操作指针。
- **不假设屏幕尺寸**。应用层把可绘制区域作为参数传入，超出部分自动丢弃，因此同一套代码能画在任意大小的窗口里。

---

## 二、目录结构与分层

```
Zean_UI/
├── App/UI/                     应用层：窗口、菜单、图形、文本、字库
│   ├── UI.c/h                  库总入口（初始化 + 主循环任务）
│   ├── UI_Core.c/h             唯一的像素落点与裁剪判定 ← 移植改这里
│   ├── UI_Graphic.c/h          线、圆、矩形、位图
│   ├── UI_Text_Box.c/h         字符 → 字符串 → 文本框
│   ├── UI_Menu.c/h             链表菜单（光标、滚动、高亮）
│   ├── UI_Window.c/h           窗口栈管理器与窗口绘制
│   └── Font.c/h                6x8 与 8x16 点阵字库
│
├── Module/                     模块层：为应用层提供设备无关接口
│   ├── OLED.c/h                影子显存（1024 字节），按像素读写
│   └── Debug.c/h               printf 风格串口日志与命令接收
│
├── Device/                     设备层：具体芯片驱动
│   ├── ssd1306_device/         SSD1306 命令级驱动（SPI）
│   └── UART/                   USART1 的 DMA 收发与发送队列
│
└── public/                     公共层：跨层共用
    └── Delay/                  基于 TIM4 的阻塞式精确延时
```

调用链自上而下是单向的：

```
UI_Task
  └── WM_Update            (UI_Window)
        └── UI_DrawWindow
              ├── UI_DrawRect / UI_DrawString   (UI_Graphic / UI_Text_Box)
              └── body_function                 ← 你的窗口内容回调
                    └── UI_DrawMenu 等          (UI_Menu)
                          └── UI_DrawPixel      (UI_Core)
                                └── OLED_DrawPixel   (Module/OLED，只写显存)
UI_Update
  └── OLED_Update          (Module/OLED，整屏刷新)
        └── ssd1306_write_data  (Device，SPI 传输)
```

另有两条旁路依赖：`ssd1306` 使用 `Delay` 完成复位时序、使用 `Debug` 输出初始化日志。

---

## 三、硬件与资源占用

### 依赖的外设

| 外设 | 用途 | 配置要求 |
|---|---|---|
| SPI1 | 驱动 SSD1306 | 主机模式，8 位 |
| GPIO | `SPI1_DC` / `SPI1_RES` | 推挽输出，宏名需与 CubeMX 一致 |
| TIM4 | 延时时基 | **必须配为 1MHz**（72MHz 主频下预分频取 71）|
| USART1 + DMA | 调试收发 | DMA 收 + DMA 发 |

若硬件使用 CS 片选，需取消 `ssd1306.c` 中 `write_cmd` / `write_data` 内相关 GPIO 代码的注释。

### 静态内存占用

| 来源 | 大小 | 说明 |
|---|---|---|
| `OLED.c` 影子显存 | 1024 B | 128 × 64 / 8，换屏需同步改宏 |
| `uart_config.c` 发送队列 | 528 B | `8 × (64 + 2)` |
| `uart_config.c` 接收缓冲 | 10 B | 单帧上限，偏小，按需调大 |
| `Debug.c` 格式化缓冲 | 64 B | 与 `UART1_TX_ITEM_SIZE` 等宽 |
| `Font.c` 字库 | 约 2.1 KB | 常量，占 Flash 不占 RAM |

窗口栈固定 10 层（`Window_Manager_Type.windows`），层级不够时需同时修改数组大小与 `UI_Window.c` 中 `WM_Init` / `WM_Push` 的判定常量。

---

## 四、快速开始

### 1. 加入编译

把 `Zean_UI/` 整个目录加入工程，源文件与头文件路径都要补全：

```cmake
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
        Zean_UI/App/UI/UI.c
        Zean_UI/App/UI/UI_Core.c
        Zean_UI/App/UI/UI_Graphic.c
        Zean_UI/App/UI/UI_Text_Box.c
        Zean_UI/App/UI/UI_Menu.c
        Zean_UI/App/UI/UI_Window.c
        Zean_UI/App/UI/Font.c
        Zean_UI/Module/OLED/OLED.c
        Zean_UI/Module/Debug/Debug.c
        Zean_UI/Device/ssd1306_device/ssd1306.c
        Zean_UI/Device/UART/uart_config.c
        Zean_UI/public/Delay/Delay.c
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
        Zean_UI/App/UI
        Zean_UI/Module/OLED
        Zean_UI/Module/Debug
        Zean_UI/Device/ssd1306_device
        Zean_UI/Device/UART
        Zean_UI/public/Delay
)
```

需要串口日志时再加上宏定义 `DEBUG=1`，或是将编译的配置预设改为`Debug`，否则 `Debug_Printf` 是空实现。另外，禁止将Debug库当做Release时的串口通讯库使用！

### 2. 初始化顺序

`Delay` 必须早于 `UI`——SSD1306 的复位时序依赖它，顺序错了屏幕不亮：

```c
MX_GPIO_Init();
MX_DMA_Init();
MX_SPI1_Init();
MX_TIM4_Init();
MX_USART1_UART_Init();

Delay_Init();   // 1. 先启动延时时基
Debug_Init();   // 2. 再开日志
UI_Init();      // 3. 最后初始化 UI

while (1) {
    UI_Task();  // 周期调用，驱动重绘
}
```

### 3. 定义你的入口窗口

**本库不预设任何界面**，`UI_Init` 里没有压入初始窗口。若不自己压栈，`UI_Task` 会因窗口栈为空而什么都不画，屏幕保持空白。

```c
/* 窗口的三个组成部分，注意都要是静态生命周期 */
static Title_type        title  = { .text = (uint8_t *)"Hello", .font = &Font_6x8 };
static Window_Frame_Type frame  = { 0, 0, 128, 64, &title };
static Window_Type       window;

/* 主体内容回调：x/y 是内容区起点，四个 window_* 是裁剪范围 */
static void my_body(uint8_t x, uint8_t y,
                    uint8_t window_startx, uint8_t window_starty,
                    uint8_t window_endx,   uint8_t window_endy)
{
    UI_DrawString(x, y, window_startx, window_starty, window_endx, window_endy,
                  (const uint8_t *)"Zean UI 2.0", &Font_6x8, 0);
}

void My_Window_Init(void)
{
    window.frame         = &frame;
    window.body_function = my_body;
}
```

然后在 `UI_Init()` 中补上两行：

```c
My_Window_Init();
WM_Push(&g_WindowManager, &window);
```

---

## 五、核心概念

### 窗口栈

窗口以栈管理，栈顶即当前活动窗口。`WM_Push` 进入子界面、`WM_Pop` 返回上一级，天然构成界面的前进与后退。栈满时 Push 被忽略、栈空时 Pop 被忽略，都不会越界。

`UI_DrawWindow` 按 **边框 → 标题 → 分割线 → 主体** 的顺序绘制，每画完一层就把可绘制区域向内收缩，最后把收缩后的裁剪范围交给 `body_function`。所以窗口内容不需要关心自己会不会画出边框——越界的部分会被自动丢弃。

### 窗口裁剪

所有绘制接口都带 `window_startx / starty / endx / endy` 四个参数，构成一个闭区间矩形。判定统一收敛在 `UI_Core.c` 的 `UI_DrawPixel` 里。

起点坐标类型是 `int8_t`，允许传负值来表达"图形起点在窗口之外"，此时只绘制进入裁剪区的那部分。这也是滚动能实现的基础。

### 菜单

菜单是一条双向链表，`cursor` 指向当前选中项，`start_index` 指向可视区首项。绘制时选中项用 8x16 反色突出、未选中项用 6x8 缩进显示；当光标移出可视区，`start_index` 会自动调整实现滚动。

节点与文本框都由你以静态变量提供，本库不做任何 `malloc`，因此**节点的生命周期必须长于菜单本身**。完整的构建与遍历示例写在 `UI_Menu.h` 文件末尾。

### 两级缓冲

`OLED_DrawPixel` 与 `OLED_Clear` 只改影子显存，不产生任何 SPI 通信；必须调用 `OLED_Update` 才会把整屏 1024 字节一次性刷出去。`WM_Update` 已经把"清屏 → 绘制 → 刷新"打包好了，正常使用不需要手动调。

---

## 六、接口速查

### 入口（`UI.h`）

| 函数 | 说明 |
|---|---|
| `UI_Init()` | 初始化 OLED 与窗口管理器 |
| `UI_Task()` | 主循环中周期调用，驱动当前窗口重绘 |

### 窗口（`UI_Window.h`）

| 函数 | 说明 |
|---|---|
| `WM_Init(wm)` | 清空窗口栈 |
| `WM_Push(wm, window)` | 压入新窗口（进入子界面） |
| `WM_Pop(wm)` | 弹出当前窗口（返回上一级） |
| `WM_Current(wm)` | 取栈顶窗口，栈空返回 `NULL` |
| `WM_Depth(wm)` | 取当前栈深 |
| `WM_Update(wm)` | 清屏 + 绘制栈顶窗口 + 刷新 |

### 图形（`UI_Graphic.h`）

`UI_DrawHLine` / `UI_DrawVLine` / `UI_DrawLine`（Bresenham）/ `UI_DrawCircle` / `UI_FillCircle`（中点画圆 + 八分对称）/ `UI_DrawRect` / `UI_FillRect` / `UI_DrawBitmap`

### 文本（`UI_Text_Box.h`）

`UI_DrawChar` / `UI_DrawString` / `UI_DrawTextBox`

文本框尺寸规则：宽 = 文本长度 × 字宽 + 2 + 2 × `interval`，高 = 字高 + 2 + 2 × `interval`。

### 菜单（`UI_Menu.h`）

`LinkList_AddNode` / `LinkList_RemoveNode` / `LinkList_GetLength` / `LinkList_GetNodeByIndex` / `UI_DrawMenu`

### 调试（`Debug.h`）

| 函数 | 说明 |
|---|---|
| `Debug_Init()` | 初始化发送队列并启动 DMA 接收 |
| `Debug_Printf(fmt, ...)` | 异步日志，单条上限 64 字节，队列满返回 `HAL_BUSY` |
| `Debug_Input_Check()` | 查询有无新帧，不清标志 |
| `Debug_Get_Message(buf, len)` | 取回数据并清标志 |

---

## 七、移植指南

### 换一块屏幕

理想情况下只需改 `App/UI/UI_Core.c` 里的三个函数，把 `OLED_xxx` 换成目标平台接口，上层图形与控件代码完全不动：

```c
void UI_Clear(void)  { /* 你的清屏 */ }
void UI_Update(void) { /* 你的刷新 */ }
void UI_DrawPixel(...) {
    if (x > window_endx || y > window_endy || x < window_startx || y < window_starty) return;
    /* 你的像素写入 */
}
```

若沿用本库的 `Module/OLED`，还需同步修改 `OLED.c` 中的 `OLED_MAX_X` / `OLED_MAX_Y` / `GRAM_SIZE`，以及页/位偏移的换算方式。

### 换一个 MCU 平台

需要适配的落点：

1. `ssd1306.c` 的四个底层函数：`ssd1306_write`（SPI 发送）、`ssd1306_write_cmd`、`ssd1306_write_data`、`ssd1306_delay`
2. `Delay.c` 的时基来源，或直接改为平台自带的延时
3. `uart_config.c` 的 DMA 收发，或整体替换为你自己的串口驱动

### 画面方向不对

`ssd1306_init` 中的段重映射 `0xA1` 与 COM 扫描方向 `0xC8` 决定画面朝向，按模组实际接线调整这两条命令即可（改成 `0xA0` / `0xC0` 分别取消左右、上下翻转）。

---

## 八、已知限制

以下都是当前版本的真实状态，不是待修的 bug 清单，但用之前值得知道：

- **仅支持 ASCII 可见字符**（0x20 ~ 0x7E），无中文字库。新增字体需在 `Font.h` 声明数组、定义 `Font_Type` 实例，并在 `Font_GetAdress` 的 `switch` 中补充对应高度的分支。
- **`UI_DrawMenu` 的 `menu` 参数虽声明为 `const`，实际会被修改**——绘制过程中会临时改写节点的 `font` 与 `inverse`，并按需调整 `cursor` 与 `start_index`。
- **串口接收为单缓冲**（`UART1_RX_BUFFER_SIZE` 仅 10 字节），主程序需在下一帧到来前取走数据，否则被覆盖。
- **`Delay_us` / `Delay_ms` 是阻塞延时**，期间 CPU 空转，不应在中断中使用。
- **`UI_Core.h` 未自行包含 `<stdint.h>`**，包含方需确保在它之前已引入。
- **`Font.c` 中 `Font_Type` 实例的 `.font` 初始化存在指针类型不匹配警告**（`const uint8_t (*)[6]` 赋给 `const uint8_t *`），功能正常但编译会告警。
- 本库尚未接入工程根目录的 `CMakeLists.txt`，需按第四节自行添加。

---

## 九、许可

随主工程，详见根目录 `LICENSE`。
