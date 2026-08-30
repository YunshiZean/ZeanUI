<div align="center">

# Zean_UI

**A lightweight windowed UI library for STM32 + SSD1306**

Statically allocated · No dynamic memory · No RTOS required

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-STM32F103-blue.svg)](https://www.st.com/en/microcontrollers-microprocessors/stm32f103.html)
[![Version](https://img.shields.io/badge/version-2.0-green.svg)](#)
[![Build](https://img.shields.io/badge/build-CMake%20%2B%20Ninja-orange.svg)](#5-building-and-flashing)

[简体中文](README.md) · **English**

</div>

---

## What this repository is

**The repository as a whole is a ready-to-build example project.** The library itself is the [`Zean_UI/`](Zean_UI/) subdirectory.

| What you want | Where to look |
|---|---|
| How to use the library | This document + the [`Zean_UI/`](Zean_UI/) directory |
| What it looks like, what it can draw | `App/ Module/ Device/ Public/` in the repo root — that's the example |
| Just take it and go | Copy the whole [`Zean_UI/`](Zean_UI/) directory into your project |

In short: **`Zean_UI/` is what you take; everything else is what you copy from.**

There is exactly one meaningful difference between the two — the library's `UI_Init()` pushes no initial window (the screen stays blank, which is expected), while the example's `UI_Init()` pushes a main menu. What the menu looks like and how keys are bound is entirely up to you; the example shows you how.

### Design stance

- **No dynamic allocation.** Windows, menu nodes and text boxes are all supplied by the caller as static variables; the library only manipulates pointers. Memory use is therefore known at compile time, and there is no heap fragmentation.
- **No assumption about screen size.** The application layer receives the drawable region as parameters and silently discards anything outside it, so the same code can draw into a window of any size.

---

## 1. Preview

> The example running on an STM32F103C8T6 with a 0.96" SSD1306: scroll the main menu, enter a submenu, go back.

<div align="center">

| Main menu | Game submenu | Function not found |
|:---:|:---:|:---:|
| <img src="docs/images/main_menu.jpg" width="260" alt="Main menu with Func1 selected in reverse video, followed by Func2 and Game menu"> | <img src="docs/images/game_menu.jpg" width="260" alt="Game submenu with game1 selected, followed by game2 and game3"> | <img src="docs/images/function_not_found.jpg" width="260" alt="A window titled Error! with the body text Function not found!"> |
| The selected item is highlighted in reverse video using 8x16; unselected items are indented in 6x8 | `WM_Push` enters the next level and the title follows the window | A placeholder window; Key3 calls `WM_Pop` to go back |

</div>

---

## 2. Layout and layering

Zean_UI splits "draw something on an OLED" into four layers — the higher up, the closer to your application; the lower down, the closer to the hardware. Take the whole thing, or just one layer.

```
Zean_UI/
├── App/UI/                     Application layer: windows, menus, graphics, text, fonts
│   ├── UI.c/h                  Library entry point (init + main-loop task)
│   ├── UI_Core.c/h             The single pixel sink and clipping test  ← port this
│   ├── UI_Graphic.c/h          Lines, circles, rectangles, bitmaps
│   ├── UI_Text_Box.c/h         Character → string → text box
│   ├── UI_Menu.c/h             Linked-list menu (cursor, scrolling, highlight)
│   ├── UI_Window.c/h           Window stack manager and window rendering
│   └── Font.c/h                6x8 and 8x16 bitmap fonts
│
├── Module/                     Module layer: device-independent interfaces for the app
│   ├── OLED.c/h                Shadow framebuffer (1024 bytes), per-pixel read/write
│   └── Debug.c/h               printf-style serial logging and command input
│
├── Device/                     Device layer: chip-specific drivers
│   ├── ssd1306_device/         SSD1306 command-level driver (SPI)
│   └── UART/                   USART1 DMA transfers with a transmit queue
│
└── public/                     Common layer: shared across layers
    └── Delay/                  Blocking precise delay based on TIM4
```

### The three common ways to use it

| What you want | What to do |
|---|---|
| Full window + menu UI | Take all of it, adapt `UI_Core.c` to your display |
| Just a graphics library | Take only `App/UI` and implement `UI_DrawPixel` yourself |
| Just the OLED driver | Take only `Device/ssd1306_device` + `Module/OLED` |

### Call chain

Strictly one-directional, top to bottom:

```
UI_Task
  └── WM_Update            (UI_Window)
        └── UI_DrawWindow
              ├── UI_DrawRect / UI_DrawString   (UI_Graphic / UI_Text_Box)
              └── body_function                 ← your window content callback
                    └── UI_DrawMenu, etc.       (UI_Menu)
                          └── UI_DrawPixel      (UI_Core)
                                └── OLED_DrawPixel   (Module/OLED, framebuffer only)
UI_Update
  └── OLED_Update          (Module/OLED, full-screen flush)
        └── ssd1306_write_data  (Device, SPI transfer)
```

Two side dependencies exist: `ssd1306` uses `Delay` for its reset timing and `Debug` for init logging.

### What belongs to the example only

The following is not part of the library. The example needed it to run, and you will need to provide your own equivalents:

| Path | Purpose |
|---|---|
| `App/UI/Windows_Definition/Menu/` | Main-menu and game-menu window definitions, including key navigation |
| `App/UI/Windows_Definition/FunctionNotFound/` | Placeholder window; the back key pops it |
| `Device/key_device/` | Key reading (`key_read`, with debounce) |
| `Module/Timer/` | TIM3-based FPS counter, printed over serial once per second |
| `Public/Public.h` | Global variable declarations (`FPS`) |

---

## 3. Hardware and resource usage

### The example's hardware

- **MCU**: STM32F103C8T6 (Cortex-M3, 64 KB Flash / 20 KB RAM)
- **Display**: SSD1306-driven 128×64 OLED over SPI
- **Keys**: 4 discrete push buttons
- **Debug**: USART1

### Pin assignment

| Function | Pin | Notes |
|---|---|---|
| SPI1 SCK | PA5 | OLED clock |
| SPI1 MOSI | PA7 | OLED data |
| SPI1_RES | PA3 | OLED reset |
| SPI1_DC | PA4 | Data/command select |
| Key0 | PB12 | Up |
| Key1 | PB13 | Down |
| Key2 | PB14 | Confirm / enter |
| Key3 | PB15 | Back / previous level |
| USART1 TX | PA9 | Debug output |
| USART1 RX | PA10 | Debug input |

> The key functions are bound by the **example** in files such as `Main_Menu.c`; they are not dictated by the library. The library never touches keys, so bind them however you like.

### Required peripherals

| Peripheral | Purpose | Configuration |
|---|---|---|
| SPI1 | Drives the SSD1306 | Master mode, 8-bit, with DMA |
| GPIO | `SPI1_DC` / `SPI1_RES` | Push-pull output; macro names must match CubeMX |
| TIM4 | Delay timebase | **Must be 1 MHz** (prescaler 71 at a 72 MHz core clock) |
| USART1 + DMA | Debug I/O | DMA receive + DMA transmit |
| TIM3 | *(example only)* FPS counter | Prescaler 719, period 65535, 1 ms interrupt |

If your hardware uses a CS line, uncomment the relevant GPIO code inside `write_cmd` / `write_data` in `ssd1306.c`.

### Clock configuration

HSE + PLL×9 → SYSCLK 72 MHz, APB1 36 MHz, APB2 72 MHz.

### Static memory usage

| Source | Size | Notes |
|---|---|---|
| `OLED.c` shadow framebuffer | 1024 B | 128 × 64 / 8; change the macros when changing displays |
| `uart_config.c` transmit queue | 528 B | `8 × (64 + 2)` |
| `uart_config.c` receive buffer | 10 B | Max single frame; small by default, enlarge as needed |
| `Debug.c` format buffer | 64 B | Same width as `UART1_TX_ITEM_SIZE` |
| `Font.c` font data | ~2.1 KB | `const`; lives in Flash, not RAM |

The window stack is fixed at 10 levels (`Window_Manager_Type.windows`). To go deeper, change both the array size and the bound checks in `WM_Init` / `WM_Push` in `UI_Window.c`.

---

## 4. Quick start

### 4.1 Add it to your build

Drop the whole `Zean_UI/` directory into your project and register both sources and include paths:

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

For serial logging, select the `Debug` build preset (CubeMX's CMake template already defines the `DEBUG` macro in Debug configurations), or define `DEBUG=1` manually. Otherwise `Debug_Printf` compiles to nothing.

> **Note**: do not repurpose the Debug module as a general serial communication library in Release builds.

> `Zean_UI/` is not yet wired into this repository's root `CMakeLists.txt` — the root build compiles the example's own copy of these files.

### 4.2 Initialization order

`Delay` must come before `UI` — the SSD1306 reset sequence depends on it, and getting the order wrong leaves the screen dark:

```c
MX_GPIO_Init();
MX_DMA_Init();
MX_SPI1_Init();
MX_TIM4_Init();
MX_USART1_UART_Init();

Delay_Init();   // 1. start the delay timebase first
Debug_Init();   // 2. then bring up logging
UI_Init();      // 3. initialize the UI last

while (1) {
    UI_Task();  // call periodically to drive redraws
}
```

### 4.3 Define your entry window

**The library ships no predefined screens** — `UI_Init` pushes nothing. If you don't push a window yourself, `UI_Task` finds an empty stack, draws nothing, and the screen stays blank.

```c
/* A window has three parts; all of them need static storage duration */
static Title_type        title  = { .text = (uint8_t *)"Hello", .font = &Font_6x8 };
static Window_Frame_Type frame  = { 0, 0, 128, 64, &title };
static Window_Type       window;

/* Body callback: x/y is the content origin, the four window_* args are the clip box */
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

Then add two lines to `UI_Init()`:

```c
My_Window_Init();
WM_Push(&g_WindowManager, &window);
```

For a menu with key navigation, copy [`App/UI/Windows_Definition/Menu/Main_Menu.c`](App/UI/Windows_Definition/Menu/Main_Menu.c).

---

## 5. Building and flashing

### Requirements

| Item | Requirement |
|---|---|
| CMake | ≥ 3.22 |
| Generator | Ninja |
| Toolchain | GCC ARM Embedded (`arm-none-eabi-gcc`) or ARM Clang |
| IDE (optional) | CLion / VS Code + CMake Tools / STM32CubeIDE |
| Programmer | ST-Link or J-Link |

> The toolchain paths in [`cmake/gcc-arm-none-eabi.cmake`](cmake/gcc-arm-none-eabi.cmake) are **absolute** and point at the author's machine. Change them to your own install location after cloning.

### Build

The repository ships CMake presets, so the shortest path is:

```bash
git clone https://github.com/YunshiZean/ZeanUI.git
cd ZeanUI

cmake --preset Debug
cmake --build --preset Debug
```

The output is `build/Debug/ZeanUI.elf`. Substitute `Release` for `Debug` for a release build (remember that `Debug_Printf` is a no-op there).

Specifying the toolchain manually:

```bash
cmake -B build -G Ninja \
      -DCMAKE_TOOLCHAIN_FILE=cmake/gcc-arm-none-eabi.cmake \
      -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

With CLion, open the repository root and it will pick up `CMakeLists.txt` automatically; choose a preset under `Settings → Build, Execution, Deployment → CMake`.

### Flash

```bash
# OpenOCD
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \
        -c "program build/Debug/ZeanUI.elf verify reset exit"

# pyOCD
pyocd flash -t stm32f103c8 build/Debug/ZeanUI.elf

# ST-Link CLI
ST-LINK_CLI -c SWD -P build/Debug/ZeanUI.elf -Rst -Run
```

---

## 6. Core concepts

### Window stack

`Window_Manager_Type` is a plain stack, at most 10 levels deep. `WM_Push` enters a screen, `WM_Pop` returns to the previous one, and only the top window is updated and drawn. Navigation is therefore just stack manipulation — there is no routing table and no state machine to configure.

### Window clipping

Every drawing function takes both a drawing origin (`x`, `y`) and a clip box (`window_startx/starty/endx/endy`). `UI_DrawPixel` in `UI_Core.c` is the only place that decides whether a pixel is inside the box; anything outside is discarded. This is why the library makes no assumption about screen size, and why porting to a different display means editing exactly one function.

### Menu

A menu is a doubly linked list of `TextBox_LinkList_Type` nodes, each pointing at a `UI_Text_Box_Type`. You allocate the nodes as static variables and wire `last` / `next` yourself. `UI_DrawMenu` reads `cursor` and `start_index` to decide which entry is highlighted and where the visible window into the list starts, scrolling as the cursor moves past either edge.

Each text box carries a `nextWindow` pointer, so "enter this item" is a `WM_Push` of that pointer — as in [`Main_Menu.c`](App/UI/Windows_Definition/Menu/Main_Menu.c).

### Two-level buffering

Drawing never touches the panel. `UI_DrawPixel` writes into the 1024-byte shadow framebuffer in `Module/OLED`, and only `UI_Update` / `OLED_Update` pushes the whole buffer out over SPI. Draw as much as you want per frame and flush once — there is no flicker and no partial-frame tearing.

---

## 7. API reference

### Entry point (`UI.h`)

| Function | Purpose |
|---|---|
| `void UI_Init(void)` | Initializes the OLED and the global window manager `g_WindowManager`. Push your entry window here. |
| `void UI_Task(void)` | Call periodically from the main loop; updates and redraws the top window. |

### Windows (`UI_Window.h`)

| Function | Purpose |
|---|---|
| `void WM_Init(Window_Manager_Type *wm)` | Resets the stack to empty |
| `void WM_Push(Window_Manager_Type *wm, Window_Type *window)` | Enters a window |
| `void WM_Pop(Window_Manager_Type *wm)` | Returns to the previous window |
| `Window_Type *WM_Current(Window_Manager_Type *wm)` | Current top window |
| `uint8_t WM_Depth(Window_Manager_Type *wm)` | Current stack depth |
| `void WM_Update(Window_Manager_Type *wm)` | Updates and redraws the top window |
| `void UI_DrawWindow(Window_Type *window)` | Draws frame, title, and body |

### Graphics (`UI_Graphic.h`)

`UI_DrawPixel` · `UI_DrawHLine` · `UI_DrawVLine` · `UI_DrawLine` · `UI_DrawCircle` · `UI_FillCircle` · `UI_DrawRect` · `UI_FillRect` · `UI_DrawBitmap`

All of them take a clip box and silently drop anything outside it.

### Text (`UI_Text_Box.h`)

| Function | Purpose |
|---|---|
| `void UI_DrawChar(...)` | A single character |
| `void UI_DrawString(...)` | A string, with an `inverse` flag for reverse video |
| `void UI_DrawTextBox(...)` | A text box, optionally framed with configurable padding |

### Menus (`UI_Menu.h`)

| Function | Purpose |
|---|---|
| `uint8_t LinkList_GetLength(TextBox_LinkList_Type *head)` | Item count |
| `void LinkList_AddNode(TextBox_LinkList_Type **head, TextBox_LinkList_Type *new_node)` | Appends a node |
| `void LinkList_RemoveNode(TextBox_LinkList_Type **head, TextBox_LinkList_Type *node)` | Removes a node |
| `TextBox_LinkList_Type *LinkList_GetNodeByIndex(TextBox_LinkList_Type *head, uint8_t index)` | Node lookup by index |
| `void UI_DrawMenu(..., const UI_Menu_Type *menu)` | Draws the menu with cursor and scrolling |

### Core (`UI_Core.h`)

| Function | Purpose |
|---|---|
| `void UI_Clear(void)` | Clears the shadow framebuffer |
| `void UI_Update(void)` | Flushes the framebuffer to the panel |
| `void UI_DrawPixel(...)` | The single pixel sink and clip test — **the porting hook** |

### Debug (`Debug.h`)

| Function | Purpose |
|---|---|
| `void Debug_Init(void)` | Starts UART reception |
| `HAL_StatusTypeDef Debug_Printf(const char *format, ...)` | printf-style log, max 64 bytes per frame |
| `bool Debug_Input_Check(void)` | Whether a complete frame has arrived |
| `bool Debug_Get_Message(char *buffer, uint16_t len)` | Copies the received frame out |

Compiles to nothing unless `DEBUG == 1`.

### Delay (`Delay.h`)

| Function | Purpose |
|---|---|
| `void Delay_Init(void)` | Starts TIM4 as the timebase |
| `void Delay_us(uint16_t us)` | Blocking microsecond delay |
| `void Delay_ms(uint16_t ms)` | Blocking millisecond delay |

Both are blocking and must not be called from an interrupt handler.

### Fonts (`Font.h`)

| Symbol | Purpose |
|---|---|
| `Font_6x8` | Body font, for normal text and unselected menu items |
| `Font_8x16` | Title font, for window titles and the selected menu item |
| `uint8_t *Font_GetAdress(char c, const Font_Type *font)` | Returns the bitmap address for a character |

---

## 8. Porting guide

### To a different display

The library reaches the hardware through exactly one function, so a different panel means rewriting one body:

```c
/* UI_Core.c */
void UI_DrawPixel(...) {
    if (x > window_endx || y > window_endy || x < window_startx || y < window_starty) return;
    /* your pixel write */
}
```

If you keep this library's `Module/OLED`, also update `OLED_MAX_X` / `OLED_MAX_Y` / `GRAM_SIZE` in `OLED.c`, along with the page/bit offset arithmetic.

### To a different MCU

Four places need attention:

1. The four low-level functions in `ssd1306.c`: `ssd1306_write` (SPI transfer), `ssd1306_write_cmd`, `ssd1306_write_data`, `ssd1306_delay`
2. The timebase behind `Delay.c`, or swap it for your platform's own delay
3. The DMA transfers in `uart_config.c`, or replace the whole file with your own serial driver
4. The pin macros (`SPI1_RES_*`, `SPI1_DC_*`) — they come from CubeMX and must match your own labels

### Image is flipped

Segment remap `0xA1` and COM scan direction `0xC8` in `ssd1306_init` control orientation. Change them to `0xA0` / `0xC0` to undo the horizontal and vertical flip respectively, matching how your module is wired.

---

## 9. FAQ

**Screen is completely dark**
1. Did you call `Delay_Init()`, and before `UI_Init()`? The SSD1306 reset sequence depends on it.
2. Did you `WM_Push` an entry window? The library's `UI_Init` will not do it for you, and `UI_Task` draws nothing on an empty stack.
3. Is the TIM4 prescaler 71 (i.e. 1 MHz)? A wrong timebase makes the reset pulse too short.
4. Check the SPI1 wiring and that the `SPI1_RES` / `SPI1_DC` macro names match CubeMX.

**Image is flipped horizontally or vertically** → see "Image is flipped" above.

**Keys do nothing** → the example uses PB12–PB15. `key_read` treats a key as **active-low** (pressed = pulled to ground) and **blocks until the key is released** before returning `true`. Check the wiring and pull-up configuration. The library itself does not handle keys.

**No serial output** → is the build preset `Debug`? `Debug_Printf` is a no-op in Release.

**Build can't find the compiler** → the toolchain paths in [`cmake/gcc-arm-none-eabi.cmake`](cmake/gcc-arm-none-eabi.cmake) are absolute paths on the author's machine; change them to yours.

---

## 10. Known limitations

These are accurate statements about the current version rather than a list of bugs awaiting fixes, but they are worth knowing before you commit:

- **Printable ASCII only** (0x20–0x7E); there is no CJK font. Adding a font means declaring the array in `Font.h`, defining a `Font_Type` instance, and adding a branch for its height to the `switch` in `Font_GetAdress`.
- **`UI_DrawMenu` declares `menu` as `const` but modifies it anyway** — while drawing it temporarily rewrites each node's `font` and `inverse`, and adjusts `cursor` and `start_index` as needed.
- **Serial reception is single-buffered** (`UART1_RX_BUFFER_SIZE` is only 10 bytes); the application must consume a frame before the next one arrives or it will be overwritten.
- **`Delay_us` / `Delay_ms` block**, spinning the CPU, and must not be used inside an interrupt.
- **`UI_Core.h` does not include `<stdint.h>` itself**; the includer must pull it in first.
- **`Font.c` produces a pointer type mismatch warning** when initializing the `.font` member of its `Font_Type` instances (`const uint8_t (*)[6]` assigned to `const uint8_t *`). It works correctly but the compiler will complain.
- **`Zean_UI/` is not yet wired into the root `CMakeLists.txt`**; add it as described in section 4.

---

## 11. License

Released under the [MIT License](LICENSE).

**The only mandatory obligation is attribution.** As long as you keep the notice, you may freely use, modify and distribute this project — including in closed-source and commercial products — free of charge and without asking permission.

Keep the following in any one of: your source files, a bundled `LICENSE` file, your documentation, or an "About" screen.

```
This product includes Zean_UI
Copyright (c) 2026 Zean (YunshiZean)
https://github.com/YunshiZean/ZeanUI
Licensed under the MIT License
```

This repository also contains STM32CubeMX-generated code and the STM32 HAL library from STMicroelectronics; those parts are governed by their own license terms, found in the LICENSE files under [`Drivers/`](Drivers/).

---

## 12. Contributing

Issues and pull requests are welcome.

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push the branch (`git push origin feature/AmazingFeature`)
5. Open a pull request

Please match the existing style: Doxygen-style file and function headers, paired `.c`/`.h` per module, and no dynamic memory allocation.

---

## 13. Resources

- [STM32F103 reference manual](https://www.st.com/resource/en/reference_manual/cd00171190.pdf)
- [SSD1306 datasheet](https://cdn-shop.adafruit.com/datasheets/SSD1306.pdf)
- [STM32CubeF1 firmware package](https://www.st.com/en/embedded-software/stm32cube-f1.html)
- [CMake documentation](https://cmake.org/documentation/)

---

## 14. Acknowledgements

- STMicroelectronics — STM32CubeMX, the HAL library, CMSIS
- [Bilibili creator Keysking](https://space.bilibili.com/6100925) — whose tutorials inspired much of this project

---

<div align="center">

**Version** 2.0 · **Updated** 2026/08/30 · **Author** Zean

Contact: [GitHub Issues](https://github.com/YunshiZean/ZeanUI/issues) · yunshistar1314520@163.com

**If this project helped you, please leave a ⭐ Star!**

Made with ❤️ by Zean

</div>


