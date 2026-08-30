/**
 * @file       : Font.h
 * @brief      : 点阵字库与字体类型定义
 * @author     : Zean
 * @date       : 2026/08/30
 * @version    : 2.0
 * @note       :
 *               本文件定义字体描述结构体，并声明内置字库与取模地址接口。
 *
 *               【类型说明】
 *               Font_Size : 描述单个字符的宽、高及所占字节数。
 *               Font_Type : 绑定尺寸信息与字库数组首地址，作为绘制接口的字体句柄。
 *
 *               【内置字体】
 *               Font_6x8  : 正文字体，用于普通文本与未选中菜单项。
 *               Font_8x16 : 标题字体，用于窗口标题与选中菜单项。
 *
 *               取模格式与扩展方式见 Font.c 文件头。
 */
#ifndef __FONT_H
#define __FONT_H
#include <stdint.h>



/*创建字体类型结构体*/

typedef struct {
  uint8_t width; //字体宽度
  uint8_t height; //字体高度
  uint8_t size; //字体所占用的字节数
} Font_Size;

typedef struct {
  Font_Size size;
  const uint8_t *font;
}Font_Type;

/*声明字体*/
extern const uint8_t F6x8[][6];
extern const uint8_t F8X16[][16];

extern Font_Type Font_6x8;
extern Font_Type Font_8x16;

uint8_t* Font_GetAdress(char c, const Font_Type *font);


#endif