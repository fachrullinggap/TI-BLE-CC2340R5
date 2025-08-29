/*
 * Copyright (c) 2015-2019, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ======== empty.c ========
 */

 /* POSIX Header files*/
 #include <pthread.h>

 /* RTOS header files */
 #include <FreeRTOS.h>
 #include <task.h>

 /* Stack size in bytes */
 #define THREADSTACKSIZE 1024

/* For usleep() */
#include <unistd.h>
#include <stdint.h>
#include <stddef.h>

/* Driver Header files */
#include <ti/drivers/GPIO.h>
// #include <ti/drivers/I2C.h>
// #include <ti/drivers/SPI.h>
// #include <ti/drivers/Watchdog.h>
#include <ti/drivers/PWM.h>


/* Driver configuration */
#include "ti_drivers_config.h"

uint32_t duty = 0;
uint32_t dutyInc = 0;
uint32_t newTime = 50000;

/*
 *  ======== mainThread ========
 */
void *mainThread(void *arg0)
{
    /* 1 second delay */
    // uint32_t time = 1;

    uint32_t time = 50000;

    /* Call driver init functions */
    GPIO_init();
    // I2C_init();
    // SPI_init();
    // Watchdog_init();
    PWM_init();

    uint16_t pwmPeriod = 1000;
    PWM_Handle pwm1 = NULL;
    PWM_Params params;
    PWM_Params_init(&params);
    params.idleLevel = PWM_IDLE_LOW;
    params.dutyUnits = PWM_DUTY_US;
    params.dutyValue = 0;
    params.periodUnits = PWM_PERIOD_US;
    params.periodValue = pwmPeriod;
    pwm1 = PWM_open(CONFIG_PWM_0, &params);
    if (pwm1 == NULL) {
        while (1);
    }
    PWM_start(pwm1);

    /* Configure the LED pin */
    GPIO_setConfig(CONFIG_GPIO_LED_0, GPIO_CFG_OUT_STD | GPIO_CFG_OUT_LOW);

    /* Turn on user LED */
    GPIO_write(CONFIG_GPIO_LED_0, CONFIG_GPIO_LED_ON);

    while (1)
    {
        // sleep(time);
        // GPIO_toggle(CONFIG_GPIO_LED_0);

        PWM_setDuty(pwm1, duty);

        duty = (duty + dutyInc);

        if (duty == pwmPeriod || (!duty)){
            dutyInc = -dutyInc;
        }
        time = newTime;
        usleep(time);
    }
}

void emptyMain (void)
{
    pthread_t thread;
    pthread_attr_t attrs;
    struct sched_param priParam;
    int retc;

    /* Initialize the attributes structure with default values */
    pthread_attr_init(&attrs);

    /* Set priority, detach state, and stack size attributes */
    priParam.sched_priority = 5; // Lower the priority of this task
    retc = pthread_attr_setschedparam(&attrs, &priParam);
    retc |= pthread_attr_setdetachstate(&attrs, PTHREAD_CREATE_DETACHED);
    retc |= pthread_attr_setstacksize(&attrs, THREADSTACKSIZE);
    if (retc != 0)
    {
        /* failed to set attributes*/
        while (1) {}
    }

    retc = pthread_create(&thread, &attrs, mainThread, NULL);
    if (retc != 0)
    {
        /* pthread_create() failed*/
        while (1) {}
    }
}

void BLEConnectionEstablished(void)
{
    GPIO_write(CONFIG_GPIO_LED_GREEN, CONFIG_LED_ON);
}

void BLEConnectionTerminated(void)
{
    GPIO_write(CONFIG_GPIO_LED_GREEN, CONFIG_LED_OFF);
}

void evaluateNewCharacteristicValue(uint8_t newValue)
{
    // if (newValue == 0)
    // {
    //     GPIO_write(CONFIG_GPIO_LED_RED, CONFIG_LED_OFF);
    // }
    // else
    // {
    //     GPIO_write(CONFIG_GPIO_LED_RED, CONFIG_LED_ON);
    // }

    if(newValue <= 100)
    {
        duty = newValue * 10;
        dutyInc = 0;
        newTime = 50000;
    }
    else {
        duty = 0;
        dutyInc = 100;
        newTime = (newValue-100)*1000;
    }
}

