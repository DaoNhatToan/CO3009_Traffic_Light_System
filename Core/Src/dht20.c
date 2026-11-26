#include "dht20.h"

extern I2C_HandleTypeDef hi2c1;

HAL_StatusTypeDef DHT20_Init(void)
{
    return HAL_I2C_IsDeviceReady(
        &hi2c1,
        DHT20_ADDRESS,
        3,
        100
    );
}

HAL_StatusTypeDef DHT20_Read(DHT20_Data *data)
{
    if (data == NULL)
        return HAL_ERROR;

    /*
     * TODO:
     * Gui lenh do DHT20.
     * Cho cam bien hoan tat phep do.
     * Doc 6 byte du lieu.
     * Kiem tra bit BUSY.
     * Chuyen doi du lieu theo datasheet.
     */

    return HAL_ERROR;
}
