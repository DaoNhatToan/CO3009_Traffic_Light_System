#ifndef LCD_H
#define LCD_H

#include "main.h"

HAL_StatusTypeDef LCD_Init(void);

HAL_StatusTypeDef LCD_Clear(void);

HAL_StatusTypeDef LCD_SetCursor(uint8_t row, uint8_t col);

HAL_StatusTypeDef LCD_SendString(const char *str);

HAL_StatusTypeDef LCD_SendNumber(int number);

#endif
