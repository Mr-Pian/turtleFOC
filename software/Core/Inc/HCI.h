//
// Created by mambo on 2025/11/29.
//

#ifndef TURTLEFOC_HCI_H
#define TURTLEFOC_HCI_H
#include "button/embedded_button.h"
#include "main.h"

/**************   Button 相关宏定义  **************/
#define BUTTON_1 0
#define BUTTON_2 1
#define BUTTON_3 2
#define BUTTON_4 3
#define ENCODER 4
/**************   Button 相关宏定义  **************/

/**************    UI 相关宏定义    **************/
// --- 颜色主题 (Cyberpunk Dark) ---
#define C_BG            0x0000  // 全局背景黑
#define C_CARD_BG       0x1082  // 卡片背景深灰
#define C_LABEL         0x9CD3  // 标签颜色 (浅灰)
#define C_VALUE         0xFFFF  // 数值颜色 (白)

// --- 状态颜色 ---
#define C_OK            0x07E0  // 绿 (正常)
#define C_WARN          0xF800  // 红 (警告)
#define C_COLD          0x051F  // 蓝 (低温)
#define C_HOT           0xF800  // 红 (高温)
#define C_POWER         0xFFE0  // 黄 (功率/电流)

// --- 布局宏 ---
#define CARD_R          4       // 圆角半径 (模拟)
#define GAP             5       // 间距

// --- 转换参数配置 ---
#define ADC_OFFSET      16.5f     // 零点偏置*10 (1.65V)
#define CURRENT_FACTOR  0.008056640625f   // 转换系数: (3.3/4096)/(20*0.005)
// --- 滤波系数 ---
#define FILTER_ALPHA    0.1f
/**************    UI 相关宏定义    **************/

void HCI_init(void);
uint8_t read_button_pin(uint8_t button_id);
void Handle_btn_event(void);
void UI_Init(void);
void UI_Refresh(void);
extern uint8_t motor_enable_flag;

#endif// TURTLEFOC_HCI_H
