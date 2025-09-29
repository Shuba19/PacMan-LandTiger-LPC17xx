#include "StartingScene.h"
#include "../CAN/CAN.h"
#include <stdlib.h>
/*
Legenda:
Q : Vertical double wall
W : Horizontal double wall
E : D-Angle corner Up_left (0:double, 1: single)
R : D-Angle corner Up_Right (0:double, 1: single)
T : D-Angle corner Down_Left (0:double, 1: single)
Y : D-Angle corner Down_Right (0:double, 1: single)
U : Horizontal Upper Single Wall
I : Horizontal Down Single Wall
H : Vertical Sx Single Wall 
J : Vertical Dx Single Wall 
O : S-Angle corner Up_Left
P : S-Angle corner Up_Right
K : S-Angle corner Down_Left
L : S-Angle corner Down_Right
s : Single Block Arch (Up s:UL/Down a/Left z/Right x)

GATE
< : Magent Ghost Left Gate 
Z : Magent Ghost Middle
> : Magent Ghost Right Gate
X : Pills
B : Super_Pills
G : Ghost
C : Character
N : Null
*/

const char  map_o[H][L] ={"EWWWWWWWWRNNNNEWWWWWRNNEWWWWWWR",
												"QXXXXXXXXQNNNNQXXXXXTWWYXXXXXXQ", 
												"QXOUUUUPXTWWWWYXOUPXXXXXXOUUPXQ", 
												"QXHNNNNJXXXXXXXXHNJXOUUPXKIILXQ", 
												"QXHNOPNJXOUUUUPXHNJXHNNJXXXXXXQ",
												"QXHNKLNJXHNoIILXHNJXHNNJXOUUPXQ",
												"QXHNNNNJXHNkUUPXHNJXHNNJXKIpJXQ",
												"QXHNNNNJXOUUUUJXHNJXHNNJXXXHJXQ",
												"QXHNNNNJXKIIIILXHNJXKIILXOUlJXQ",
												"QXHNNNNJXXXXXXXXHNJXXXXXXHNNJXQ",
												"QXKIIIpkUUUUUUUUlNkUUUUPXKIILXQ",
												"QXXXXXKIIIIIIIIIIIIIIIILXXXXXXQ",
												"TWWWRXNNNNXXXXXXXXXXNNNNXXEWWWY",
												"NNNNQXNNNNNNNNOPNNNNNNNNXNQNNNN",
												"EWWWYXNNNNOUUUlkUUUPNNNNXNTWWWR",
												"QXXXXXNOUUlNNNNNNNNkUUPNXNNNNNQ",
												"TWWWXNNKIIIpNNNNNNoIIILNXNNWWWY",
												"NNNNXNNNNNNKIIIIIILNNNNNXNNNNNN",
												"EWWWXNNNNNNNNNNNNNNNNNNNXNNWWWR",
												"QNNNXNNOUPNNNNNNNNNNNNNNXXXXNNQ",
												"QXXXXNNHNJNEW<ZZZ>WRNNNNNNNXNNQ",
												"QXNNNNNHNJNQNNNGNNNQNNNNNNNXXXQ",
												"QXOPXNNHNJNQNNNNNNNQNNNNOUUUPXQ",
												"QXHJXNNHNJNTWWWWWWWYNNNNHNNNJXQ",
												"QXKLXNNHNJNNNNNNNNNNNOUUlNNNJXQ", //8;24
												"QXXXXXXHNkUUUUUPNNNNNKIIIIIILXQ",
												"QXOUUPXKIIIIIIILNNNNNNNNNNNNNXQ",
												"QXHNNJXXXXXXXXXXXOUUUPNNNEWWWWY",
												"QXHNNkUUUUUUUPXCXHNNNJNNNQNNNNN",
												"QXKIIIIIIIIpNJXXXHNNNJXXXTWWRNN",
												"QXXXXXXXXXXHNNWWWIIIILXaXXXXQNN",
												"QXOUUUUUUPXHNJXXXXXXXXXQXEWWYNN",
												"QXKIIIIIILXKILXEWWWWWRXsXQNNNNN",
												"QXXXXXXXXXXXXXXQNNNNNQXXXTWWWWR",
												"TWWWWWWWWWWWWWWYNNNNNTWWWWWWWWY"};	


extern int Game_Time;
int OpeningScene = 1, StatusGame = 0;
char map[H][L];
void GameOver();			
int Score = 0, Paused = 0;								
int PillCount = 0;
int GameFinished = 0;
int NumLife = 1,current_lives = 1, IsVuln = 0;
int index_pills = 0;
extern int PM_Direction;
CAN_msg msg;
POSITION Player, GHPos, nGhostPos;
int P_Pos[240];
int Time_Rand[6];	
int GhRespawn = 3;												
void DrawPlayerFull(int x, int y);
void CopyMap()
{
	int i,j;	
	int counter = 0;
	for (i = 0; i < H; i++)
		for (j = 0;j < L; j++)
		{
			map[i][j] = map_o[i][j];
			if(map[i][j] == 'X')
				P_Pos[++counter] = i*L+j;
		}
	return;
}
void EnDisTim(int Cond)
{
	if(Cond)
	{
		enable_timer(0);
		enable_timer(1);
		enable_timer(2);
	}
	else
	{
		disable_timer(1);
		disable_timer(2);
	}
}
void ResetCanMessage()
{
	msg.data[0] = 60;
	msg.data[1] = 1;
	msg.data[2] = 0;
	msg.data[3] = 0;
	msg.len = 4;
	msg.id = 1;
	msg.format = STANDARD_FORMAT;
	msg.type = DATA_FRAME;
}
void ResetParameters()
{	
	NumLife = 1;
	current_lives = 1;
	Player.x = initial_x;
	Player.y = initial_d;
	GhRespawn = 3;
	IsVuln = 0;
	GHPos.x = initial_x;
	GHPos.y = initial_d_2nd_s;
	GameFinished = 0;
	index_pills = 0;
	PillCount = 0;
	Score = 0;
	Paused = 0;
	PM_Direction = -1;
	ResetCanMessage();
	init_timer(0, WorldTimer );
	init_timer(1, PacManSpeed ); 
	init_timer(2, GhostTimerSPWN); 
	init_timer(3, ChaseMode); 
	CopyMap();
}

void CreateInitialText()
{
	char c;
	int i,j;	
	ResetParameters();
	GUI_Text(20, 0, (uint8_t *) "Game Over in ", White, Black);
	GUI_Text(50, 12, (uint8_t *) "60", White, Black);
	GUI_Text(170, 0, (uint8_t *) "Score", White, Black);
	GUI_Text(180, 12, (uint8_t *) "00", White, Black);
	for (i = 0; i < H; i++)
		for (j = 0;j < L; j++)
		{
			c = map[i][j];
			DrawBlock(c,(x_map +B_Space * j), (y_map + B_Space * i));
		}
	return;
}


void Create_New_Game()
{	
	StatusGame = NormalOst;
	ResetOst();
	OpeningScene = 0;
	ResetParameters();
	DrawLife();
	GUI_Text(x_map +B_Space*5, y_map+B_Space*24, (uint8_t *) "Press INT0 to play", Black, Black);
	CreateP_Pills_Timers();
	CreateInitialText();
	EnDisTim(1);
}
void Start()
{
	StatusGame = Opening;
	ResetOst();
	init_timer(0, WorldTimer);
	CreateInitialText();	
	GUI_Text(x_map +B_Space*5, y_map+B_Space*24, (uint8_t *) "Press INT0 to play", Yellow, Black);
	enable_timer(0);
}
void Respawn()
{
	EraseBlock();
	DrawGhost(x_map +GHPos.x*B_Space, y_map +GHPos.y*B_Space,IsVuln);
	PM_Direction = -1;
	Player.x = initial_x;
	Player.y = initial_d;
}
void LoseLife()
{
	EraseLife();
	PM_Direction = -1;
	current_lives--;
	if(current_lives > 0)
		Respawn();
	else
		GameOver();
}
void WIN()
{
	StatusGame = Win;
	ResetOst();
	GUI_Text(x_map +B_Space*5, y_map+B_Space*24, (uint8_t *) "YOU WIN, CONGRATS!", Cyan, Black);
	EnDisTim(0);
}

int CheckPosition(int dir)
{
	char new_pos;
	if(Player.y == 17 && Player.x == 0 && dir == Left)
	{
		return 1;
	}
	if(Player.y == 17 && Player.x == L-1 && dir == Right)
	{
		return 1;
	}
	switch(dir)
	{
		case Up:
			new_pos = map[Player.y+-1][Player.x];
			break;
		case Down:
			new_pos = map[Player.y+1][Player.x];
			break;
		case Left:
			new_pos = map[Player.y][Player.x-1];
			break;
		case Right:
			new_pos = map[Player.y][Player.x+1];
			break;
		default:
			return 0;
			break;
	}
	if(new_pos == 'N' || new_pos == 'X' || new_pos == 'B')
		return 1;
	return 0;
}
void PrintScore()
{
	char pts[6];
	sprintf(pts, "%d", Score);
	GUI_Text(180, 12, (uint8_t *) pts, White, Black);
}
void UpdateScore(int pt)
{
	Score += pt;
	PillCount++;
	int SC = Score / 1000;
	if(SC == NumLife)
	{
		NumLife++;
		current_lives++;
		msg.data[1] = current_lives;
		DrawLife();
	}
	//setting the message, must be encoded in this way: 8 bit for the remaining time, 8 bit for current lives, 16 bit for the score 
	PrintScore();
	msg.data[2] = Score >> 8 & 0xFF; //ha l'msb
	msg.data[3] = Score & 0xFF; //ha l'lsb
	if(PillCount == 240)
		WIN();
	return;
}
void MovePacMan(int dir)
{	
	if(Player.y == 17 && Player.x == 0 && dir == Left)
	{
		EraseBlock();
		Player.x = L-1;
		DrawPlayerFull(x_map+Player.x*B_Space,y_map+ Player.y * B_Space);
		return;
	}
	if(Player.y == 17 && Player.x == L-1 && dir == Right)
	{
		EraseBlock();
		Player.x = 0;
		DrawPlayerFull(x_map+Player.x*B_Space,y_map+ Player.y * B_Space);
		return;
	}
	EraseBlock();
	switch(dir)
	{
		case Up:
			Player.y--;
			break;
		case Down:
				Player.y++;
			break;
		case Left:
				Player.x--;
			break;
		case Right:
				Player.x++;
			break;
		default:
			break;
	}
	
	char new_pos_char = 	map[Player.y][Player.x];
	map[Player.y][Player.x] = 'N';
	
	if( new_pos_char== 'X')
			UpdateScore(10);
	if(new_pos_char == 'B')
			PowerPillsEaten();
	if(GHPos.x == Player.x && GHPos.y == Player.y)
	{
		if(IsVuln && !GhRespawn)
		{
			PillCount--;
			UpdateScore(100);
			EraseGhost(x_map +GHPos.x*B_Space, y_map +GHPos.y*B_Space);
			GHPos.x = initial_x;
			GHPos.y = initial_d_2nd_s;
			GhRespawn = 3;
			IsVuln = 0;
			LPC_TIM2->MR0 = GhostTimerSPWN;
			DrawGhost(x_map +GHPos.x*B_Space, y_map +GHPos.y*B_Space,0);
		}
		else
			LoseLife();
	}
	DrawPlayerFull(x_map+Player.x*B_Space,y_map+ Player.y * B_Space);
	return;
}
void GameOver()
{
	StatusGame = Lose;
	ResetOst();
	GameFinished =1;
	EnDisTim(0);
	GUI_Text(x_map +B_Space*10, y_map+B_Space*24, (uint8_t *) "GAME OVER", Red, Black);	
}

void CreateP_Pills_Timers()
{
	int i,j;	
	int counter = 0;
	while(counter < Num_PPils	)
	{		
			int r = rand() % 60;
			int token = 1;
			for(i = 0; i < counter; i++)
				if(r == Time_Rand[i])
					token = 0;
			if (token)
			{
				Time_Rand[counter] = r;
				counter++;
			}
	}
	int temp; 
	if(Time_Rand[0] == 0)
	 CreateP_Pills_Timers();
	else
		for (i = 0; i < Num_PPils-1; i++) { 
			 for (j = 0; j < Num_PPils-i-1; j++) 
				{ 
					if (Time_Rand[j] > Time_Rand[j+1]) {
					temp = Time_Rand[j];
						Time_Rand[j] = Time_Rand[j+1]; 
					Time_Rand[j+1] = temp; } 
				}
			}	
}
void SpawnPower_Pills(int actual_time)
{
	if(index_pills >= Num_PPils)
		return;
	if(actual_time == Time_Rand[index_pills])
	{
		char Status_Pills;
		int x,y;
		do
		{			
			int r = rand() % 240;
			x = P_Pos[r] %H;
			y = (P_Pos[r] -x)/H;
			Status_Pills = map[y][x];
		}
		while(Status_Pills != 'X');
		map[y][x] = 'B';
		DrawBlock('B',x_map + x*B_Space, y_map + y*B_Space);
		index_pills++;
	}
}
void PowerPillsEaten()
{
	disable_timer(2);
	UpdateScore(100);
	DrawGhost(x_map +GHPos.x*B_Space, y_map +GHPos.y*B_Space,1);
	LPC_TIM2->MR0 = FrMode;
	IsVuln = FrDebuffTime;	
	reset_timer(2);
	enable_timer(2);
	return;
}
void Pause_PacMan()
{
	if(StatusGame == Win  || StatusGame == Lose)
	{
		LCD_Clear(Black);		
		Game_Time = 60;
		Score = 0;
		Create_New_Game();
		return;
	}
	if(Paused)
	{ 
		int i,j; char c;
		GUI_Text(x_map +B_Space*14, y_map+B_Space*24, (uint8_t *) "PAUSE", Black, Black);		
		for(i = 24; i < 27; i++)
			for(j = 14; j < 20; j++)
			{
				c = map[i][j];
				DrawBlock(c,(x_map +B_Space * j), (y_map + B_Space * i));
			}
			EnDisTim(1);
	}
	else{
	EnDisTim(0);
		GUI_Text(x_map +B_Space*14, y_map+B_Space*24, (uint8_t *) "PAUSE", Yellow, Black);
		
	}	
	Paused =!Paused;
	return;
}

//Ghost Controls	
void SearchPacMan()
{ 
	EraseGhost(x_map +GHPos.x*B_Space, y_map +GHPos.y*B_Space);
	static char OldPos = 'N';
	OldPos = map[GHPos.y][GHPos.x];
	DrawBlock(OldPos,x_map+GHPos.x*B_Space,y_map+ GHPos.y * B_Space ); 
	int Found =SearchPath();
	if(Player.x == GHPos.x &&Player.y == GHPos.y)
		LoseLife();
	DrawGhost(x_map +GHPos.x*B_Space, y_map +GHPos.y*B_Space,IsVuln);
}
int IsValid(int x, int y)
{
	return (map[y][x] == 'N' || map[y][x] == 'X' || map[y][x] == 'B');
}
int Strafe()
{
	if(GHPos.x > Player.x)
	{
		if(IsValid(GHPos.x-1, GHPos.y))
		{
			GHPos.x--;
			return 1;
		}
	}
	else if(GHPos.x < Player.x)
	{
		if(IsValid(GHPos.x+1, GHPos.y))
		{
			GHPos.x++;
			return 1;
		}
	}
	return 0;
}
int GoUpDown()
{
	if(GHPos.y > Player.y)
	{
		if(IsValid(GHPos.x, GHPos.y-1))
		{
			GHPos.y--;
			return 1;
		}
	}
	else if(GHPos.y < Player.y)
	{
		if(IsValid(GHPos.x, GHPos.y+1))
		{
			GHPos.y++;
			return 1;
		}
	}
	return 0;
}
void EscapePacMan()
{
	EraseGhost(x_map + GHPos.x * B_Space, y_map + GHPos.y * B_Space);
	POSITION oldGhostPos = GHPos;
	if (IsVuln > 0)
	{
		if (GHPos.x > Player.x )
		{
			if(IsValid(GHPos.x +1, GHPos.y))
				GHPos.x++;
			else if(!GoUpDown())
			{
				if(IsValid(GHPos.x -1, GHPos.y))
					GHPos.x--;
			} 
		}
		else if (GHPos.x < Player.x && IsValid(GHPos.x - 1, GHPos.y))
		{
			if(IsValid(GHPos.x -1, GHPos.y))
				GHPos.x--;
			else if(!GoUpDown())
			{
				if(IsValid(GHPos.x +1, GHPos.y))
					GHPos.x++;
			}
		}
		else if (GHPos.y > Player.y)
		{
			if(IsValid(GHPos.x, GHPos.y +1))
				GHPos.y++;
			else if(!Strafe())
			{
				if(IsValid(GHPos.x, GHPos.y -1))
					GHPos.y--;
			}
		}
		else if (GHPos.y < Player.y && IsValid(GHPos.x, GHPos.y -1))
		{
			if(IsValid(GHPos.x, GHPos.y -1))
				GHPos.y--;
			else if(!Strafe())
			{
				if(IsValid(GHPos.x, GHPos.y +1))
					GHPos.y++;
			}
		}
		DrawGhost(x_map + GHPos.x * B_Space, y_map + GHPos.y * B_Space, 1);
	}
	DrawBlock(map[oldGhostPos.y][oldGhostPos.x],x_map+oldGhostPos.x*B_Space,y_map+ oldGhostPos.y * B_Space );
}
void FreeGhost()
{ 
	map[initial_d_2nd_s][initial_x] = 'N';	
	map[initial_d_2nd_s-1][initial_x] = 'N';
	int i,j;
	for(i = 0; i < B_Space; i++)
		for(j = 0; j < B_Space;j++)
			LCD_SetPoint(x_map +B_Space*(initial_x) +i,y_map + B_Space*(initial_d_2nd_s-1)+j,Black);
	IsVuln = 0;
	LPC_TIM2->MR0 = ChaseMode;
}

