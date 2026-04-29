#include "wifi.h"
#include <string.h>

extern UART_HandleTypeDef huart1;

void wifi_ap_init(void)
{
    HAL_Delay(1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+RST\r\n", strlen("AT+RST\r\n"), 1000);
    HAL_Delay(3000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CWMODE=2\r\n", strlen("AT+CWMODE=2\r\n"), 1000);
    HAL_Delay(1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CWSAP=\"ESP8266\",\"12345678\",6,3\r\n",
                      strlen("AT+CWSAP=\"ESP8266\",\"12345678\",6,3\r\n"), 1000);
    HAL_Delay(1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CIPMUX=1\r\n", strlen("AT+CIPMUX=1\r\n"), 1000);
    HAL_Delay(1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CIPSERVER=1,8080\r\n",
                      strlen("AT+CIPSERVER=1,8080\r\n"), 1000);
    HAL_Delay(1000);

    // 使能NVIC中的USART1中断
    HAL_NVIC_EnableIRQ(USART1_IRQn);
    // 使能USART RXNE中断
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
    // 启动中断接收
    HAL_UART_Receive_IT(&huart1, &wifi_data, 1);
}

void wifi_sta_init(void)
{
    HAL_Delay(1000);
    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+RST\r\n", strlen("AT+RST\r\n"), 1000);
    HAL_Delay(3000);
    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CWMODE=1\r\n", strlen("AT+CWMODE=1\r\n"), 1000);
    HAL_Delay(1000);
    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CWJAP=\"vivo S12 Pro\",\"6gec9fbhjagy693\"\r\n",
                      strlen("AT+CWJAP=\"vivo S12 Pro\",\"6gec9fbhjagy693\"\r\n"), 5000);
    HAL_Delay(3000);
    HAL_UART_Transmit(&huart1, (uint8_t*)"AT+CIPMUX=1\r\n", strlen("AT+CIPMUX=1\r\n"), 1000);
    HAL_Delay(1000);

    // 使能NVIC中的USART1中断
    HAL_NVIC_EnableIRQ(USART1_IRQn);        /*超级重要下面这三个设置*/ 
    // 使能USART RXNE中断
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
    // 启动中断接收
    HAL_UART_Receive_IT(&huart1, &wifi_data, 1);
}

uint8_t wifi_data = 0;
uint8_t wifi_total_data[255];
volatile uint16_t wifi_total_data_len = 0;
volatile uint8_t wifi_data_received = 0;

void clear_wifi_total_data(void)
{
    wifi_total_data_len = 0;
    wifi_data_received = 0;
    for (int i = 0; i < 255; i++)
    {
        wifi_total_data[i] = 0;
    }
}

// UART中断回调函数
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART1)
    {
        // 测试用：翻转PA8状态，确认回调函数是否被调用
        static GPIO_PinState led_state = GPIO_PIN_RESET;
        led_state = !led_state;
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, led_state);

        // 正常处理
        wifi_total_data[wifi_total_data_len++] = wifi_data;
        wifi_data_received = 1;

        if(wifi_total_data_len >= 255)
            wifi_total_data_len = 0;

        HAL_UART_Receive_IT(&huart1, &wifi_data, 1);
    }
}

void wifi_send_data(uint8_t* data, uint16_t len)
{
    char cmd[100];

    sprintf(cmd, "AT+CIPSEND=0,%d\r\n", len);
    HAL_UART_Transmit(&huart1, (uint8_t*)cmd, strlen(cmd), 1000);
    HAL_Delay(300);

    HAL_UART_Transmit(&huart1, data, len, 1000);
    HAL_Delay(300);
}

uint8_t real_wifi_total_data[255] = {0};
volatile uint8_t real_wifi_total_data_len = 0;

void match_real_command(void)
{
    int j = 0;
    for (int i = 0; i <= wifi_total_data_len; i++)
    {
        if (wifi_total_data[i] == ':')
        {
            j = i + 1;
        }
    }

    for (int i = j; i < wifi_total_data_len; i++)
    {
        real_wifi_total_data[i - j] = wifi_total_data[i];
    }

}

void clear_real_wifi_total_data(void)
{
    real_wifi_total_data_len = 0;
    for (int i = 0; i < 255; i++)
    {
        real_wifi_total_data[i] = 0;
    }
}