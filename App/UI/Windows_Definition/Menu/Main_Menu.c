/**
 * @file       : Main_Menu.c
 * @brief      : 主菜单窗口定义与实现
 * @author     : Zean
 * @date       : 2026/04/11
 * @version    : 1.0
 * @note       :
 *               本文件定义了主菜单窗口（MainMenu）。
 *               包含菜单项初始化、按键导航逻辑及窗口绘制功能。
 *               支持通过方向键切换选项，确认键进入子功能。
 */
#include <stdint.h>

#include "key.h"
#include "UI.h"
#include "UI_Menu.h"
#include "UI_Text_Box.h"
#include "FunctionNotFound.h"
#include "Menu.h"

// 将不变的字符串常量放在Flash中，以节省RAM空间
static const uint8_t Func1_Text[] = "Func1";
static const uint8_t Func2_Text[] = "Func2";
static const uint8_t Func3_Text[] = "Game menu";
static const uint8_t Func4_Text[] = "Func4";
static const uint8_t Func5_Text[] = "Func5";
static const uint8_t Func6_Text[] = "Func6";

// 文本框对象数组
UI_Text_Box_Type Func1_textbox, Func2_textbox, Func3_textbox, Func4_textbox, Func5_textbox, Func6_textbox;
// 链表节点对象数组，用于构建菜单项链表
TextBox_LinkList_Type Func1, Func2, Func3, Func4, Func5, Func6;
// 主菜单控制结构体
UI_Menu_Type MainMenu;
// 主菜单标题结构体
Title_type Title_MainMenu;
// 主菜单窗口框架结构体
Window_Frame_Type Window_Frame_MainMenu;
// 主菜单窗口对象
Window_Type Window_MainMenu;

/**
 * @brief 主菜单窗口的主体处理函数
 * @param x 窗口起始X坐标
 * @param y 窗口起始Y坐标
 * @param window_startx 窗口内容区域起始X
 * @param window_starty 窗口内容区域起始Y
 * @param window_endx 窗口内容区域结束X
 * @param window_endy 窗口内容区域结束Y
 * @note 处理按键输入并刷新菜单显示
 */
void Window_MainMenu_body(uint8_t x, uint8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy) {
    // 处理按键输入：Key1向下导航，Key0向上导航
    if (key_read(Key1_GPIO_Port, Key1_Pin)) {
        MainMenu.cursor++;
    } else if (key_read(Key0_GPIO_Port, Key0_Pin)) {
        if (MainMenu.cursor > 0) {
            MainMenu.cursor--;
        }
    }

    // 按Key2进入选中的功能
    if (key_read(Key2_GPIO_Port, Key2_Pin)) {
        // 获取当前光标位置的链表节点
        TextBox_LinkList_Type *currentNode = LinkList_GetNodeByIndex(MainMenu.LinkList, MainMenu.cursor);
        // 检查节点有效性及是否存在下一个窗口
        if (currentNode != NULL && currentNode->text_box != NULL && currentNode->text_box->nextWindow != NULL) {
            // 压入下一个窗口到窗口管理器栈中
            WM_Push(&g_WindowManager, currentNode->text_box->nextWindow);
        }
    }

    // 绘制菜单界面
    UI_DrawMenu(x, y, window_startx, window_starty, window_endx, window_endy, &MainMenu);
}

/**
 * @brief 主菜单窗口初始化函数
 * @note 配置菜单项文本、字体、链接关系及窗口属性
 */
void Window_MainMenu_Init() {
    // --- 初始化 Func1 菜单项 ---
    Func1_textbox.text = Func1_Text;
    Func1_textbox.font = &Font_6x8;
    Func1_textbox.frame = 1;
    Func1_textbox.interval = 1;
    Func1_textbox.nextWindow = &Window_FuncNotFound; // 指向功能未找到窗口
    Func1_textbox.inverse = 0;
    Func1.text_box = &Func1_textbox;
    Func1.last = NULL; // 首节点无前驱
    Func1.next = &Func2;

    // --- 初始化 Func2 菜单项 ---
    Func2_textbox.text = Func2_Text;
    Func2_textbox.font = &Font_6x8;
    Func2_textbox.frame = 1;
    Func2_textbox.interval = 1;
    Func2_textbox.nextWindow = &Window_FuncNotFound;
    Func2_textbox.inverse = 0;
    Func2.text_box = &Func2_textbox;
    Func2.last = &Func1;
    Func2.next = &Func3;

    // --- 初始化 Func3 菜单项 (Game Menu) ---
    Func3_textbox.text = Func3_Text;
    Func3_textbox.font = &Font_6x8;
    Func3_textbox.frame = 1;
    Func3_textbox.interval = 1;
    Func3_textbox.nextWindow = &Window_GameMenu; // 指向游戏菜单窗口
    Func3_textbox.inverse = 0;
    Func3.text_box = &Func3_textbox;
    Func3.last = &Func2;
    Func3.next = &Func4;

    // --- 初始化 Func4 菜单项 ---
    Func4_textbox.text = Func4_Text;
    Func4_textbox.font = &Font_6x8;
    Func4_textbox.frame = 1;
    Func4_textbox.interval = 1;
    Func4_textbox.nextWindow = &Window_FuncNotFound;
    Func4_textbox.inverse = 0;
    Func4.text_box = &Func4_textbox;
    Func4.last = &Func3;
    Func4.next = &Func5;

    // --- 初始化 Func5 菜单项 ---
    Func5_textbox.text = Func5_Text;
    Func5_textbox.font = &Font_6x8;
    Func5_textbox.frame = 1;
    Func5_textbox.interval = 1;
    Func5_textbox.nextWindow = &Window_FuncNotFound;
    Func5_textbox.inverse = 0;
    Func5.text_box = &Func5_textbox;
    Func5.last = &Func4;
    Func5.next = &Func6;

    // --- 初始化 Func6 菜单项 ---
    Func6_textbox.text = Func6_Text;
    Func6_textbox.font = &Font_6x8;
    Func6_textbox.frame = 1;
    Func6_textbox.interval = 1;
    Func6_textbox.nextWindow = &Window_FuncNotFound;
    Func6_textbox.inverse = 0;
    Func6.text_box = &Func6_textbox;
    Func6.last = &Func5;
    // Func6.next 默认为 NULL，作为尾节点

    // --- 初始化主菜单控制器 ---
    MainMenu.cursor = 0;      // 初始光标位置
    MainMenu.start_index = 0; // 初始显示起始索引
    MainMenu.LinkList = &Func1; // 链表头指针

    // --- 初始化窗口标题 ---
    Title_MainMenu.text = "Main menu";
    Title_MainMenu.font = &Font_6x8;

    // --- 初始化窗口框架 ---
    Window_Frame_MainMenu.start_x = 0;
    Window_Frame_MainMenu.start_y = 0;
    Window_Frame_MainMenu.width = 128;
    Window_Frame_MainMenu.height = 64;
    Window_Frame_MainMenu.title = &Title_MainMenu;

    // --- 关联窗口对象 ---
    Window_MainMenu.frame = &Window_Frame_MainMenu;
    Window_MainMenu.body_function = Window_MainMenu_body;
}