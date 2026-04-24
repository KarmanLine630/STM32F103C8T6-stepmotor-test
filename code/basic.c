#include "basic.h"

/* LED 相关状态（本文件内未在逻辑中深入使用） */

uint8_t led_state=1;

/* 为 1 时表示允许发 PWM 并在中断里累计脉冲；到达目标脉冲后置 0 停止 */

uint8_t PWM_flag=0;

/* TIM2 PWM 脉冲计数（与目标步数比较，用于开环角度/行程） */

int pulse_num;



/* TIM2 通道 1 单次 PWM 周期结束回调：在允许运动时对每个脉冲递增计数 */

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)

{

	if(htim->Instance==TIM2)

	{

		if(htim->Channel==HAL_TIM_ACTIVE_CHANNEL_1)

		{

			if(PWM_flag==1)

			{

				pulse_num++;

			}

		}

	}

}



/* 将角度(度)换算为所需脉冲个数：一圈对应 A_CIRCLE*MIM 个脉冲 */

int motor_angle(int angle)

{

	int CNT;

	CNT=((1.0*angle)/(1.0*360))*(A_CIRCLE*MIM);

	return CNT;

}



/* mode 非 0 点亮 PA7，否则熄灭（用于指示是否在运动） */

void led_show(uint8_t mode)

{

	if(mode)

	{

		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_SET);

	}

	else

	{

		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_RESET);

	}

}



/* 当前按键电平；上一次扫描电平（用于边沿检测） */

uint8_t B1_state;

uint8_t B1_last_state;



/* 扫描 B1：检测到按下沿(高->低)时置 PWM_flag，允许步进电机开始累计脉冲 */

void key_scan()

{

	B1_state=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_10);

	

	if(B1_state==0 && B1_last_state==1)

	{

		PWM_flag=1;

	}

	

	

	B1_last_state=B1_state;

}



/* 主显示/运动任务：固定调用转 360°，并根据 PWM_flag 刷新指示灯 */

void DISPLAY()

{

	step_angel(360,3);

	if(PWM_flag==1)

	{

		led_show(1);

	}

	else

	{

		led_show(0);

	}

}



/* 按目标频率 FRE(Hz) 设置 TIM2 预分频；CCR1 固定占空相关值（与 ARR 配置配合） */

void PWM_SET(int FRE)

{

	TIM2->CCR1=36;

	TIM2->PSC=1000000/FRE-1;

}



/* 开环步进：按 speed 参与设定 PWM 频率，发够 angle 对应脉冲数后停 PWM 并清标志 */

void step_angel(int angle,float speed)

{

	PWM_SET(speed*3200);

	int counter=motor_angle(angle);

	if(PWM_flag==1)

	{

		HAL_TIM_PWM_Start_IT(&htim2,TIM_CHANNEL_1);

		if(pulse_num>=counter)

		{

			HAL_TIM_PWM_Stop_IT(&htim2,TIM_CHANNEL_1);

			pulse_num=0;

			PWM_flag=0;

		}

	}

}

