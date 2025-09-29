#include "StartingScene.h"
extern POSITION Player;
extern int current_lives;
void SingleArch(int x, int y, int flip)
{
	switch(flip)
	{
		case Us:
			LCD_DrawLine(x+1,y+4,x+1,y+6,Blue);
			LCD_DrawLine(x+5,y+4,x+5,y+6,Blue);
			LCD_DrawLine(x+2,y+3,x+4,y+3,Blue);
			break;
		case Ds:			
			LCD_DrawLine(x+1,y,x+1,y+2,Blue);
			LCD_DrawLine(x+5,y,x+5,y+2,Blue);
			LCD_SetPoint(x+2,y+3,Blue);
			LCD_SetPoint(x+3,y+3,Blue);
			LCD_SetPoint(x+4,y+3,Blue);
			break;
		case Ls:
			LCD_DrawLine(x+4,y+1,x+6,y+1,Blue);
			LCD_DrawLine(x+4,y+5,x+6,y+5,Blue);
			LCD_DrawLine(x+3,y+2,x+3,y+4,Blue);
			break;
		case Rs:
			LCD_DrawLine(x,y+1,x+2,y+1,Blue);
			LCD_DrawLine(x,y+5,x+2,y+5,Blue);
			LCD_DrawLine(x+3,y+2,x+3,y+4,Blue);
			break;
		default:
			break;
	}
}
void Angle(int x, int y, int flip, int single)
{
	switch(flip)
	{
		case UL:
			LCD_DrawLine(x+1,y+3,x+1,y+6,Blue);			
			LCD_DrawLine(x+3,y+1,x+6,y+1,Blue);
			LCD_SetPoint(x+2,y+2,Blue);
			LCD_SetPoint(x+2,y+3,Blue);
			LCD_SetPoint(x+3,y+2,Blue);
			if(single)
				return;
			LCD_SetPoint(x+5,y+5,Blue);
			LCD_SetPoint(x+5,y+6,Blue);
			LCD_SetPoint(x+6,y+5,Blue);
			break;
		case UR:
			LCD_DrawLine(x,y+1,x+3,y+1,Blue);			
			LCD_DrawLine(x+5,y+3,x+5,y+6,Blue);
			LCD_SetPoint(x+3,y+2,Blue);
			LCD_SetPoint(x+4,y+2,Blue);
			LCD_SetPoint(x+4,y+3,Blue);
			if(single)
				return;
			LCD_SetPoint(x,y+5,Blue);
			LCD_SetPoint(x+1,y+5,Blue);
			LCD_SetPoint(x+1,y+6,Blue);
			break;
		case DL:
			LCD_DrawLine(x+1,y,x+1,y+3,Blue);			
			LCD_DrawLine(x+3,y+5,x+6,y+5,Blue);
			LCD_SetPoint(x+2,y+3,Blue);
			LCD_SetPoint(x+2,y+4,Blue);
			LCD_SetPoint(x+3,y+4,Blue);
			if(single)
				return;
			LCD_SetPoint(x+5,y,Blue);
			LCD_SetPoint(x+5,y+1,Blue);
			LCD_SetPoint(x+6,y+1,Blue);
			break;
		case DR:
			LCD_DrawLine(x,y+5,x+3,y+5,Blue);			
			LCD_DrawLine(x+5,y,x+5,y+3,Blue);
			LCD_SetPoint(x+4,y+3,Blue);
			LCD_SetPoint(x+4,y+4,Blue);
			LCD_SetPoint(x+3,y+4,Blue);
			if(single)
				return;
			LCD_SetPoint(x,y+1,Blue);
			LCD_SetPoint(x+1,y+1,Blue);
			LCD_SetPoint(x+1,y,Blue);
			break;
		default:
			break;
	}
}
void L_Angle(int x, int y, int flip)
{
	switch(flip)
	{
		case UL:
			LCD_SetPoint(x+5,y+5,Blue);
			LCD_SetPoint(x+5,y+6,Blue);
			LCD_SetPoint(x+6,y+5,Blue);
			break;
		case UR:
			LCD_SetPoint(x,y+5,Blue);
			LCD_SetPoint(x+1,y+5,Blue);
			LCD_SetPoint(x+1,y+6,Blue);
			break;
		case DL:
			LCD_SetPoint(x+5,y,Blue);
			LCD_SetPoint(x+5,y+1,Blue);
			LCD_SetPoint(x+6,y+1,Blue);
			break;
		case DR:
			LCD_SetPoint(x,y+1,Blue);
			LCD_SetPoint(x+1,y+1,Blue);
			LCD_SetPoint(x+1,y,Blue);
			break;
		default:
			break;
	}
}
void DrawPlayerFull(int x, int y)
{
	int k;
	LCD_DrawLine(x+2,y,x+4,y,Yellow);	
	LCD_DrawLine(x+1,y+1,x+5,y+1,Yellow);
	for(k = 0;k<3;k++)
		LCD_DrawLine(x,y+2+k,x+6,y+2+k,Yellow);
	LCD_DrawLine(x+1,y+5,x+5,y+5,Yellow);	
	LCD_DrawLine(x+2,y+6,x+4,y+6,Yellow);	
}



void Single_Vertical_Wall(int x, int y, int flip)
{
	if(flip)
		LCD_DrawLine(x+5,y,x+5,y+B_Space,Blue);
	else		
		LCD_DrawLine(x+1,y,x+1,y+B_Space,Blue);			
}
void Single_Horizontal_Wall(int x, int y, int flip)
{
	if(flip)
		LCD_DrawLine(x,y+1,x+B_Space,y+1,Blue);			
	else		
		LCD_DrawLine(x,y+5,x+B_Space,y+5,Blue);				
}
void VerticalWall(int x, int y)
{
	LCD_DrawLine(x+1,y,x+1,y+B_Space,Blue);			
	LCD_DrawLine(x+5,y,x+5,y+ B_Space,Blue);
}
void HorizontalWall(int x,int y)
{
		LCD_DrawLine(x,y+1,x+B_Space,y+1,Blue);			
		LCD_DrawLine(x,y+5,x+B_Space,y+5,Blue);
}

void GhostGate(int x, int y, int type)
{
			LCD_DrawLine(x,y+2,x+B_Space-1,y+2,Magenta);
			LCD_DrawLine(x,y+3,x+B_Space-1,y+3,Magenta);
			LCD_DrawLine(x,y+4,x+B_Space-1,y+4,Magenta);
			if(type == LG)
			{
				LCD_DrawLine(x,y+1,x,y+B_Space-2, Blue);
			}
			if(type == RG)
			{
				LCD_DrawLine(x+B_Space-1,y+1,x+B_Space-1,y+B_Space-2, Blue);
			}
}
void EraseBlock()
{	
	int i,j;
	for(i = 0; i < B_Space;i++)
		for(j = 0; j < B_Space;j++)
			LCD_SetPoint(x_map+Player.x*B_Space+i,y_map+ Player.y*B_Space+j, Black);
	return;
}
void DrawGhost(int x, int y, int vuln)
{
	int i,j;
	static int VulnPhase = 0;
	uint16_t body, eyes;
	body = Red;
	eyes = Black;
	if(vuln)
	{
		body =(VulnPhase)?Blue2:White;
		eyes =(VulnPhase)?White:Blue2;
		VulnPhase = !VulnPhase;
	}
	for(i = 2; i <5; i++)		
		LCD_SetPoint(x+i,y,body);	
	for(i = 1; i <6; i++)	
		for(j =1; j <6; j++)	
			LCD_SetPoint(x+i,y+j,body);	
	LCD_SetPoint(x,y+6,body);	
	LCD_SetPoint(x,y+5,body);
	LCD_SetPoint(x+2,y+6,body);
	LCD_SetPoint(x+4,y+6,body);
	LCD_SetPoint(x+6,y+6,body);
	LCD_SetPoint(x+6,y+5,body);
	LCD_SetPoint(x+2,y+2,eyes);
	LCD_SetPoint(x+4,y+2,eyes);
}
void DrawPowerPills(int x, int y)
{
		LCD_SetPoint(x+3,y,GreenGemBorder);
		LCD_SetPoint(x+3,y+6,GreenGemBorder);			
		int i,j;
	for(i = 1; i < 6; i++)
		for(j = 2; j < 5; j++)
				LCD_SetPoint(x+i, j+y, GreenGemBorder);
	for(j = 2; j < 5; j++)
	{
				LCD_SetPoint(x+j, y+1, GreenGemBorder);
				LCD_SetPoint(x+j, y+5, GreenGemBorder);
	}
	LCD_SetPoint(x+2, y+3, GreenGem);
	LCD_SetPoint(x+3, y+3, GreenGem);
	LCD_SetPoint(x+4, y+3, GreenGem);
	LCD_SetPoint(x+3, y+2, GreenGem);
	LCD_SetPoint(x+3, y+4, GreenGem);
}
void DrawBlock(char c, int  x, int y)
	{
	int k,l;
	l = y;
	switch(c)
	{
		case 'Q':
			VerticalWall(x,y);
			break;
		case 'W':
			HorizontalWall(x,y);
			break;
		case 'E':
			Angle(x,y, UL,0);
			break;
		case 'R':
			Angle(x,y, UR,0);				
			break;
		case 'T':	
			Angle(x,y, DL,0);
			break;
		case 'Y':
			Angle(x,y, DR,0);
			break;
		case 'X':
			LCD_SetPoint(x+3,y+3,Magenta);
			break;
		case 'B': //Super Pills			
			DrawPowerPills(x,y);
			break;
		case 'G'://Ghost
			DrawGhost(x,y,0);
			break;
		case 'C':
			DrawPlayerFull(x, y);
			break;
		case 'U':
			Single_Horizontal_Wall(x,y,1);
			break;
		case 'I':
			Single_Horizontal_Wall(x,y,0);
			break;
		case 'H':
			Single_Vertical_Wall(x,y,Sx);
			break;
		case 'J':
			Single_Vertical_Wall(x,y,Dx);
			break;
		case 'O':
			Angle(x,y, UL,1);
			break;
		case 'o':
			L_Angle(x,y, UL);
			break;
		case 'P':
			Angle(x,y, UR,1);				
			break;		
		case 'p':
			L_Angle(x,y, UR);				
			break;
		case 'K':	
			Angle(x,y, DL,1);
			break;
		case 'k':	
			L_Angle(x,y, DL);
			break;
		case 'L':
			Angle(x,y, DR,1);
			break;
		case 'l':	
			L_Angle(x,y, DR);
			break;		
		case '<':
			GhostGate(x,y,LG);
			break;	
		case 'Z':
			GhostGate(x,y,MID);
			break;	
		case '>':
			GhostGate(x,y,RG);
			break;		
		case 'a':
			SingleArch(x,y,Us);
			break;	
		case 's':
			SingleArch(x,y,Ds);
		case 'z':
			SingleArch(x,y,Ls);
			break;
		case 'N':
			break;
		default:
			break;
	}
	return;
}
void EraseLife()
{
	int x = x_map+(current_lives-1)*10 + (current_lives-1)*4 +5;
	int y = y_map+(H+1)*B_Space;
	int i,j;
	for(i = 0; i < 10; i++)
		for(j = 0; j < 10; j++)
			LCD_SetPoint(x+i,y+j,Black);
}

void DrawLife()
{
	int x = x_map+(current_lives-1)*10 + (current_lives-1)*4 +5;
	int y = y_map+(H+1)*B_Space;
	int i,j;
	for(i = 2; i < 8; i++)
		LCD_SetPoint(x+i,y,Gold);
	for(i = 2; i < 8; i++)
	{
		LCD_SetPoint(x+i,y,Gold);
		LCD_SetPoint(x+i,y+9,Gold);
	}
	
	for(i = 2; i < 8; i++)
	{
		LCD_SetPoint(x,y+i,Gold);
		LCD_SetPoint(x+9,y+i,Gold);
	}
	
		LCD_SetPoint(x+1,y+1,Gold);
		LCD_SetPoint(x+2,y+1,Gold);
		LCD_SetPoint(x+1,y+2,Gold);
		LCD_SetPoint(x+7,y+1,Gold);
		LCD_SetPoint(x+8,y+1,Gold);
		LCD_SetPoint(x+8,y+2,Gold);
	
		LCD_SetPoint(x+1,y+7,Gold);
		LCD_SetPoint(x+2,y+8,Gold);
		LCD_SetPoint(x+1,y+8,Gold);
		LCD_SetPoint(x+7,y+8,Gold);
		LCD_SetPoint(x+8,y+8,Gold);
		LCD_SetPoint(x+8,y+7,Gold);
	for(i = 3; i < 7; i++)
		for(j=1; j < 4; j++)
			LCD_SetPoint(x+i,y+j,Pink);
	for(i = 1; i < 4; i++)
		for(j=3; j < 7; j++)
			LCD_SetPoint(x+i,y+j,Pink);
	for(i = 6; i < 9; i++)
		for(j=3; j < 7; j++)
			LCD_SetPoint(x+i,y+j,Pink);
	for(i = 3; i < 7; i++)
		for(j=6; j < 9; j++)
			LCD_SetPoint(x+i,y+j,Pink);
	LCD_SetPoint(x+2,y+2,Pink);
	LCD_SetPoint(x+2,y+7,Pink);
	LCD_SetPoint(x+7,y+2,Pink);
	LCD_SetPoint(x+7,y+7,Pink);
	
}
void EraseGhost(int x, int y)
{
	int i,j;
	uint16_t body, eyes;
	body = Black;
	eyes = Black;
	for(i = 2; i <5; i++)		
		LCD_SetPoint(x+i,y,body);	
	for(i = 1; i <6; i++)	
		for(j =1; j <6; j++)	
			LCD_SetPoint(x+i,y+j,body);	
	LCD_SetPoint(x,y+6,body);	
	LCD_SetPoint(x,y+5,body);
	LCD_SetPoint(x+2,y+6,body);
	LCD_SetPoint(x+4,y+6,body);
	LCD_SetPoint(x+6,y+6,body);
	LCD_SetPoint(x+6,y+5,body);
	LCD_SetPoint(x+2,y+2,eyes);
	LCD_SetPoint(x+4,y+2,eyes);
}