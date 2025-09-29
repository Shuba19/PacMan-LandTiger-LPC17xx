/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "RIT.h"
#include "../GraphicManager/StartingScene.h"

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

int GameStarted = 0;
volatile int down = 0;
extern int Paused;
extern int PM_Direction;
extern void Pause_PacMan();
extern void Create_New_Game();
void RIT_IRQHandler (void)
{	
	if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){	
		/* Joytick UP pressed */
		PM_Direction = Up;
	}
	if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){	
		/* Joytick DOWN		pressed */
		PM_Direction = Down;
	}
	if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){	
		/* Joytick UP pressed */
		PM_Direction = Left;
	}
	if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){	
		/* Joytick UP pressed */
		PM_Direction = Right;
	}
	/* button management */
	if(down>=1){ 
		if((LPC_GPIO2->FIOPIN & (1<<10)) == 0){	/* KEY1 pressed */
			switch(down){				
				case 2:				/* pay attention here: please see slides 19_ to understand value 2 */
					if(!GameStarted)
					{
						GameStarted = 1;
						Create_New_Game();
					}
					else
						Pause_PacMan();
					break;
				default:
					break;
			}
			down++;
		}
		else {	/* button released */
			down=0;			
			NVIC_EnableIRQ(EINT0_IRQn);							 /* enable Button interrupts			*/
			LPC_PINCON->PINSEL4    |= (1 << 20);     /* External interrupt 0 pin selection */
		}
	}
 else{
			if(down==1)
				down++;
	} 
  LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
	
  return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
