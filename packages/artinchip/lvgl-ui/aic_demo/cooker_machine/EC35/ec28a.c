#include "ec28a.h"


#define ENCODER_A_PIN     	rt_pin_get("PD.20")
#define ENCODER_B_PIN     	rt_pin_get("PD.21")
#define ENCODER_Key_PIN     rt_pin_get("PD.18")

#define EC11_A_Now          rt_pin_read(ENCODER_A_PIN)
#define EC11_B_Now          rt_pin_read(ENCODER_B_PIN)
#define	EC11_Key            rt_pin_read(ENCODER_Key_PIN)

#define MSEC_Timer "hrtimer1"

#define PIT_SOURCE_CLOCK CLOCK_GetFreq(kCLOCK_OscClk)
 
rt_device_t Hrtimer1_dev = RT_NULL;

extern uint8_t EC11_Flage;
extern uint8_t EC11_type[5];

int16_t Num = 5;
int16_t Btn_Pressed = 0;
 

/* Timer1 timeout callback function */
static rt_err_t Hrtimer1_cb(rt_device_t dev, rt_size_t size)          
{
    EC11_Hander(Encoder_EC11_Scan());
    return RT_EOK;
}

void PIT_Tick_Init(void)
{
	rt_err_t ret=0;
    rt_hwtimerval_t tm = {0};
    rt_hwtimer_mode_t mode = HWTIMER_MODE_PERIOD;
	/***开一个定时器 ***/
    Hrtimer1_dev = rt_device_find(MSEC_Timer);
    if (Hrtimer1_dev == RT_NULL) rt_kprintf("Can't find %s device!\n", MSEC_Timer);
    /* Open the device in read-write mode */
    ret = rt_device_open(Hrtimer1_dev, RT_DEVICE_OFLAG_RDWR);
    if (ret != RT_EOK) rt_kprintf("Failed to open %s device!\n", MSEC_Timer);

    tm.sec = 0;
    tm.usec = 1000;               //1ms
    rt_device_set_rx_indicate(Hrtimer1_dev, Hrtimer1_cb);

    ret = rt_device_control(Hrtimer1_dev, HWTIMER_CTRL_MODE_SET, &mode);
    if (ret != RT_EOK) rt_kprintf("Failed to set mode! ret is %d\n", ret);

    if (!rt_device_write(Hrtimer1_dev, 0, &tm, sizeof(tm))) {
        rt_kprintf("set timeout value failed\n");
    }
}
 
//定时器中断	    
void PIT_IRQHandler(void)
{
    /* Clear interrupt flag.*/
    //PIT_ClearStatusFlags(PIT, kPIT_Chnl_0, kPIT_TimerFlag);
}
 
//*******************************************************************/
//初始化EC11旋转编码器相关参数
//EC11旋转编码器的类型-->>  unsigned char Set_EC11_TYPE  <<--  ：0----一定位对应一脉冲；1（或非0）----两定位对应一脉冲。
//返回
//详解：对EC11旋转编码器的连接IO口做IO口模式设置。以及将相关的变量进行初始化
//*******************************************************************/
void EC11_Init(void)
{	
	rt_base_t mode = PIN_MODE_INPUT;

	rt_pin_mode(ENCODER_A_PIN, mode);
	rt_pin_mode(ENCODER_B_PIN, mode);
	rt_pin_mode(ENCODER_Key_PIN, mode);
	//避免上电时EC11旋钮位置不确定导致一次动作误判
	EC11_A_Last = EC11_A_Now;
	EC11_B_Last = EC11_B_Now;
 
	//----------------清除按键计数器和标志位----------------//
	EC11_KEY_COUNT = 0;                     //EC11按键动作计数器
	EC11_KEY_DoubleClick_Count = 0;         //EC11按键双击动作计数器
	FLAG_EC11_KEY_ShotClick = 0;            //EC11按键短按动作标志
	FLAG_EC11_KEY_LongClick = 0;            //EC11按键长按动作标志
	FLAG_EC11_KEY_DoubleClick = 0;          //EC11按键双击动作标志
	
	PIT_Tick_Init();						//初始化定时器
}

//*******************************************************************/
//根据对应形参EC11_Value实现对应功能
//EC11_Value
//返回
//旋转编码器的功能封装函数，可以跟据自己的想法填入对应实现的功能
//*******************************************************************/
void EC11_Hander(uint8_t EC11_Value)
{
  if(0<EC11_Value && 6>EC11_Value){
    EC11_Flage ++;
    if(EC11_Flage > 4)EC11_Flage = 0;
  }

	if (EC11_Value == 1) //反转
	{
		//--------编码器反转动作代码--------//
    EC11_type[EC11_Flage] = 1;
		//rt_kprintf("dir -\r\n");
		Num--;
	}
	else if (EC11_Value == 2)    //正转
	{
		//--------编码器正转动作代码--------//
    EC11_type[EC11_Flage] = 2;
		//rt_kprintf("dir +\r\n");
		Num++;
	}
	else if (EC11_Value == 3)    //按压一次
	{
		//--------编码器按键按压一次代码--------//
    EC11_type[EC11_Flage] = 3;
		//rt_kprintf("press key\r\n");
		Btn_Pressed = 1;
	}
	else if (EC11_Value == 4)    //双击
	{
		//--------编码器按键双击代码-------//
		//rt_kprintf("dobule key\r\n");
	}	
	else if (EC11_Value == 5)    //长按
	{
		//--------编码器按键长按代码-------//
    EC11_type[EC11_Flage] = 5;
		//rt_kprintf("long key\r\n");
	}	
}
 
//*******************************************************************/
//扫描EC11旋转编码器的动作并将参数返回给动作分析函数使用
//EC11旋转编码器的类型-->>  unsigned char Set_EC11_TYPE  <<--  ：0----一定位对应一脉冲；1（或非0）----两定位对应一脉冲
//EC11旋转编码器的扫描结果-->>  char ScanResult  -->>  0：无动作；1：正转； -1：反转；2：只按下按键；3：按着按键正转；-3：按着按键反转
//只扫描EC11旋转编码器有没有动作，不关心是第几次按下按键或长按或双击。返回值直接作为形参传给 [ void Encoder_EC11_Analyze(char EC11_Value); ] 函数使用
//*******************************************************************/
char Encoder_EC11_Scan(void)
{
	//以下储存A、B上一次值的变量声明为静态全局变量，方便对EC11对应的IO口做初始化
	//  static char EC11_A_Last = 0;
	//  static char EC11_B_Last = 0;
	char ScanResult = 0;    //返回编码器扫描结果，用于分析编码器的动作
	
	//返回值的取值：   0：无动作；      1：正转；   2：反转；  
	//                 3：只按下按键；  4：双击；   5：长按
	//======================================================//
              
	if (EC11_A_Now != EC11_A_Last)   //以A为时钟，B为数据。正转时AB反相，反转时AB同相
	{
		if (EC11_A_Now == 0)
		{
			if (EC11_B_Now == 1)      	//只需要采集A的上升沿或下降沿的任意一个状态，若A下降沿时B为1，正转
				 ScanResult = 1;     	//正转
			else                    	//反转
				 ScanResult = 2;
			}
			EC11_A_Last = EC11_A_Now;   //更新编码器上一个状态暂存变量
			EC11_B_Last = EC11_B_Now;   //更新编码器上一个状态暂存变量
	}
 
	//>>>>>>>>>>>>>>>>编码器按键按下处理程序<<<<<<<<<<<<<<<<//
	if (EC11_Key == 0)     //====检测到按键按下====//
	{
		if (EC11_KEY_COUNT<10000)    				//打开按键按下时间定时器
			EC11_KEY_COUNT++;
		if (EC11_KEY_COUNT > KEY_COUNT_DESHAKING)   //按下按键时间到达消抖时间时
		{                                           //置位短按按键标志
			FLAG_EC11_KEY_ShotClick = 1;
		}
		if ((EC11_KEY_DoubleClick_Count > 0) && (EC11_KEY_DoubleClick_Count <= KEY_COUNT_DUALCLICKTIME))   //松开按键后，又在定时器在双击时间内按下按键
		{                                                                                               	//置位双击按键标志
			FLAG_EC11_KEY_DoubleClick = 1;
		}
		if (EC11_KEY_COUNT > KEY_COUNT_LONGTIME)    //按下按键时间到达长按时间
		{                                           //置位长按按键标志并复位短按按键标志
			FLAG_EC11_KEY_LongClick = 1;
			FLAG_EC11_KEY_ShotClick = 0;
		}
	}
	else//====检测到按键松开====//     
	{
		if (EC11_KEY_COUNT < KEY_COUNT_DESHAKING)    //没到消抖时长就松开按键，复位所有定时器和按键标志
		{
			EC11_KEY_COUNT = 0;
			FLAG_EC11_KEY_ShotClick = 0;
			FLAG_EC11_KEY_LongClick = 0;
			FLAG_EC11_KEY_DoubleClick = 0;
			EC11_KEY_DoubleClick_Count = 0;
		}
		else
		{
			if (FLAG_EC11_KEY_ShotClick == 1)        //短按按键定时有效期间
			{
				if ((FLAG_EC11_KEY_DoubleClick == 0) && (EC11_KEY_DoubleClick_Count >= 0))//记录第一次按下动作，使如果还能在规定时间内按下第二次，就可以执行满足下一行代
				{
					EC11_KEY_DoubleClick_Count++;
				}
				if ((FLAG_EC11_KEY_DoubleClick == 1) && (EC11_KEY_DoubleClick_Count <= KEY_COUNT_DUALCLICKTIME))   	//如果在规定双击时间内再次按下按键
				{                                                                                               	//认为按键是双击动作
					FLAG_EC11_KEY_DoubleClick = 2;
				}
				if ((FLAG_EC11_KEY_DoubleClick == 0) && (EC11_KEY_DoubleClick_Count > KEY_COUNT_DUALCLICKTIME))    //如果没有在规定双击时间内再次按下按键
				{
				  FLAG_EC11_KEY_ShotClick = 0;   				
				}	                                                      //认为按键是单击动作
			}
			if (FLAG_EC11_KEY_LongClick == 1)//检测到长按按键松开
			{
				  Flag = 1;
			}
		}
	}
	//>>>>>>>>>>>>>>>>编码器按键分析处理程序<<<<<<<<<<<<<<<<//
	if (EC11_KEY_COUNT > KEY_COUNT_DESHAKING)    //短按按键延时到了时间
	{
		//短按按键动作结束代码
		if ((FLAG_EC11_KEY_ShotClick == 0) && (FLAG_EC11_KEY_DoubleClick != 2)&& (FLAG_EC11_KEY_LongClick != 1))
		{
			//--------短按按键动作结束代码--------//
			ScanResult = 3;
			//--------清除标志位--------//
			EC11_KEY_COUNT = 0;
			EC11_KEY_DoubleClick_Count = 0;
			FLAG_EC11_KEY_DoubleClick = 0;
		}
		else if ((FLAG_EC11_KEY_LongClick == 1) && (EC11_KEY_COUNT >= KEY_COUNT_LONGTIME))  //连续长按按键按下代码
		{
			//-------连续长按按键按下代码--------//
			if (Flag == 0)        
			{
				ScanResult = 5;
				Flag = 2;
			}
			else if (Flag == 1)//检测长按松开时
			{
				Flag = 0;
				 //--------清除标志位--------//
				EC11_KEY_COUNT = 0;
				EC11_KEY_DoubleClick_Count = 0;
				FLAG_EC11_KEY_ShotClick = 0;
				FLAG_EC11_KEY_DoubleClick = 0;
			}	
		}
		//双击按键动作结束代码
		if ((FLAG_EC11_KEY_DoubleClick == 2) && (EC11_KEY_DoubleClick_Count > 0) && (EC11_KEY_DoubleClick_Count <= KEY_COUNT_DUALCLICKTIME))
		{
			//--------双击按键动作结束代码--------//
			ScanResult = 4;
			//--------清除标志位--------//
			EC11_KEY_COUNT = 0;
			EC11_KEY_DoubleClick_Count = 0;
			FLAG_EC11_KEY_ShotClick = 0;
			FLAG_EC11_KEY_DoubleClick = 0;
		}
	}
	return ScanResult;
}
 
/*返回检测到的Count数目*/
int16_t EC11_Count_Get(void)
{
	return Num;
}

/*返回检测到的按键事件*/
rt_err_t EC11_Press_Get(void)
{
	if(Btn_Pressed == 1)
	{
		Btn_Pressed = 0;
		return RT_EOK;
	}
	
	return RT_ERROR;
}

/*设置Count数目*/
void EC11_Count_Set(int16_t cnt)
{
	Num = cnt;
}
 