/**
 * @file       : Game_Menu.c
 * @brief      : 游戏菜单窗口定义与实现
 * @author     : Zean
 * @date       : 2026/04/11
 * @version    : 1.0
 * @note       :
 *               本文件定义了游戏选择菜单窗口（GameMenu）。
 *               包含菜单项初始化、按键导航逻辑及窗口绘制功能。
 *               支持通过方向键切换选项，确认键进入子功能，返回键退出当前窗口。
 */
#include <stdint.h>
#include "key.h"
#include "UI.h"
#include "UI_Menu.h"
#include "UI_Text_Box.h"
#include "FunctionNotFound.h"


//将不变的字符串常量放在Flash中
static const uint8_t Game1_Text[] = "game1";
static const uint8_t Game2_Text[] = "game2";
static const uint8_t Game3_Text[] = "game3";
static const uint8_t Game4_Text[] = "game4";


UI_Text_Box_Type Game1_textbox, Game2_textbox, Game3_textbox, Game4_textbox;
TextBox_LinkList_Type Game1, Game2, Game3, Game4;
UI_Menu_Type GameMenu;
Title_type Title_GameMenu;
Window_Frame_Type Window_Frame_GameMenu;
Window_Type Window_GameMenu;

/**
 * @brief 游戏菜单窗口的主体逻辑函数
 * @param x, y: 绘制起始坐标
 * @param window_startx, window_starty: 窗口左上角坐标
 * @param window_endx, window_endy: 窗口右下角坐标
 * @note 处理按键输入（上下导航、确认进入、返回退出）并刷新菜单显示
 */
void Window_GameMenu_body(uint8_t x, uint8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy) {
    // --- 按键处理逻辑 ---

    // Key1: 光标下移
    if (key_read(Key1_GPIO_Port, Key1_Pin)) {
        GameMenu.cursor++;
    }
    // Key0: 光标上移
    else if (key_read(Key0_GPIO_Port, Key0_Pin)) {
        if (GameMenu.cursor > 0) {
            GameMenu.cursor--;
        }
    }

    // Key2: 确认键，进入选中的子功能窗口
    if (key_read(Key2_GPIO_Port, Key2_Pin)) {
        // 根据当前光标位置获取对应的链表节点
        TextBox_LinkList_Type *currentNode = LinkList_GetNodeByIndex(GameMenu.LinkList, GameMenu.cursor);
        // 检查节点有效性及是否有下一窗口定义
        if (currentNode != NULL && currentNode->text_box != NULL && currentNode->text_box->nextWindow != NULL) {
            WM_Push(&g_WindowManager, currentNode->text_box->nextWindow);
        }
    }

    // Key3: 返回键，弹出当前窗口回到上一级
    if (key_read(Key3_GPIO_Port, Key3_Pin)) {
        WM_Pop(&g_WindowManager);  // 弹出当前窗口
        return;                    // 退出函数，不再执行后续绘制
    }

    // --- 界面绘制 ---
    // 根据当前状态绘制菜单
    UI_DrawMenu(x, y, window_startx, window_starty, window_endx, window_endy, &GameMenu);
}

/**
 * @brief 游戏菜单窗口初始化函数
 * @note 初始化菜单项文本框属性、链表关系以及窗口框架参数
 */
void Window_GameMenu_Init() {
    // --- 初始化 Game1-Game4 菜单项 ---
    // 使用数组批量管理文本框、链表节点和文本内容，便于循环初始化
    UI_Text_Box_Type* textBoxes[] = {&Game1_textbox, &Game2_textbox, &Game3_textbox, &Game4_textbox};
    TextBox_LinkList_Type* nodes[] = {&Game1, &Game2, &Game3, &Game4};
    const uint8_t* texts[] = {Game1_Text, Game2_Text, Game3_Text, Game4_Text};

    for (uint8_t i = 0; i < 4; i++) {
        // 配置文本框属性
        textBoxes[i]->font = &Font_6x8;       // 设置字体
        textBoxes[i]->nextWindow = &Window_FuncNotFound; // 默认跳转至功能未找到窗口
        textBoxes[i]->text = (uint8_t*)texts[i];         // 设置显示文本
        textBoxes[i]->interval = 1;           // 设置间隔
        textBoxes[i]->frame = 1;              // 启用边框
        textBoxes[i]->inverse = 0;            // 初始非反色显示

        // 配置链表节点关系
        nodes[i]->text_box = textBoxes[i];
        // 设置前驱节点：第一个节点无前驱，其余指向上一节点
        nodes[i]->last = (i == 0) ? NULL : nodes[i-1];
        // 设置后继节点：最后一个节点无后继，其余指向下一节点
        nodes[i]->next = (i == 3) ? NULL : nodes[i+1];
    }

    // --- 初始化 GameMenu 结构体 ---
    GameMenu.cursor = 0;      // 初始光标位置为第一项
    GameMenu.start_index = 0; // 初始显示起始索引
    GameMenu.LinkList = &Game1; // 指向链表头节点

    // --- 初始化窗口标题 ---
    Title_GameMenu.text = "GameMenu";
    Title_GameMenu.font = &Font_6x8;

    // --- 初始化窗口框架 ---
    Window_Frame_GameMenu.start_x = 0;
    Window_Frame_GameMenu.start_y = 0;
    Window_Frame_GameMenu.width = 128;
    Window_Frame_GameMenu.height = 64;
    Window_Frame_GameMenu.title = &Title_GameMenu;

    // --- 关联窗口与主体函数 ---
    Window_GameMenu.frame = &Window_Frame_GameMenu;
    Window_GameMenu.body_function = Window_GameMenu_body;
}