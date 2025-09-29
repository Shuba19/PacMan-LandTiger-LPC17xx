/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_timer.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    timer.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/

#include "LPC17xx.h"
#include "timer.h"
#include "../GLCD/GLCD.h" 
#include "../GraphicManager/StartingScene.h"
#include "../CAN/CAN.h"
#include <stdio.h>

/******************************************************************************
** Function name:		Timer0_IRQHandler
**
** Descriptions:		Timer/Counter 0 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
int Game_Time = 60;
int PM_Direction = -1;
extern int IsVuln;
extern int GhRespawn;
extern void GameOver();
extern int CheckPosition(int Dir);
extern void SpawnPower_Pills(int actual_time);
extern CAN_msg msg;
extern int StatusGame;
int actual_world_tick;
void TIMER0_IRQHandler (void)
{	
	MusicManager();
	if(StatusGame != NormalOst)
	{
		LPC_TIM0->IR = 1;
		return;
	}
	if(actual_world_tick < WorldTick)
	{
		actual_world_tick++;
	}
	else
	{
		actual_world_tick = 0;
		Game_Time--;
		msg.data[0] = Game_Time;
		char str[3];
		if(Game_Time >= 10)
			sprintf(str, "%d", Game_Time);
		else
			sprintf(str, "0%d", Game_Time);
		GUI_Text(50, 12, (uint8_t *)str , White, Black);
		SpawnPower_Pills(60- Game_Time);	
		if(Game_Time == 57)
			FreeGhost();
		IsVuln = (IsVuln > 0)? IsVuln - 1: 0;
		if(Game_Time == 0)
		{
			PM_Direction = -1;
			GameOver();
		}
		CAN_wrMsg(2, &msg);
	}
  LPC_TIM0->IR = 1;			/* clear interrupt flag */
  return;
}


/******************************************************************************
** Function name:		Timer1_IRQHandler
**
** Descriptions:		Timer/Counter 1 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

void TIMER1_IRQHandler (void)
{
	static int counter = 0;
	if(PM_Direction == -1)
	{
		LPC_TIM1->IR = 1;			/* clear interrupt flag */
		return;
	}
	if(CheckPosition(PM_Direction))
	{
		MovePacMan(PM_Direction);
	}
  LPC_TIM1->IR = 1;			/* clear interrupt flag */
  return;
}

void TIMER2_IRQHandler (void)
{
	
  LPC_TIM2->IR = 1;			/* clear interrupt flag */
  return;
	static int cn = 10;
	static int tick_blinky = 0;
	if(GhRespawn)
	{
		tick_blinky =0;
		if(cn> 7)
		{
			cn--;
		}
		else
		{
			cn =0;
			LPC_TIM2->MR0 = ChaseMode;
			IsVuln = 0;
			GhRespawn = 0;
		}
	}
	else
	{
		if(IsVuln == 0)
		{
			if(tick_blinky == TickWaitBlinky )
			{
				if(cn < MaxDivSpeed)
					cn++;
				LPC_TIM2->MR0 = ChaseMode/(cn+1);
				tick_blinky = 0;
			}
			else
				tick_blinky++;
			SearchPacMan();
		}
		else
		{
			tick_blinky =0;
			cn = 0;
			EscapePacMan();
		}
	}
  LPC_TIM2->IR = 1;			/* clear interrupt flag */
  return;
}



uint16_t SinTable[45] =                                       /* ���ұ�                       */
{
    410, 467, 523, 576, 627, 673, 714, 749, 778,
    799, 813, 819, 817, 807, 789, 764, 732, 694, 
    650, 602, 550, 495, 438, 381, 324, 270, 217,
    169, 125, 87 , 55 , 30 , 12 , 2  , 0  , 6  ,   
    20 , 41 , 70 , 105, 146, 193, 243, 297, 353
};
extern NOTE current_note;
void TIMER3_IRQHandler (void)
{	
	static int sineticks=0;
	/* DAC management */	
	static int currentValue; 
	currentValue = SinTable[sineticks];
	currentValue -= 410;
	currentValue /= 1;
	currentValue += 410;
	LPC_DAC->DACR = currentValue <<6;
	sineticks++;
	if(sineticks==45) sineticks=0;
	LPC_TIM3->IR = 1;			/* clear interrupt flag */
	return;
}
/******************************************************************************
**                            End Of File
******************************************************************************/
