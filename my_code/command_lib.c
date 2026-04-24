#include "command_lib.h"
#include "wifi.h"
#include <string.h>

void open_light(void)
{
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
}

void close_light(void)
{
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
}

void check_command(uint8_t* wifi_total_data)
{
    // 查找+IPD格式的数据
    char* cmd = strstr((char*)wifi_total_data, "+IPD");
    if(cmd != NULL)
    {
        // 找到数据部分
        char* data = strchr(cmd, ':');
        if(data != NULL)
        {
            // 处理命令
            if(data[1] == '1')
            {
                open_light();
            }
            else if(data[1] == '0')
            {
                close_light();
            }
        }
        // 清空缓冲区
        clear_wifi_total_data();
    }
}