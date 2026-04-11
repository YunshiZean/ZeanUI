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