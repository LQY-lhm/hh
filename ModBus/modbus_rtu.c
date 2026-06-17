#include "modbus_rtu.h"
#include "usart.h"
#include <string.h>

static uint8_t rx_buffer[7];
static uint8_t rx_index = 0;

volatile uint16_t modbus_value = 0;
volatile uint8_t  modbus_new_data = 0;

static uint16_t CRC16_Modbus(uint8_t *buf, uint16_t len)
{
    uint16_t crc = 0xFFFF;
    for (uint16_t i = 0; i < len; i++) {
        crc ^= buf[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x0001)
                crc = (crc >> 1) ^ 0xA001;
            else
                crc >>= 1;
        }
    }
    return crc;
}

static int8_t ParseModbusFrame(uint8_t *frame)
{
    uint16_t recv_crc = (frame[6] << 8) | frame[5];
    uint16_t calc_crc = CRC16_Modbus(frame, 5);
    if (recv_crc != calc_crc)
        return -1;

    if (frame[1] != 0x03 || frame[2] != 0x02)
        return -1;

    uint16_t raw = (frame[3] << 8) | frame[4];
    modbus_value = raw;

    return 0;
}

void Modbus_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        rx_index++;

        if (rx_index >= 7)
        {
            if (ParseModbusFrame(rx_buffer) == 0) {
                modbus_new_data = 1;
            }
            rx_index = 0;
        }

        HAL_UART_Receive_IT(huart, &rx_buffer[rx_index], 1);
    }
}

void Modbus_RTU_Init(void)
{
    rx_index = 0;
    modbus_new_data = 0;
    modbus_value = 0;
    HAL_UART_Receive_IT(&huart1, &rx_buffer[0], 1);
}

