/**
 * @file       : key.c
 * @brief      : 按键驱动模块
 * @author     : Zean
 * @date       : 2026/04/11
 * @version    : 1.0
 * @note       :
 *               本文件提供按键读取的核心功能。
 *               实现了带软件消抖的按键检测逻辑，支持指定 GPIO 端口和引脚。
 */
#include "key.h"

/**
 * @brief  读取按键状态（带消抖处理）
 * @param  key_port: GPIO 端口指针 (如 GPIOA, GPIOB...)
 * @param  key_pin:  GPIO 引脚号 (如 GPIO_PIN_0, GPIO_PIN_1...)
 * @retval bool:
 *         - true:  检测到一次有效的按键按下并释放动作
 *         - false: 无按键动作或按键仍处于按下状态
 * @note   此函数为阻塞式读取，会等待按键释放后才返回。
 *         消抖延迟依赖于 conf_key_delay 函数的实现精度。
 */
bool key_read(GPIO_TypeDef* key_port, uint16_t key_pin) {
    bool ret = false; // 初始化返回值为 false

    // 检测按键是否被按下（假设低电平有效）
    if (!conf_key_read(key_port, key_pin)) {
        conf_key_delay(2); // 延时消抖（2ms）

        // 再次确认按键状态，若仍为低电平则认为是有效按下
        if (!conf_key_read(key_port, key_pin)) {
            // 等待按键释放（阻塞等待）
            while (!conf_key_read(key_port, key_pin)) {
                // 可选：在此处添加看门狗喂狗操作，防止长时间按压导致看门狗复位
            }

            conf_key_delay(2); // 松开后延时消抖（2ms）

            // 确认按键已释放（高电平）
            if (conf_key_read(key_port, key_pin)) {
                ret = true; // 标记为一次有效的按键事件
            }
        }
    }

    return ret;
}
