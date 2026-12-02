#ifndef DHT20_H
#define DHT20_H

#include "main.h"

#define DHT20_ADDRESS (0x38 << 1)

typedef struct
{
    float temperature;
    float humidity;
} DHT20_Data;

HAL_StatusTypeDef DHT20_Init(void);

HAL_StatusTypeDef DHT20_StartMeasurement(void);

HAL_StatusTypeDef DHT20_Read(DHT20_Data *data);

#endif
