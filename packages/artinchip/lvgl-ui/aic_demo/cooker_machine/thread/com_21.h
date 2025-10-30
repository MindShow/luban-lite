#ifndef TEST_THREAD_H
#define TEST_THREAD_H
#include <rtthread.h>
#include <rtdevice.h>
#include <rtdbg.h>
#include "aic_osal.h"

#ifdef __cplusplus
extern "C" {
#endif

#define TEST_INSTRUCT 0x11
#define DATA_LEN      0x0030

extern uint8_t Nonpot;
extern uint8_t SEND_SING;
extern uint8_t working_flag;

extern uint16_t value_heating_time;
extern uint16_t value_fire_power;
extern uint16_t value_rotate_mode;

extern int Makeing_Time; 

struct AutoCooker{
  uint16_t Make_Time  : 16;
  uint8_t C_Power     : 8;
  uint8_t C_Way       : 8;
}__attribute__((packed));


rt_uint32_t get_thread_count(void);
int Uart2_thre_Init(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif //TEST_THREAD_H