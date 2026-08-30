/**
 * @file      ssd1306.c
 * @brief     SSD1306 OLED 驱动底层实现文件
 * @author    Zean
 * @date      2026/08/30
 * @version   2.0
 *
 * @introduction
 *              本文件提供了基于 SPI 接口的 SSD1306 OLED 显示屏的基础驱动逻辑。
 *
 *              【功能说明】
 *              - 提供 SSD1306 的初始化、复位、清屏、显示开关、休眠唤醒等基础控制功能。
 *              - 提供页/列地址设置接口，供上层定位 GDDRAM 读写指针。
 *              - 更高级的图形绘制、字体渲染等功能请参考上层 OLED 模块。
 *
 *              【移植指南】
 *              用户需根据具体硬件平台适配以下底层接口函数：
 *              1. ssd1306_write      : 底层 SPI 数据发送函数
 *              2. ssd1306_write_cmd  : 发送命令字节（需控制 DC 引脚）
 *              3. ssd1306_write_data : 发送数据流（需控制 DC 引脚）
 *              4. ssd1306_delay      : 毫秒级延时函数
 *              若硬件使用 CS 片选，需取消 write_cmd / write_data 中相关 GPIO 代码的注释。
 *
 *              【注意事项】
 *              - 当前版本仅支持分辨率为 128x64 的 SSD1306 屏幕。
 *              - SSD1306_WIDTH 和 SSD1306_HEIGHT 宏定义对应屏幕物理分辨率，仅作约定、不占内存。
 *              - 初始化中的段重映射(0xA1)与 COM 扫描方向(0xC8) 决定画面朝向，需按模组实际接线调整。
 *              - 电荷泵(0x8D/0x14) 必须开启，否则屏幕不亮。
 *              - 寻址模式设为水平寻址，上层方可一次性写入整屏 1024 字节。
 *              - 若需支持其他分辨率或不同接口（如 I2C），请具备相应驱动开发能力后再行修改。
 *              - 切勿在不理解硬件时序的情况下随意修改底层通信逻辑。
 */

#include "ssd1306.h"
#include <string.h>
#include "main.h"
#include "spi.h"
#include "Debug.h"
#include "Delay.h"

/* ============================================================================
 * 移植配置区域
 * 以下宏定义和底层函数需根据实际硬件连接和平台特性进行适配
 * ============================================================================ */

#define SSD1306_WIDTH   128     /**< 屏幕横向像素点数 (Columns) */
#define SSD1306_HEIGHT  64      /**< 屏幕纵向像素点数 (Rows) */
#define SSD1306_PAGE    7       /**< 屏幕最大页索引 (0-7, 共8页) */
#define SSD1306_SEG     127     /**< 屏幕最大列索引 (0-127, 共128列) */

/**
 * @brief 底层 SPI 数据写入接口
 * @param buffer 待发送数据缓冲区指针
 * @param size   待发送数据长度 (字节)
 * @note 移植时需替换为具体平台的 SPI 发送函数，确保非阻塞或正确处理超时
 */
void ssd1306_write(const uint8_t* buffer, uint16_t size) {
    HAL_SPI_Transmit(&hspi1, (uint8_t*)buffer, size, HAL_MAX_DELAY);
}

/**
 * @brief 向 SSD1306 写入命令字节
 * @param cmd 命令字节
 * @note 自动拉低 DC 引脚进入命令模式，发送完成后恢复
 *       若硬件使用 CS 片选信号，请取消注释相关 GPIO 操作代码
 */
void ssd1306_write_cmd(uint8_t cmd)
{
    HAL_GPIO_WritePin(SPI1_DC_GPIO_Port, SPI1_DC_Pin, GPIO_PIN_RESET);   // DC=0: 命令模式
    // HAL_GPIO_WritePin(SPI1_CS_GPIO_Port, SPI1_CS_Pin, GPIO_PIN_RESET);   // CS=0: 选中器件
    ssd1306_write(&cmd, 1);
    // HAL_GPIO_WritePin(SPI1_CS_GPIO_Port, SPI1_CS_Pin, GPIO_PIN_SET);     // CS=1: 释放器件
}

/**
 * @brief 向 SSD1306 写入数据流
 * @param data 数据缓冲区指针
 * @param size 数据长度 (字节)
 * @note 自动拉高 DC 引脚进入数据模式，发送完成后恢复
 *       若硬件使用 CS 片选信号，请取消注释相关 GPIO 操作代码
 */
void ssd1306_write_data(uint8_t* data, uint16_t size)
{
    HAL_GPIO_WritePin(SPI1_DC_GPIO_Port, SPI1_DC_Pin, GPIO_PIN_SET);     // DC=1: 数据模式
    // HAL_GPIO_WritePin(SPI1_CS_GPIO_Port, SPI1_CS_Pin, GPIO_PIN_RESET);   // CS=0: 选中器件
    ssd1306_write(data, size);
    // HAL_GPIO_WritePin(SPI1_CS_GPIO_Port, SPI1_CS_Pin, GPIO_PIN_SET);     // CS=1: 释放器件
}

/**
 * @brief 毫秒级延时接口
 * @param ms 延时时长 (毫秒)
 * @note 移植时可替换为系统提供的延时函数，如 HAL_Delay() 或自定义延时
 */
void ssd1306_delay(uint32_t ms) {
// #error "ssd1306 requires s DELAY function!!!"
    Delay_ms(ms);
}

/* ============================================================================
 * 基础控制功能实现
 * ============================================================================ */

/**
 * @brief 开启 OLED 显示
 * @note 发送命令 0xAF 使能显示输出，GRAM 内容保持不变
 */
void ssd1306_display_on(void) {
    ssd1306_write_cmd(0xAF);
}

/**
 * @brief 关闭 OLED 显示
 * @note 发送命令 0xAE 禁用显示输出，进入低功耗状态，GRAM 内容保持不变
 */
void ssd1306_display_off(void) {
    ssd1306_write_cmd(0xAE);
}

/**
 * @brief 开启内部电荷泵
 * @note SSD1306 需要内部电荷泵产生高压以驱动 OLED 像素
 *       初始化时必须开启，否则屏幕无法点亮
 */
void ssd1306_charge_pump_on(void) {
    ssd1306_write_cmd(0x8D); // 电荷泵设置命令
    ssd1306_write_cmd(0x14); // 启用电荷泵
}

/**
 * @brief 关闭内部电荷泵
 * @note 通常在进入深度休眠前调用，以进一步降低功耗
 */
void ssd1306_charge_pump_off(void) {
    ssd1306_write_cmd(0x8D); // 电荷泵设置命令
    ssd1306_write_cmd(0x10); // 禁用电荷泵
}

/**
 * @brief 设置列地址 (Segment Address)
 * @param seg 列地址值，范围 0-127
 * @note SSD1306 列地址设置分为两步：先发送低4位，再发送高4位
 *       此操作设置后续数据写入的起始列位置
 */
void ssd1306_set_seg(uint8_t seg) {
    seg &= SSD1306_SEG; // 限制范围在 0-127
    ssd1306_write_cmd(0x00 | (seg & 0x0F));      // 设置列地址低4位
    ssd1306_write_cmd(0x10 | ((seg >> 4) & 0x0F)); // 设置列地址高4位
}

/**
 * @brief 设置页地址 (Page Address)
 * @param page 页地址值，范围 0-7
 * @note SSD1306 显存被划分为8个页，每页包含8行像素 (共64行)
 *       此操作设置后续数据写入的起始页
 */
void ssd1306_set_page(uint8_t page) {
    page &= 0x07; // 限制范围在 0-7
    ssd1306_write_cmd(0xB0 | page); // 设置页地址命令 (0xB0 - 0xB7)
}

/**
 * @brief 设置光标位置 (页 + 列)
 * @param page 页地址 (0-7)
 * @param seg  列地址 (0-127)
 * @note 组合设置页地址和列地址，确定 GDDRAM 的读写指针位置
 */
void ssd1306_set_position(uint8_t page, uint8_t seg) {
    ssd1306_set_page(page);
    ssd1306_set_seg(seg);
}

/**
 * @brief 进入休眠模式
 * @note 依次关闭显示和电荷泵，显著降低功耗
 *       适用于长时间不更新屏幕的场景
 */
void ssd1306_sleep_mod_on(void) {
    ssd1306_display_off();
    ssd1306_charge_pump_off();
    Debug_Printf("SSD1306: Enter Sleep Mode\r\n");
}

/**
 * @brief 退出休眠模式
 * @note 重新开启电荷泵和显示，并等待一段时间确保电源稳定
 */
void ssd1306_sleep_mod_off(void) {
    ssd1306_charge_pump_on();
    ssd1306_display_on();
    ssd1306_delay(100); // 等待电源稳定
    Debug_Printf("SSD1306: Exit Sleep Mode\r\n");
}

/**
 * @brief 硬件复位 SSD1306
 * @note 通过拉低 RES 引脚至少 100ms，然后拉高并等待 100ms 完成复位时序
 *       复位后 SSD1306 寄存器恢复默认值
 */
void ssd1306_reset(void) {
    HAL_GPIO_WritePin(SPI1_RES_GPIO_Port, SPI1_RES_Pin, GPIO_PIN_RESET);
    ssd1306_delay(100);
    HAL_GPIO_WritePin(SPI1_RES_GPIO_Port, SPI1_RES_Pin, GPIO_PIN_SET);
    ssd1306_delay(100);
    Debug_Printf("SSD1306: Hardware Reset Done\r\n");
}

/**
 * @brief 清屏操作
 * @note 将全屏 GDDRAM 内容清零 (即所有像素熄灭)
 *       采用水平寻址模式，逐页写入零数据
 */
void ssd1306_clear(void) {
    uint8_t buffer[SSD1306_WIDTH];
    memset(buffer, 0x00, SSD1306_WIDTH); // 确保缓冲区全零
    
    // 设置起始位置为左上角 (页0, 列0)
    ssd1306_set_position(0, 0);
    
    // 逐页写入清零数据，共8页
    for (uint8_t page = 0; page < 8; page++) {
        ssd1306_write_data(buffer, SSD1306_WIDTH);
    }
    
    Debug_Printf("SSD1306: Screen Cleared\r\n");
}

/**
 * @brief SSD1306 初始化流程
 * @note 执行完整的初始化序列：
 *       1. 硬件复位
 *       2. 基本参数配置 (时钟、复用率、偏移、扫描方向等)
 *       3. 电荷泵开启
 *       4. 内存寻址模式设置
 *       5. 清屏并开启显示
 */
void ssd1306_init(void) {
    // 1. 硬件复位
    ssd1306_reset();

    // 2. 关闭显示以进行配置
    ssd1306_display_off();

    // --- 基本配置命令序列 ---

    // 设置列地址起始位置 (通常初始化时重置即可，后续绘图会动态设置)
    ssd1306_write_cmd(0x00); // 低列地址
    ssd1306_write_cmd(0x10); // 高列地址

    // 设置显示时钟分频比和振荡器频率
    ssd1306_write_cmd(0xD5);
    ssd1306_write_cmd(0x80); // 默认值: 分频比=1, 频率=标准

    // 设置多路复用率 (1/64 Duty)
    ssd1306_write_cmd(0xA8);
    ssd1306_write_cmd(0x3F); // 64 MUX

    // 设置显示偏移量 (Display Offset)
    ssd1306_write_cmd(0xD3);
    ssd1306_write_cmd(0x00); // 无偏移

    // 设置显示起始行 (Start Line)
    ssd1306_write_cmd(0x40); // 从第0行开始

    // 设置段重映射 (Segment Re-map)
    ssd1306_write_cmd(0xA1); // 列地址127映射到SEG0 (左右翻转，根据模组实际接线调整)

    // 设置 COM 扫描方向 (COM Output Scan Direction)
    ssd1306_write_cmd(0xC8); // 从 COM[N-1] 扫描到 COM0 (上下翻转，根据模组实际接线调整)

    // 设置 COM 引脚硬件配置
    ssd1306_write_cmd(0xDA);
    ssd1306_write_cmd(0x12); // 交替 COM 配置, 禁用左/右重映射

    // 设置对比度控制 (Contrast Control)
    ssd1306_write_cmd(0x81);
    ssd1306_write_cmd(0xCF); // 中等亮度，可根据实际需求调整 (0x00-0xFF)

    // 设置预充电周期 (Pre-charge Period)
    ssd1306_write_cmd(0xD9);
    ssd1306_write_cmd(0xF1); // 阶段1: 15 clocks, 阶段2: 1 clock

    // 设置 VCOMH 去选电平
    ssd1306_write_cmd(0xDB);
    ssd1306_write_cmd(0x20); // VCOMH = 0.77 * VCC

    // 禁用整个显示开启 (Disable Entire Display On)
    ssd1306_write_cmd(0xA4); // 正常显示 RAM 内容

    // 设置正常显示模式 (Non-Inverted Display)
    ssd1306_write_cmd(0xA6); // 非反色

    // 3. 清屏，确保初始画面干净
    ssd1306_clear();

    // 4. 开启电荷泵 (必须步骤，否则屏幕不亮)
    ssd1306_write_cmd(0x8D);
    ssd1306_write_cmd(0x14); // 启用电荷泵

    // 5. 设置内存寻址模式为水平寻址
    ssd1306_write_cmd(0x20);
    ssd1306_write_cmd(0x00); // Horizontal Addressing Mode

    // 6. 开启显示
    ssd1306_display_on();

    // 7. 短暂延时确保稳定
    ssd1306_delay(100);

    Debug_Printf("SSD1306: Initialization Complete\r\n");
}