# ZeanUI - STM32 OLED 图形用户界面系统

## 📋 项目简介

ZeanUI 是一个基于 STM32F103 微控制器的轻量级图形用户界面（GUI）系统，专为 SSD1306 OLED 显示屏设计。该系统提供了窗口管理、菜单导航、文本显示和图形绘制等核心功能，适用于嵌入式设备的用户界面开发。

### 主要特性

- ✨ **窗口管理系统**：支持多窗口切换和管理
- 🎯 **菜单系统**：提供层次化菜单导航功能
- 🖼️ **图形绘制**：支持像素级绘图操作
- 📝 **文本显示**：内置字体支持，提供文本框组件
- ⌨️ **按键输入**：支持多按键输入处理
- 🔧 **模块化设计**：清晰的代码结构，易于扩展和维护
- 📡 **调试支持**：集成 UART 调试输出功能

---

## 🛠️ 硬件要求

### 主控芯片
- **MCU**: STM32F103 系列（Cortex-M3）
- **Flash**: 至少 128KB
- **RAM**: 至少 20KB

### 外设
- **显示屏**: SSD1306 驱动的 OLED 屏幕（SPI 接口）
- **按键**: 4 个独立按键（Key0-Key3）
- **调试**: UART1 串口用于调试输出

### 引脚分配

| 功能 | 引脚 | 说明 |
|------|------|------|
| SPI1 RES | PA3 | OLED 复位引脚 |
| SPI1 DC | PA4 | OLED 数据/命令选择 |
| Key0 | PB12 | 按键输入 0 |
| Key1 | PB13 | 按键输入 1 |
| Key2 | PB14 | 按键输入 2 |
| Key3 | PB15 | 按键输入 3 |

---
```
## 📁 项目结构

ZeanUI/
├── App/
│   └── UI/                              # UI 应用层
│       ├── Windows_Definition/          # 窗口定义
│       │   ├── FunctionNotFound/        # 功能未找到窗口
│       │   └── Menu/                    # 菜单窗口
│       │       ├── Game_Menu.c          # 游戏菜单
│       │       ├── Main_Menu.c          # 主菜单
│       │       └── Menu.h
│       ├── Font.c/h                     # 字体定义
│       ├── UI.c/h                       # UI 主接口
│       ├── UI_Core.c/h                  # UI 核心功能
│       ├── UI_Graphic.c/h               # 图形绘制
│       ├── UI_Menu.c/h                  # 菜单管理
│       ├── UI_Text_Box.c/h              # 文本框组件
│       └── UI_Window.c/h                # 窗口管理
│
├── Core/                                # STM32CubeMX 生成的核心代码
│   ├── Inc/                             # 头文件
│   └── Src/                             # 源文件
│       ├── main.c                       # 主程序入口
│       ├── stm32f1xx_it.c               # 中断服务程序
│       └── ...
│
├── Device/                              # 设备驱动层
│   ├── UART/                            # UART 配置
│   ├── key_device/                      # 按键驱动
│   └── ssd1306_device/                  # SSD1306 OLED 驱动
│
├── Drivers/                             # HAL 库和 CMSIS
│   ├── CMSIS/                           # ARM CMSIS 核心
│   └── STM32F1xx_HAL_Driver/            # STM32 HAL 驱动库
│
├── Module/                              # 功能模块
│   ├── Debug/                           # 调试模块
│   ├── Delay/                           # 延时模块
│   ├── OLED/                            # OLED 抽象层
│   └── Timer/                           # 定时器模块
│
├── Public/                              # 公共头文件
│   └── Public.h
│
├── cmake/                               # CMake 配置
│   ├── stm32cubemx/                     # STM32CubeMX 集成
│   ├── gcc-arm-none-eabi.cmake          # GCC 工具链配置
│   └── starm-clang.cmake                # CLang 工具链配置
│
├── CMakeLists.txt                       # CMake 主配置文件
├── CMakePresets.json                    # CMake 预设配置
├── STM32F103XX_FLASH.ld                 # 链接脚本
├── ZeanUI.ioc                           # STM32CubeMX 项目文件
└── startup_stm32f103xb.s                # 启动文件
```
---

## 🚀 快速开始

### 环境要求

- **CMake**: ≥ 3.22
- **编译工具链**: 
  - GCC ARM Embedded (gcc-arm-none-eabi) 或
  - ARM Compiler 6 (armclang)
- **IDE**（可选）: 
  - CLion（推荐，原生支持 CMake）
  - VS Code + CMake Tools 插件
  - STM32CubeIDE
- **调试工具**: ST-Link / J-Link

### 编译步骤

#### 1. 克隆项目
```aiignore
git clone <repository-url>
cd ZeanUI
```


#### 2. 配置 CMake

使用命令行：

```# 创建构建目录
mkdir build
cd build

# 配置项目（使用 GCC）
cmake .. -G "Ninja" -DCMAKE_TOOLCHAIN_FILE=../cmake/gcc-arm-none-eabi.cmake -DCMAKE_BUILD_TYPE=Debug

# 或使用 CLang
cmake .. -G "Ninja" -DCMAKE_TOOLCHAIN_FILE=../cmake/starm-clang.cmake -DCMAKE_BUILD_TYPE=Debug

使用 CLion：
- 打开项目根目录
- CLion 会自动识别 `CMakeLists.txt`
- 在 `File → Settings → Build, Execution, Deployment → CMake` 中配置工具链
```
#### 3. 编译项目

```# 编译
cmake --build .

# 或使用 Ninja
ninja

编译成功后，将在 `build/Debug/` 目录下生成 `ZeanUI.elf` 文件。
```
### 烧录固件

#### 使用 OpenOCD

```
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c "program build/Debug/ZeanUI.elf verify reset exit"
```
#### 使用 ST-Link Utility
```
ST-LINK_CLI -c SWD -P build/Debug/ZeanUI.elf -Rst -Run
```
#### 使用 pyocd
```
pyocd flash -t stm32f103rc build/Debug/ZeanUI.elf
```
---

## 💻 软件架构

### 系统初始化流程
```
graph TD
    A[系统启动] --> B[HAL_Init]
    B --> C[SystemClock_Config]
    C --> D[外设初始化]
    D --> E[MX_GPIO_Init]
    D --> F[MX_DMA_Init]
    D --> G[MX_SPI1_Init]
    D --> H[MX_TIM4_Init]
    D --> I[MX_USART1_UART_Init]
    D --> J[MX_TIM3_Init]
    E --> K[模块初始化]
    F --> K
    G --> K
    H --> K
    I --> K
    J --> K
    K --> L[Delay_Init]
    K --> M[Debug_Init]
    K --> N[UI_Init]
    L --> O[主循环]
    M --> O
    N --> O
    O --> P[UI_Task]
    P --> O
```
### UI 系统架构
```
graph LR
    A[UI_Task] --> B[窗口管理器]
    B --> C[当前活动窗口]
    C --> D[菜单窗口]
    C --> E[功能窗口]
    D --> F[主菜单]
    D --> G[游戏菜单]
    E --> H[功能未找到]
    B --> I[UI_Core]
    I --> J[图形绘制]
    I --> K[文本渲染]
    J --> L[SSD1306 驱动]
    K --> L
    M[按键输入] --> B
```
### 核心模块说明

#### 1. UI 窗口管理系统 (`UI_Window.c/h`)
```
窗口管理器负责管理多个窗口的生命周期和切换：

// 全局窗口管理器
extern Window_Manager_Type g_WindowManager;

// 窗口操作
void UI_Window_Init();
void UI_Window_Switch(Window_Type* window);
void UI_Window_Update();
```

#### 2. UI 核心功能 (`UI_Core.c/h`)

提供基础的绘图和更新功能：
```
void UI_Clear();                                          // 清空屏幕
void UI_Update();                                         // 更新显示
void UI_DrawPixel(...);                                   // 绘制像素点
```
#### 3. 菜单系统 (`UI_Menu.c/h`)

实现层次化菜单导航：

- **主菜单** (`Main_Menu.c`): 系统主菜单界面
- **游戏菜单** (`Game_Menu.c`): 游戏相关功能菜单

#### 4. 图形绘制 (`UI_Graphic.c/h`)

提供基础图形绘制功能：
- 像素绘制
- 线条绘制
- 矩形绘制
- 圆形绘制

#### 5. 文本显示 (`UI_Text_Box.c/h`, `Font.c/h`)

- 内置点阵字体
- 文本框组件
- 字符串渲染

#### 6. SSD1306 驱动 (`ssd1306.c/h`)

OLED 显示屏底层驱动：
```
void ssd1306_init();                    // 初始化 OLED
void ssd1306_clear();                   // 清屏
void ssd1306_write_cmd(uint8_t cmd);   // 写命令
void ssd1306_write_data(...);          // 写数据
void ssd1306_display_on/off();         // 显示开关
```
#### 7. 按键驱动 (`key.c/h`)

按键输入处理：
```
bool key_read(GPIO_TypeDef* key_port, uint16_t key_pin);
```
支持的按键：
- **Key0** (PB12): 确认/选择
- **Key1** (PB13): 向上/增加
- **Key2** (PB14): 向下/减少
- **Key3** (PB15): 返回/取消

#### 8. 调试模块 (`Debug.c/h`)

通过 UART1 提供调试输出功能，便于开发和故障排查。

---

## 🔧 配置说明

### 系统时钟配置

- **时钟源**: HSE (外部高速时钟)
- **PLL 倍频**: 9x
- **系统时钟**: 72 MHz
- **APB1**: 36 MHz (HCLK/2)
- **APB2**: 72 MHz (HCLK/1)

### DMA 配置

使用 DMA 加速 SPI 数据传输，提高 OLED 刷新效率。

### 定时器配置

- **TIM3**: 用于系统延时和任务调度
- **TIM4**: 用于其他定时功能

### UART 配置

- **UART1**: 调试输出，波特率根据 `uart_config.c` 配置

---

## 📖 使用示例

### 创建新窗口
```
#include "UI_Text_Box.h"
#include "UI_Window.h"


Title_type Title_Test;
Window_Frame_Type Window_Frame_Test;
Window_Type Window_Test;

void Test_window_body(uint8_t x, uint8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy) {
    UI_DrawString(x, y, window_startx, window_starty, window_endx, window_endy, (const uint8_t *)"Hello World", &Font_6x8, 0);
}

void Window_Test_Init() {
    Title_Test.text = "Test";
    Title_Test.font = &Font_6x8;
    Window_Frame_Test.start_x = 0;
    Window_Frame_Test.start_y = 0;
    Window_Frame_Test.width = 128;
    Window_Frame_Test.height = 64;
    Window_Frame_Test.title = &Title_Test;
    Window_Test.frame = &Window_Frame_Test;
    Window_Test.body_function = Test_window_body;
}
```
### 添加到窗口栈
```
#include "UI.h"
#include "UI_Core.h"
#include "UI_Window.h"
#include "Menu.h"
#include "FunctionNotFound.h"
#include "Test_Window.h"   //<-------------------此处引入刚才创建的窗口文件

Window_Manager_Type g_WindowManager;


// 初始化函数
void UI_Init() {
    WM_Init(&g_WindowManager);  // 初始化窗口管理器
    Window_FuncNotFound_Init();
    Window_MainMenu_Init();
    Window_GameMenu_Init();
    Window_Test_Init();    //<-------------------此处初始化刚才创建的窗口
    // 压入主菜单窗口（应该先进入主菜单）
    WM_Push(&g_WindowManager, &Window_MainMenu);
}

// 运行函数 - 只有一个主循环！
void UI_Task() {
    // 更新当前窗口（处理按键、绘制等）
    WM_Update(&g_WindowManager);
}
```
---

## 🐛 调试技巧

### 启用调试输出
```
#include "Debug.h"

// 在需要调试的地方
Debug_Printf("Value: %d\n", value);
```
### 常见问题

#### 1. OLED 不显示

- 检查 SPI1 连接是否正确
- 确认 PA3 (RES) 和 PA4 (DC) 引脚配置
- 检查 `ssd1306_init()` 是否成功执行
- 是否初始化Delay

#### 2. 按键无响应

- 检查 PB12-PB15 引脚连接
- 确认按键接地是否正常
- 验证 `key_read()` 返回值

#### 3. 编译错误

- 确认工具链路径已添加到系统环境变量
- 检查 CMake 版本是否 ≥ 3.22
- 清理构建目录后重新编译：`rm -rf build && mkdir build && cd build`

---

## 📝 开发规范

### 代码风格

- 遵循 STM32 HAL 库命名规范
- 使用驼峰命名法（CamelCase）
- 头文件使用防重复包含宏

### 文件组织

- 每个模块包含 `.c` 和 `.h` 文件
- 相关功能归类到同一目录
- 保持目录结构清晰

### 注释规范

- 函数头部添加功能说明
- 复杂逻辑添加行内注释
- 使用 Doxygen 格式（可选）

---

## 🔗 相关资源

- [STM32F103 参考手册](https://www.st.com/resource/en/reference_manual/cd00171190.pdf)
- [SSD1306 数据手册](https://cdn-shop.adafruit.com/datasheets/SSD1306.pdf)
- [STM32 HAL 库文档](https://www.st.com/en/embedded-software/stm32cube-f1.html)
- [CMake 官方文档](https://cmake.org/documentation/)

---

## 📄 许可证

本项目基于 STMicroelectronics 提供的许可条款。详细信息请参阅项目中的 LICENSE 文件。

---

## 👥 贡献指南

欢迎提交 Issue 和 Pull Request！

1. Fork 本仓库
2. 创建特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 开启 Pull Request

---

## 📮 联系方式

如有问题或建议，请通过以下方式联系：

- 提交 GitHub Issue
- 发送邮件至项目维护者
- **邮箱**: yunshistar1314520@163.com
---

## 🌟 致谢

感谢以下开源项目和技术：

- STMicroelectronics STM32CubeMX
- ARM CMSIS
- STM32 HAL Driver
- [biilbili博主 Keysking](https://space.bilibili.com/6100925?spm_id_from=333.337.0.0)
---

**最后更新时间**: 2026-04-11
**版本**: v1.0.0
---

<div align="center">

**如果这个项目对你有帮助，请给一个 ⭐ Star！**

Made with ❤️ by Zean

</div>