#ifndef __SS_H
#define __SS_H
#include "../GLCD/GLCD.h"
#include "stdlib.h"
#include "stdio.h"
#include "../timer/timer.h"

#define H 35
#define L 31
#define B_Space 7
#define x_map 12
#define y_map 50
#define Num_PPils 6
#define initial_x 15
#define initial_d 28
#define initial_d_2nd_s 21
#define Pink 0xA217
#define Gold 0xF6A0
#define GreenGem 0x0CE4
#define GreenGemBorder 0x0D85
#define RitInt 0x004C4B40
#define LandTigerCPUTIME 0x17D7840
#define SimulatorCPUTIME 0x00B71B00
#define SpeedWorld 1
#define CPUTime LandTigerCPUTIME / SpeedWorld
#define WorldTick 20
#define WorldTimer CPUTime/WorldTick
#define PacManSpeed CPUTime/9
#define GhostTimerSPWN CPUTime
#define FrDebuffTime 10
#define ChaseMode CPUTime
#define FrMode CPUTime/3
#define MaxDivSpeed 3
#define TickWaitBlinky 4
#define SPEEDUP 1.6
#define TIMERSCALER 1
#define SECOND 0x17D7840 * TIMERSCALER
typedef struct POSITION
{
	uint8_t x, y;
}POSITION;
typedef enum note_durations
{
	time_semibiscroma = (unsigned int)(SECOND * SPEEDUP / 64.0f + 0.5), // 1/128
	time_biscroma = (unsigned int)(SECOND * SPEEDUP / 32.0f + 0.5), // 1/64
	time_semicroma = (unsigned int)(SECOND * SPEEDUP / 16.0f + 0.5), // 1/32
	time_croma = (unsigned int)(SECOND * SPEEDUP / 8.0f + 0.5), // 1/16
	time_semiminima = (unsigned int)(SECOND * SPEEDUP / 4.0f + 0.5), // 1/4
	time_minima = (unsigned int)(SECOND * SPEEDUP / 2.0f + 0.5), // 1/2
	time_semibreve = (unsigned int)(SECOND * SPEEDUP + 0.5), // 1
} NOTE_DURATION;

typedef enum frequencies
{
    a2b = 5351,     // 103Hz  k = 5351 a2b
    b2 = 4500,      // 123Hz  k = 4500 b2
    c3b = 4370,     // 127Hz  k = 4370 c3b
    c3 = 4240,      // 131Hz  k = 4240 c3
    d3 = 3779,      // 147Hz  k = 3779 d3
    e3 = 3367,      // 165Hz  k = 3367 e3
    f3 = 3175,      // 175Hz  k = 3175 f3
    g3 = 2834,      // 196Hz  k = 2834 g3
    a3b = 2670,     // 208Hz  k = 2670 a3b
    a3 = 2525,      // 220Hz  k = 2525 a3
    b3 = 2249,      // 247Hz  k = 2249 b3
    c4 = 2120,      // 262Hz  k = 2120 c4
    d4 = 1890,      // 294Hz  k = 1890 d4
    e4 = 1684,      // 330Hz  k = 1684 e4
    f4 = 1592,      // 349Hz  k = 1592 f4
    g4 = 1417,      // 392Hz  k = 1417 g4
    a4 = 1263,      // 440Hz  k = 1263 a4
    b4 = 1125,      // 494Hz  k = 1125 b4
    c5 = 1062,      // 523Hz  k = 1062 c5
    d5 = 945,       // 587Hz  k = 945 d5
    e5 = 836,       // 659Hz  k = 836 e5
    f5 = 796,       // 698Hz  k = 796 f5
    g5 = 684,       // 784Hz  k = 684 g5
    a5 = 630,       // 880Hz  k = 630 a5
    b5 = 561,       // 987Hz  k = 561 b5
    c6 = 531,       // 1046Hz k = 531 c6
    pause = 0       // DO NOT SOUND
} FREQUENCY;

typedef struct 
{
	FREQUENCY freq;
	NOTE_DURATION duration;
} NOTE;

enum musicStage{Opening, NormalOst, Lose, Win};
enum flipH{UL,UR,DL,DR};
enum flipSA{Us,Ds,Ls,Rs};
enum flipWall{Sx,Dx};
enum Direction {Up,Down,Left,Right};	
enum GateType {LG,MID,RG};	
void Create_New_Game();
void CreateP_Pills_Timers();
void DrawBlock(char c, int  x, int y);
void DrawGhost(int x, int y, int vuln);
void SearchPacMan();
void FreeGhost();
void EscapePacMan();
void DrawLife();
void MovePacMan(int dir);
void EraseGhost(int x, int y);
void EraseBlock();
void EraseLife();
int SearchPath();
void PowerPillsEaten();
void LoseLife();
void MusicManager();
void playNote(NOTE note);
int isNotePlaying(void);
int isOpeningOstFinished();
void ResetOst();
#endif