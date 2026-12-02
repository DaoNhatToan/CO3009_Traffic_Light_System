#include "dht20.h"

extern I2C_HandleTypeDef hi2c1;

static uint8_t DHT20_CalculateCRC(const uint8_t *data, uint8_t length)
{
    uint8_t crc = 0xFF;

    for (uint8_t i = 0; i < length; i++)
    {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++)
        {
            crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) :
                                 (uint8_t)(crc << 1);
        }
    }

    return crc;
}

HAL_StatusTypeDef DHT20_Init(void)
{
    HAL_StatusTypeDef status = HAL_I2C_IsDeviceReady(
        &hi2c1,
        DHT20_ADDRESS,
        3,
        100
    );

    if (status != HAL_OK)
    {
        return status;
    }

    uint8_t command = 0x71;
    uint8_t sensor_status;
    status = HAL_I2C_Master_Transmit(
        &hi2c1, DHT20_ADDRESS, &command, 1, 100
    );
    if (status != HAL_OK)
    {
        return status;
    }

    HAL_Delay(10);
    status = HAL_I2C_Master_Receive(
        &hi2c1, DHT20_ADDRESS, &sensor_status, 1, 100
    );
    if (status != HAL_OK)
    {
        return status;
    }

    if ((sensor_status & 0x08) == 0)
    {
        command = 0xBA;
        status = HAL_I2C_Master_Transmit(
            &hi2c1, DHT20_ADDRESS, &command, 1, 100
        );
        if (status != HAL_OK)
        {
            return status;
        }

        HAL_Delay(30);
        command = 0x71;
        status = HAL_I2C_Master_Transmit(
            &hi2c1, DHT20_ADDRESS, &command, 1, 100
        );
        if (status != HAL_OK)
        {
            return status;
        }
        HAL_Delay(10);
        status = HAL_I2C_Master_Receive(
            &hi2c1, DHT20_ADDRESS, &sensor_status, 1, 100
        );
        if (status != HAL_OK)
        {
            return status;
        }
        if ((sensor_status & 0x08) == 0)
        {
            return HAL_ERROR;
        }
    }

    return HAL_OK;
}

HAL_StatusTypeDef DHT20_StartMeasurement(void)
{
    uint8_t command[3] = {0xAC, 0x33, 0x00};
    return HAL_I2C_Master_Transmit(
        &hi2c1, DHT20_ADDRESS, command, sizeof(command), 100
    );
}

HAL_StatusTypeDef DHT20_Read(DHT20_Data *data)
{
    if (data == NULL)
        return HAL_ERROR;

    uint8_t raw[7];
    HAL_StatusTypeDef status = HAL_I2C_Master_Receive(
        &hi2c1, DHT20_ADDRESS, raw, sizeof(raw), 100
    );
    if (status != HAL_OK)
    {
        return status;
    }

    if ((raw[0] & 0x80) != 0)
    {
        return HAL_BUSY;
    }

    if (DHT20_CalculateCRC(raw, 6) != raw[6])
    {
        return HAL_ERROR;
    }

    uint32_t raw_humidity =
        ((uint32_t)raw[1] << 12) |
        ((uint32_t)raw[2] << 4) |
        ((uint32_t)raw[3] >> 4);
    uint32_t raw_temperature =
        (((uint32_t)raw[3] & 0x0F) << 16) |
        ((uint32_t)raw[4] << 8) |
        raw[5];

    data->humidity = (float)raw_humidity * 100.0f / 1048576.0f;
    data->temperature =
        (float)raw_temperature * 200.0f / 1048576.0f - 50.0f;

    return HAL_OK;
}
