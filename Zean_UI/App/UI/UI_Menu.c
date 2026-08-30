/**
 * @file       : UI_Menu.c
 * @brief      : UI 菜单组件实现
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件实现基于双向链表的菜单容器，是本库中层级最高的控件。
 *
 *               【链表操作】
 *               LinkList_AddNode / RemoveNode / GetLength / GetNodeByIndex。
 *               节点由使用者以静态变量提供，本模块只改指针、不做任何动态内存分配。
 *
 *               【菜单绘制】
 *               UI_DrawMenu 依据 cursor（光标项）与 start_index（可视区首项）绘制，
 *               选中项以 8x16 反色突出、未选中项以 6x8 缩进显示，
 *               并在光标移出可视区时自动调整 start_index 实现滚动。
 *
 *               【注意】
 *               绘制过程中会临时改写节点的 font 与 inverse 字段，
 *               因此传入的 menu 虽声明为 const，实际内容会被修改。
 */

#include "UI_Text_Box.h"
#include "UI_Menu.h"
#include <stddef.h>

/**
 * @brief 获取双向链表的节点数量
 *
 * @param head 链表头指针
 * @return uint8_t 链表长度，若链表为空则返回0
 */
uint8_t LinkList_GetLength(TextBox_LinkList_Type * head) {
    if (head == NULL) {
        return 0;  // 空链表返回0
    }
    uint8_t length = 0;
    TextBox_LinkList_Type * current = head;
    // 遍历链表直到 next 为 NULL
    while (current != NULL) {
        length++;
        current = current->next;  // 移动到下一个节点
    }
    return length;
}

/**
 * @brief 在双向链表末尾添加新节点
 *
 * @param head 指向链表头指针的指针（二级指针），用于处理空链表情况
 * @param new_node 待添加的新节点指针
 */
void LinkList_AddNode(TextBox_LinkList_Type ** head, TextBox_LinkList_Type * new_node) {
    if (new_node == NULL) {
        return;
    }
    // 初始化新节点的指针
    new_node->last = NULL;
    new_node->next = NULL;
    // 如果链表为空，新节点成为头节点
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    // 找到链表末尾
    TextBox_LinkList_Type * current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    // 在末尾添加新节点
    current->next = new_node;
    new_node->last = current;
}

/**
 * @brief 从双向链表中删除指定节点
 *
 * @param head 指向链表头指针的指针
 * @param node 待删除的节点指针
 */
void LinkList_RemoveNode(TextBox_LinkList_Type ** head, TextBox_LinkList_Type * node) {
    if (head == NULL || *head == NULL || node == NULL) {
        return;
    }
    // 更新前驱节点的 next 指针
    if (node->last != NULL) {
        ((TextBox_LinkList_Type*)(node->last))->next = node->next;
    } else {
        // 如果要删除的是头节点，更新头指针
        *head = node->next;
    }
    // 更新后继节点的 last 指针
    if (node->next != NULL) {
        ((TextBox_LinkList_Type*)(node->next))->last = node->last;
    }
    // 清空被删除节点的指针，防止悬空引用
    node->last = NULL;
    node->next = NULL;
}

/**
 * @brief 根据索引获取链表中的节点
 *
 * @param head 链表头指针
 * @param index 目标节点的索引（从0开始）
 * @return TextBox_LinkList_Type* 找到的节点指针，若索引超出范围或链表为空则返回 NULL
 */
TextBox_LinkList_Type* LinkList_GetNodeByIndex(TextBox_LinkList_Type * head, uint8_t index) {
    if (head == NULL) {
        return NULL;
    }
    TextBox_LinkList_Type * current = head;
    uint8_t i = 0;
    while (current != NULL && i < index) {
        current = current->next;
        i++;
    }
    return current;  // 如果索引超出范围，current 将为 NULL
}

/**
 * @brief 绘制菜单界面
 * @details 该函数负责根据当前菜单状态（光标位置、起始索引等）绘制可视区域内的菜单项。
 *          支持选中项高亮（反色+大字体）和非选中项正常显示。
 *          具备自动滚动功能，确保选中项始终在可视窗口内。
 *
 * @param x 菜单内容起始X坐标
 * @param y 菜单内容起始Y坐标
 * @param window_startx 裁剪窗口左上角X坐标
 * @param window_starty 裁剪窗口左上角Y坐标
 * @param window_endx 裁剪窗口右下角X坐标
 * @param window_endy 裁剪窗口右下角Y坐标
 * @param menu 菜单数据结构指针，包含链表、光标位置及滚动状态
 */
void UI_DrawMenu(uint8_t x, uint8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy, const UI_Menu_Type * menu) {
    FUNCTION_START:
    // 检查起始坐标是否超出窗口范围，若超出则直接返回，避免无效绘制
    if (x > window_endx || y > window_endy) {
        return;
    }

    uint8_t offset = 0;          // 用于存储当前行的高度及间距，计算下一行的Y坐标
    uint8_t current_y = y;       // 当前绘制的Y坐标，初始为传入的y
    // 获取链表长度，即菜单项总数
    uint8_t length = LinkList_GetLength(menu->LinkList);

    // --- 光标位置校正 ---
    // 如果当前光标索引超出链表有效范围，将其限制在最后一个有效索引
    if (length > 0 && menu->cursor >= length) {
        ((UI_Menu_Type *)menu)->cursor = length - 1;
    } else if (length == 0) {
        // 若链表为空，重置光标为0（可选，视具体逻辑而定，这里保持原逻辑隐含行为）
        ((UI_Menu_Type *)menu)->cursor = 0;
    }

    // 如果当前光标索引小于可视区域的起始索引，调整起始索引以跟随光标（向上滚动）
    if (menu->cursor < menu->start_index) {
        ((UI_Menu_Type *)(menu))->start_index = menu->cursor;
    }

    // --- 遍历并绘制菜单项 ---
    // 从 start_index 开始遍历，只绘制可视区域内的菜单项
    for (uint8_t i = menu->start_index; i < length; i++) {
        // 如果当前绘制位置已超出窗口底部，停止绘制
        if (current_y > window_endy) {
            return;
        }

        // 获取当前索引对应的链表节点
        TextBox_LinkList_Type* current_textbox = LinkList_GetNodeByIndex(menu->LinkList, i);
        if (current_textbox == NULL) {
            return; // 节点获取失败，异常退出
        }

        // 判断当前项是否为选中项（光标所在项）
        if (i == menu->cursor) {
            // --- 确保选中项在屏幕可视区域内 ---
            // 如果选中项底部超出窗口底部，且窗口高度足够容纳该项，则触发滚动
            if (window_endy - current_y < offset && window_endy-window_starty > current_textbox->text_box->font->size.height) {
                if (i < length) {
                    // 增加起始索引，实现向上滚动效果
                    ((UI_Menu_Type *)(menu))->start_index += 1;
                    goto FUNCTION_START; // 重新从头开始绘制以应用新的起始索引
                }
            }

            // 绘制选中状态：反色显示，使用大字体
            current_textbox->text_box->inverse = 1;
            current_textbox->text_box->font = &Font_8x16;
            UI_DrawTextBox(x, current_y, window_startx, window_starty, window_endx, window_endy, current_textbox->text_box);

            // 计算下一个元素的Y轴偏移量：字体高度 + 间距 + 额外padding
            offset = current_textbox->text_box->font->size.height + 2 + 2 * current_textbox->text_box->interval + 1;
            current_y += offset;

            // 恢复默认状态（虽然立即continue，但保持状态清洁是好习惯）
            current_textbox->text_box->inverse = 0;
            current_textbox->text_box->font = &Font_6x8;
            continue;
        }

        // 绘制非选中项：正常显示，X坐标偏移10像素以体现层级或缩进
        UI_DrawTextBox(x + 10, current_y, window_startx, window_starty, window_endx, window_endy, current_textbox->text_box);

        // 计算下一个元素的Y轴偏移量（使用默认字体高度）
        offset = current_textbox->text_box->font->size.height + 2 + 2 * current_textbox->text_box->interval + 1;
        current_y += offset;
    }
}