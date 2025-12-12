#include "lcd.h"
#include "lcdfont.h"
#include "delay.h" // 引用你的 delay 库
#include <string.h>

// --- DMA Buffer (位于RAM) ---
// 用于拼装像素数据，减少 SPI 调用次数
// 注意：如果编译报错 RAM 不够，请在 lcd.h 中减小 LCD_DMA_BUF_SIZE
uint8_t lcd_buf[LCD_DMA_BUF_SIZE];

/**
 * @brief 内部函数：等待 DMA 传输完成
 */
static void LCD_Wait_DMA(void)
{
    // 检查 HAL 库 SPI 状态，确保上一帧完全发完
    while (hspi3.State == HAL_SPI_STATE_BUSY_TX || hspi3.State == HAL_SPI_STATE_BUSY_TX_RX);
}

// GPIO 初始化
void LCD_GPIO_Init(void)
{
    LCD_RES_Set();
    LCD_CS_Set();
    LCD_DC_Set();
    LCD_BLK_Set();
}

// --- 底层阻塞式写函数 (仅用于初始化命令) ---
// 初始化时时序要求不严，且命令短，使用阻塞方式更稳定

void LCD_WR_REG(uint8_t dat)
{
    LCD_Wait_DMA();// 防止 DMA 还在发图时插入命令
    LCD_CS_Clr();
    LCD_DC_Clr();
    HAL_SPI_Transmit(&hspi3, &dat, 1, 100);
    LCD_CS_Set();
}

void LCD_WR_DATA8(uint8_t dat)
{
    LCD_Wait_DMA();
    LCD_CS_Clr();
    LCD_DC_Set();
    HAL_SPI_Transmit(&hspi3, &dat, 1, 100);
    LCD_CS_Set();
}

void LCD_WR_DATA(uint16_t dat)
{
    uint8_t data[2];
    data[0] = dat >> 8;
    data[1] = dat & 0xFF;
    LCD_Wait_DMA();
    LCD_CS_Clr();
    LCD_DC_Set();
    HAL_SPI_Transmit(&hspi3, data, 2, 100);
    LCD_CS_Set();
}

/**
 * @brief 设置显示窗口 (DMA 优化版)
 */
void LCD_Address_Set(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    if (USE_HORIZONTAL == 0)
    {
        LCD_WR_REG(0x2a);
        LCD_WR_DATA(x1 + 52);
        LCD_WR_DATA(x2 + 52);
        LCD_WR_REG(0x2b);
        LCD_WR_DATA(y1 + 40);
        LCD_WR_DATA(y2 + 40);
    }
    else if (USE_HORIZONTAL == 1)
    {
        LCD_WR_REG(0x2a);
        LCD_WR_DATA(x1 + 53);
        LCD_WR_DATA(x2 + 53);
        LCD_WR_REG(0x2b);
        LCD_WR_DATA(y1 + 40);
        LCD_WR_DATA(y2 + 40);
    }
    else if (USE_HORIZONTAL == 2)
    {
        LCD_WR_REG(0x2a);
        LCD_WR_DATA(x1 + 40);
        LCD_WR_DATA(x2 + 40);
        LCD_WR_REG(0x2b);
        LCD_WR_DATA(y1 + 53);
        LCD_WR_DATA(y2 + 53);
    }
    else
    {
        LCD_WR_REG(0x2a);
        LCD_WR_DATA(x1 + 40);
        LCD_WR_DATA(x2 + 40);
        LCD_WR_REG(0x2b);
        LCD_WR_DATA(y1 + 52);
        LCD_WR_DATA(y2 + 52);
    }
    LCD_WR_REG(0x2c);// 准备写入 GRAM
}

void LCD_Init(void)
{
    LCD_GPIO_Init();
    // 使用外部 delay_ms
    LCD_RES_Clr();
    delay_ms(100);
    LCD_RES_Set();
    delay_ms(100);
    LCD_BLK_Set();
    delay_ms(100);

    // 初始化序列
    LCD_WR_REG(0x11);
    delay_ms(120);
    LCD_WR_REG(0x36);
    if (USE_HORIZONTAL == 0) LCD_WR_DATA8(0x00);
    else if (USE_HORIZONTAL == 1) LCD_WR_DATA8(0xC0);
    else if (USE_HORIZONTAL == 2) LCD_WR_DATA8(0x70);
    else LCD_WR_DATA8(0xA0);

    LCD_WR_REG(0x3A);
    LCD_WR_DATA8(0x05);
    LCD_WR_REG(0xB2);
    LCD_WR_DATA8(0x0C);
    LCD_WR_DATA8(0x0C);
    LCD_WR_DATA8(0x00);
    LCD_WR_DATA8(0x33);
    LCD_WR_DATA8(0x33);
    LCD_WR_REG(0xB7);
    LCD_WR_DATA8(0x35);
    LCD_WR_REG(0xBB);
    LCD_WR_DATA8(0x19);
    LCD_WR_REG(0xC0);
    LCD_WR_DATA8(0x2C);
    LCD_WR_REG(0xC2);
    LCD_WR_DATA8(0x01);
    LCD_WR_REG(0xC3);
    LCD_WR_DATA8(0x12);
    LCD_WR_REG(0xC4);
    LCD_WR_DATA8(0x20);
    LCD_WR_REG(0xC6);
    LCD_WR_DATA8(0x0F);
    LCD_WR_REG(0xD0);
    LCD_WR_DATA8(0xA4);
    LCD_WR_DATA8(0xA1);
    LCD_WR_REG(0xE0);
    LCD_WR_DATA8(0xD0);
    LCD_WR_DATA8(0x04);
    LCD_WR_DATA8(0x0D);
    LCD_WR_DATA8(0x11);
    LCD_WR_DATA8(0x13);
    LCD_WR_DATA8(0x2B);
    LCD_WR_DATA8(0x3F);
    LCD_WR_DATA8(0x54);
    LCD_WR_DATA8(0x4C);
    LCD_WR_DATA8(0x18);
    LCD_WR_DATA8(0x0D);
    LCD_WR_DATA8(0x0B);
    LCD_WR_DATA8(0x1F);
    LCD_WR_DATA8(0x23);
    LCD_WR_REG(0xE1);
    LCD_WR_DATA8(0xD0);
    LCD_WR_DATA8(0x04);
    LCD_WR_DATA8(0x0C);
    LCD_WR_DATA8(0x11);
    LCD_WR_DATA8(0x13);
    LCD_WR_DATA8(0x2C);
    LCD_WR_DATA8(0x3F);
    LCD_WR_DATA8(0x44);
    LCD_WR_DATA8(0x51);
    LCD_WR_DATA8(0x2F);
    LCD_WR_DATA8(0x1F);
    LCD_WR_DATA8(0x1F);
    LCD_WR_DATA8(0x20);
    LCD_WR_DATA8(0x23);
    LCD_WR_REG(0x21);
    LCD_WR_REG(0x29);
}

// -------------------------------------------------------------
//  DMA 优化绘图函数区
// -------------------------------------------------------------

/**
 * @brief 区域填充 (DMA高速版 + CS保持)
 */
void LCD_Fill(uint16_t xsta, uint16_t ysta, uint16_t xend, uint16_t yend, uint16_t color)
{
    uint32_t i;
    uint32_t pixel_count = (xend - xsta) * (yend - ysta);
    uint8_t color_hi = color >> 8;
    uint8_t color_lo = color & 0xFF;

    LCD_Address_Set(xsta, ysta, xend - 1, yend - 1);

    // 1. 填充缓冲区 (填满一次 LCD_DMA_BUF_SIZE)
    uint32_t chunk_pixels = LCD_DMA_BUF_SIZE / 2;
    if (chunk_pixels > pixel_count) chunk_pixels = pixel_count;

    for (i = 0; i < chunk_pixels; i++)
    {
        lcd_buf[i * 2] = color_hi;
        lcd_buf[i * 2 + 1] = color_lo;
    }

    // 2. 开始发送
    // 关键修正：在分包发送时，必须保持 CS 为低，不能 toggle
    LCD_CS_Clr();
    LCD_DC_Set();

    uint32_t remain_pixels = pixel_count;
    while (remain_pixels > 0)
    {
        uint32_t current_tx_pixels = (remain_pixels > chunk_pixels) ? chunk_pixels : remain_pixels;

        // 发送一包
        HAL_SPI_Transmit_DMA(&hspi3, lcd_buf, current_tx_pixels * 2);

        // 等待发完
        LCD_Wait_DMA();

        remain_pixels -= current_tx_pixels;
    }
    // 全部发完才拉高 CS
    LCD_CS_Set();
}

/**
 * @brief 显示ASCII字符 (DMA高速版 + 修正位逻辑)
 */
void LCD_ShowChar(uint16_t x, uint16_t y, uint8_t num, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    uint8_t temp, sizex, t, m = 0;
    uint16_t i, TypefaceNum;
    uint16_t buf_idx = 0;

    num = num - ' ';
    sizex = sizey / 2;
    TypefaceNum = (sizex / 8 + ((sizex % 8) ? 1 : 0)) * sizey;

    LCD_Address_Set(x, y, x + sizex - 1, y + sizey - 1);

    // 准备发送数据
    LCD_CS_Clr();
    LCD_DC_Set();

    for (i = 0; i < TypefaceNum; i++)
    {
        if (sizey == 12) temp = ascii_1206[num][i];
        else if (sizey == 16) temp = ascii_1608[num][i];
        else if (sizey == 24) temp = ascii_2412[num][i];
        else if (sizey == 32) temp = ascii_3216[num][i];
        else break;

        for (t = 0; t < 8; t++)
        {
            uint16_t color;
            if (!mode)// 非叠加模式
            {
                if (temp & (0x01 << t)) color = fc;
                else color = bc;

                lcd_buf[buf_idx++] = color >> 8;
                lcd_buf[buf_idx++] = color & 0xFF;
            }
            else// 叠加模式 (不推荐用于高速刷屏，这里为了兼容转为背景色)
            {
                if (temp & (0x01 << t)) color = fc;
                else color = bc;// DMA流模式必须填充所有点
                lcd_buf[buf_idx++] = color >> 8;
                lcd_buf[buf_idx++] = color & 0xFF;
            }

            // 恢复原始字库解析逻辑：每行像素数满了就换行
            m++;
            if (m % sizex == 0)
            {
                m = 0;
                break;// 跳出 bits 循环，进入下一个 byte
            }

            // 缓冲区满处理
            if (buf_idx >= LCD_DMA_BUF_SIZE)
            {
                HAL_SPI_Transmit_DMA(&hspi3, lcd_buf, buf_idx);
                LCD_Wait_DMA();// 必须等发完才能重用 buffer
                buf_idx = 0;
            }
        }
    }

    // 发送剩余尾巴
    if (buf_idx > 0)
    {
        HAL_SPI_Transmit_DMA(&hspi3, lcd_buf, buf_idx);
        LCD_Wait_DMA();
    }
    LCD_CS_Set();
}

/**
 * @brief 显示字符串
 */
void LCD_ShowString(uint16_t x, uint16_t y, const uint8_t *p, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    while (*p != '\0')
    {
        LCD_ShowChar(x, y, *p, fc, bc, sizey, mode);
        x += sizey / 2;
        p++;
    }
}

/**
 * @brief 内部函数：绘制单个汉字 (DMA版 + 修正位逻辑)
 */
static void LCD_ShowChinese_Block(uint16_t x, uint16_t y, const uint8_t *msk, uint16_t fc, uint16_t bc, uint8_t sizey,
                                  uint8_t mode)
{
    uint16_t i, j;
    uint16_t TypefaceNum = (sizey / 8 + ((sizey % 8) ? 1 : 0)) * sizey;
    uint16_t buf_idx = 0;
    uint8_t m = 0;

    LCD_Address_Set(x, y, x + sizey - 1, y + sizey - 1);

    LCD_CS_Clr();
    LCD_DC_Set();

    for (i = 0; i < TypefaceNum; i++)
    {
        uint8_t temp = msk[i];
        for (j = 0; j < 8; j++)
        {
            uint16_t color;
            if (!mode)
            {
                if (temp & (0x01 << j)) color = fc;
                else color = bc;
            }
            else
            {
                if (temp & (0x01 << j)) color = fc;
                else color = bc;
            }

            lcd_buf[buf_idx++] = color >> 8;
            lcd_buf[buf_idx++] = color & 0xFF;

            m++;
            if (m % sizey == 0)// 汉字宽=高=sizey
            {
                m = 0;
                break;
            }

            if (buf_idx >= LCD_DMA_BUF_SIZE)
            {
                HAL_SPI_Transmit_DMA(&hspi3, lcd_buf, buf_idx);
                LCD_Wait_DMA();
                buf_idx = 0;
            }
        }
    }
    if (buf_idx > 0)
    {
        HAL_SPI_Transmit_DMA(&hspi3, lcd_buf, buf_idx);
        LCD_Wait_DMA();
    }
    LCD_CS_Set();
}

/**
 * @brief 显示汉字
 */
void LCD_ShowChinese(uint16_t x, uint16_t y, uint8_t *s, uint16_t fc, uint16_t bc, uint8_t sizey, uint8_t mode)
{
    uint16_t k, HZnum;

    while (*s != 0)
    {
        const uint8_t *pMsk = NULL;

        // 查找字库
        if (sizey == 12)
        {
            HZnum = sizeof(tfont12) / sizeof(typFNT_GB12);
            for (k = 0; k < HZnum; k++)
            {
                if (tfont12[k].Index[0] == s[0] && tfont12[k].Index[1] == s[1])
                {
                    pMsk = tfont12[k].Msk;
                    break;
                }
            }
        }
        else if (sizey == 16)
        {
            HZnum = sizeof(tfont16) / sizeof(typFNT_GB16);
            for (k = 0; k < HZnum; k++)
            {
                if (tfont16[k].Index[0] == s[0] && tfont16[k].Index[1] == s[1])
                {
                    pMsk = tfont16[k].Msk;
                    break;
                }
            }
        }
        else if (sizey == 24)
        {
            HZnum = sizeof(tfont24) / sizeof(typFNT_GB24);
            for (k = 0; k < HZnum; k++)
            {
                if (tfont24[k].Index[0] == s[0] && tfont24[k].Index[1] == s[1])
                {
                    pMsk = tfont24[k].Msk;
                    break;
                }
            }
        }
        else if (sizey == 32)
        {
            HZnum = sizeof(tfont32) / sizeof(typFNT_GB32);
            for (k = 0; k < HZnum; k++)
            {
                if (tfont32[k].Index[0] == s[0] && tfont32[k].Index[1] == s[1])
                {
                    pMsk = tfont32[k].Msk;
                    break;
                }
            }
        }

        if (pMsk != NULL)
        {
            LCD_ShowChinese_Block(x, y, pMsk, fc, bc, sizey, mode);
        }

        s += 2;
        x += sizey;
    }
}

/**
 * @brief 显示图片 (保持CS低电平)
 */
void LCD_ShowPicture(uint16_t x, uint16_t y, uint16_t length, uint16_t width, const uint8_t pic[])
{
    LCD_Address_Set(x, y, x + length - 1, y + width - 1);

    uint32_t total_bytes = length * width * 2;
    uint32_t sent_bytes = 0;

    LCD_CS_Clr();
    LCD_DC_Set();

    while (sent_bytes < total_bytes)
    {
        // 每次最多发 65535 字节 (DMA 限制)
        uint32_t chunk = (total_bytes - sent_bytes > 65530) ? 65530 : (total_bytes - sent_bytes);

        HAL_SPI_Transmit_DMA(&hspi3, (uint8_t *) (pic + sent_bytes), chunk);
        LCD_Wait_DMA();// 必须等待发完再发下一包

        sent_bytes += chunk;
    }
    LCD_CS_Set();
}

uint32_t mypow(uint8_t m, uint8_t n)
{
    uint32_t result = 1;
    while (n--) result *= m;
    return result;
}

void LCD_ShowIntNum(uint16_t x, uint16_t y, uint16_t num, uint8_t len, uint16_t fc, uint16_t bc, uint8_t sizey)
{
    uint8_t t, temp;
    uint8_t enshow = 0;
    uint8_t sizex = sizey / 2;
    for (t = 0; t < len; t++)
    {
        temp = (num / mypow(10, len - t - 1)) % 10;
        if (enshow == 0 && t < (len - 1))
        {
            if (temp == 0)
            {
                LCD_ShowChar(x + t * sizex, y, ' ', fc, bc, sizey, 0);
                continue;
            }
            else enshow = 1;
        }
        LCD_ShowChar(x + t * sizex, y, temp + 48, fc, bc, sizey, 0);
    }
}

void LCD_ShowFloatNum1(uint16_t x, uint16_t y, float num, uint8_t len, uint16_t fc, uint16_t bc, uint8_t sizey)
{
    uint8_t t, temp, sizex;
    uint16_t num1;
    sizex = sizey / 2;
    num1 = num * 100;
    for (t = 0; t < len; t++)
    {
        temp = (num1 / mypow(10, len - t - 1)) % 10;
        if (t == (len - 2))
        {
            LCD_ShowChar(x + (len - 2) * sizex, y, '.', fc, bc, sizey, 0);
            t++;
            len += 1;
        }
        LCD_ShowChar(x + t * sizex, y, temp + 48, fc, bc, sizey, 0);
    }
}

/**
 * @brief 画点 (单点写入)
 * @note  斜线绘制依赖此函数
 */
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
    LCD_Address_Set(x, y, x, y);// 设置 1x1 窗口
    LCD_WR_DATA(color);// 使用阻塞式写入 (因为单点DMA开销比搬运还大)
}

/**
 * @brief 画线 (包含水平/垂直优化)
 */
void LCD_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
    uint16_t t;
    int xerr = 0, yerr = 0, delta_x, delta_y, distance;
    int incx, incy, uRow, uCol;

    // === 性能优化：如果是水平线或垂直线，直接用 DMA 填充 ===
    if (y1 == y2)// 水平线
    {
        // 确保 x1 < x2
        if (x1 < x2) LCD_Fill(x1, y1, x2, y2 + 1, color);
        else LCD_Fill(x2, y1, x1, y2 + 1, color);
        return;
    }
    else if (x1 == x2)// 垂直线
    {
        if (y1 < y2) LCD_Fill(x1, y1, x2 + 1, y2, color);
        else LCD_Fill(x1, y2, x2 + 1, y1, color);
        return;
    }

    // === 斜线 (Bresenham 算法) ===
    delta_x = x2 - x1;
    delta_y = y2 - y1;
    uRow = x1;
    uCol = y1;

    if (delta_x > 0) incx = 1;
    else if (delta_x == 0) incx = 0;
    else
    {
        incx = -1;
        delta_x = -delta_x;
    }

    if (delta_y > 0) incy = 1;
    else if (delta_y == 0) incy = 0;
    else
    {
        incy = -1;
        delta_y = -delta_y;
    }

    if (delta_x > delta_y) distance = delta_x;
    else distance = delta_y;

    for (t = 0; t <= distance + 1; t++)
    {
        LCD_DrawPoint(uRow, uCol, color);
        xerr += delta_x;
        yerr += delta_y;
        if (xerr > distance)
        {
            xerr -= distance;
            uRow += incx;
        }
        if (yerr > distance)
        {
            yerr -= distance;
            uCol += incy;
        }
    }
}