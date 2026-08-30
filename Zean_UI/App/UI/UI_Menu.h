/**
 * @file       : UI_Menu.h
 * @brief      : UI 菜单类型定义与链表操作接口
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件定义菜单及其链表节点结构，并声明链表操作与菜单绘制接口。
 *
 *               【类型说明】
 *               TextBox_LinkList_Type : 双向链表节点，last/next 为 void* 需强转后使用，
 *                                       text_box 指向该项实际的文本框数据。
 *               UI_Menu_Type          : 菜单本体，cursor 为当前光标项索引，
 *                                       start_index 为可视区首项索引，LinkList 为链表头。
 *
 *               【内存策略】
 *               所有节点与文本框均由使用者以静态变量提供，本模块不做动态内存分配，
 *               因此节点生命周期必须长于菜单本身。
 *
 *               文件末尾附有完整的构建与遍历使用示例，绘制行为见 UI_Menu.c 文件头。
 */
#ifndef __UI_MENU_H
#define __UI_MENU_H
#include <stdint.h>
#include "UI_Text_Box.h"

/*采用链表的方式储存菜单中的文本框*/
typedef struct {
    void *last;   // 指向上一个节点
    void *next;   // 指向下一个节点
    UI_Text_Box_Type *text_box;    // 指向实际的文本框数据
}TextBox_LinkList_Type;

typedef struct {
    uint8_t cursor;
    uint8_t start_index;
    TextBox_LinkList_Type *LinkList;
}UI_Menu_Type;

/*
 * 使用示例：
 * 
 * // 1. 创建文本框数据
 * UI_Text_Box_Type textBox1 = {10, 10, (uint8_t*)"Menu 1", 2, 0, 1, NULL, &defaultFont};
 * UI_Text_Box_Type textBox2 = {10, 30, (uint8_t*)"Menu 2", 2, 0, 1, NULL, &defaultFont};
 * UI_Text_Box_Type textBox3 = {10, 50, (uint8_t*)"Menu 3", 2, 0, 1, NULL, &defaultFont};
 * 
 * // 2. 创建链表节点
 * TextBox_LinkList_Type node1, node2, node3;
 * node1.text_box = &textBox1;
 * node2.text_box = &textBox2;
 * node3.text_box = &textBox3;
 * 
 * // 3. 构建链表
 * TextBox_LinkList_Type * menuHead = NULL;
 * LinkList_AddNode(&menuHead, &node1);
 * LinkList_AddNode(&menuHead, &node2);
 * LinkList_AddNode(&menuHead, &node3);
 * 
 * // 4. 获取链表长度
 * uint8_t length = LinkList_GetLength(menuHead);  // 返回 3
 * 
 * // 5. 根据索引获取节点
 * TextBox_LinkList_Type * secondItem = LinkList_GetNodeByIndex(menuHead, 1);  // 获取第二个节点
 * 
 * // 6. 遍历链表（向前）
 * TextBox_LinkList_Type * current = menuHead;
 * while (current != NULL) {
 *     UI_DrawTextBox(current->text_box);  // 绘制文本框
 *     current = current->next;
 * }
 * 
 * // 7. 删除节点
 * LinkList_RemoveNode(&menuHead, &node2);  // 删除第二个节点
 */


uint8_t LinkList_GetLength(TextBox_LinkList_Type * head);
void LinkList_AddNode(TextBox_LinkList_Type ** head, TextBox_LinkList_Type * new_node);
void LinkList_RemoveNode(TextBox_LinkList_Type ** head, TextBox_LinkList_Type * node);
TextBox_LinkList_Type* LinkList_GetNodeByIndex(TextBox_LinkList_Type * head, uint8_t index);
void UI_DrawMenu(uint8_t x,uint8_t y, uint8_t window_startx, uint8_t window_starty, uint8_t window_endx, uint8_t window_endy,const UI_Menu_Type * menu);


#endif