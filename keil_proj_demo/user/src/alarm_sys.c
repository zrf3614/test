/*前面的定义基本参考user_beep.c文件*/
#include "alarm_sys.h"
#include "stm32h7xx_hal.h"
#include "buzzer.h"   /* 蜂鸣器驱动的函数声明 */
#include "led.h"      /* LED 驱动的函数声明 */
#define LED_COUNT   4U
#define MODE_STANDBY 0U   /* 待机 */
#define MODE_RUN     1U   /* 运行 */
#define MODE_ALARM   2U   /* 报警 */
void blink_led(uint8_t led_num, uint16_t times, uint32_t delay_ms)
{
    uint16_t i = 0U;
    if (led_num > LED_COUNT)   /* 判断：编号 1~4 */
    {
        return;
    }
    for (i = 0U; i < times; i++) /* 循环：闪 times 次 */
    {
        led_on(led_num);
        HAL_Delay(delay_ms);
        led_off(led_num);
        HAL_Delay(delay_ms);
    }
}

void beep(uint32_t beep_ms)
{
    buzzer_on();
    HAL_Delay(beep_ms);
    buzzer_off();
}
void alarm_sys_func(void)
{
    static uint8_t mode = MODE_STANDBY;  

    switch (mode)
    {
        case MODE_STANDBY:      /* 待机：不响、不闪 */
            buzzer_off();
            HAL_Delay(200U);   /*本来没加的，AI修正*/
            mode = MODE_RUN;
            break;

        case MODE_RUN:          /* 运行：只流水灯 */
            blink_led(1U, 2U, 300U);
            blink_led(2U, 2U, 300U);
            blink_led(3U, 2U, 300U);
            blink_led(4U, 2U, 300U);
            mode = MODE_ALARM;
            break;

        case MODE_ALARM:        /* 报警：加速闪 + 蜂鸣器间隔响 */
            blink_led(1U, 1U, 100U);
            blink_led(2U, 1U, 100U);
            blink_led(3U, 1U, 100U);
            blink_led(4U, 1U, 100U);
            beep(50U);
            HAL_Delay(100U);
            mode = MODE_STANDBY;
            break;

        default:
            break;
    }
}