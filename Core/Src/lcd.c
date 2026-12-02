#include "lcd.h"

#define LCD_I2C_ADDRESS       (0x21U << 1)
#define LCD_COLUMNS           16U
#define LCD_ROWS              2U

/* Common PCF8574T backpack wiring:
 * P0=RS, P1=RW, P2=EN, P3=backlight, P4..P7=D4..D7.
 * Change these masks if the backpack uses a different pin mapping.
 */
#define LCD_PCF_RS             0x01U
#define LCD_PCF_RW             0x02U
#define LCD_PCF_EN             0x04U
#define LCD_PCF_BACKLIGHT      0x08U
#define LCD_PCF_DATA_MASK      0xF0U

extern I2C_HandleTypeDef hi2c1;

static HAL_StatusTypeDef LCD_WriteExpander(uint8_t value)
{
    value |= LCD_PCF_BACKLIGHT;
    return HAL_I2C_Master_Transmit(
        &hi2c1, LCD_I2C_ADDRESS, &value, 1, 20
    );
}

static HAL_StatusTypeDef LCD_PulseEnable(uint8_t value)
{
    HAL_StatusTypeDef status = LCD_WriteExpander(value | LCD_PCF_EN);
    if (status != HAL_OK)
    {
        return status;
    }

    return LCD_WriteExpander(value & (uint8_t)~LCD_PCF_EN);
}

static HAL_StatusTypeDef LCD_WriteNibble(uint8_t value, uint8_t mode)
{
    uint8_t output = (value & LCD_PCF_DATA_MASK) | mode;
    output &= (uint8_t)~LCD_PCF_RW;
    return LCD_PulseEnable(output);
}

static HAL_StatusTypeDef LCD_Send(uint8_t value, uint8_t mode)
{
    HAL_StatusTypeDef status = LCD_WriteNibble(value & 0xF0U, mode);
    if (status != HAL_OK)
    {
        return status;
    }

    return LCD_WriteNibble((uint8_t)(value << 4), mode);
}

static HAL_StatusTypeDef LCD_SendCommand(uint8_t command)
{
    return LCD_Send(command, 0U);
}

static HAL_StatusTypeDef LCD_SendData(uint8_t data)
{
    return LCD_Send(data, LCD_PCF_RS);
}

HAL_StatusTypeDef LCD_Init(void)
{
    HAL_StatusTypeDef status;

    status = LCD_WriteExpander(0U);
    if (status != HAL_OK)
    {
        return status;
    }
    HAL_Delay(50);

    /* Start the HD44780-compatible controller in 8-bit reset sequence. */
    status = LCD_WriteNibble(0x30U, 0U);
    if (status != HAL_OK) return status;
    HAL_Delay(5);

    status = LCD_WriteNibble(0x30U, 0U);
    if (status != HAL_OK) return status;
    HAL_Delay(1);

    status = LCD_WriteNibble(0x30U, 0U);
    if (status != HAL_OK) return status;
    HAL_Delay(1);

    status = LCD_WriteNibble(0x20U, 0U);
    if (status != HAL_OK) return status;
    HAL_Delay(1);

    status = LCD_SendCommand(0x28U); /* 4-bit, 2-line, 5x8 font */
    if (status != HAL_OK) return status;
    status = LCD_SendCommand(0x08U); /* Display off during setup */
    if (status != HAL_OK) return status;
    status = LCD_Clear();
    if (status != HAL_OK) return status;
    status = LCD_SendCommand(0x06U); /* Increment cursor, no display shift */
    if (status != HAL_OK) return status;

    return LCD_SendCommand(0x0CU); /* Display on, cursor and blink off */
}

HAL_StatusTypeDef LCD_Clear(void)
{
    HAL_StatusTypeDef status = LCD_SendCommand(0x01U);
    if (status == HAL_OK)
    {
        HAL_Delay(2);
    }
    return status;
}

HAL_StatusTypeDef LCD_SetCursor(uint8_t row, uint8_t col)
{
    if (row >= LCD_ROWS || col >= LCD_COLUMNS)
    {
        return HAL_ERROR;
    }

    uint8_t address = (row == 0U) ? col : (uint8_t)(0x40U + col);
    return LCD_SendCommand((uint8_t)(0x80U | address));
}

HAL_StatusTypeDef LCD_SendString(const char *str)
{
    if (str == NULL)
    {
        return HAL_ERROR;
    }

    while (*str != '\0')
    {
        HAL_StatusTypeDef status = LCD_SendData((uint8_t)*str++);
        if (status != HAL_OK)
        {
            return status;
        }
    }

    return HAL_OK;
}

HAL_StatusTypeDef LCD_SendNumber(int number)
{
    char buffer[12];
    char reversed[10];
    uint8_t length = 0;
    uint8_t digits = 0;
    uint32_t value;

    if (number < 0)
    {
        buffer[length++] = '-';
        value = 0U - (uint32_t)number;
    }
    else
    {
        value = (uint32_t)number;
    }

    do
    {
        reversed[digits++] = (char)('0' + value % 10U);
        value /= 10U;
    } while (value != 0U && digits < sizeof(reversed));

    while (digits > 0U)
    {
        buffer[length++] = reversed[--digits];
    }
    buffer[length] = '\0';

    return LCD_SendString(buffer);
}
