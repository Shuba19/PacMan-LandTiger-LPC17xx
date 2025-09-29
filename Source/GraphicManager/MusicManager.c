#include <stdio.h>
#include "StartingScene.h"
NOTE OpOst[] = 
{
    {c4, time_minima},
    {e4, time_minima},
    {g4, time_minima},
    {c5, time_minima},
    {pause, time_minima},
    {g4, time_minima},
    {f4, time_minima},
    {e4, time_minima},
    {d4, time_minima},
    {pause, time_minima},
    {c4, time_minima},
    {b3, time_minima},
    {c4, time_minima},
    {pause, time_minima}
};
NOTE GameOst[] =  
{
    {e4, time_croma},
    {g4, time_croma},
    {a4, time_croma},
    {b4, time_croma},
    {c5, time_minima},
    {pause, time_semicroma},
    {g4, time_croma},
    {f4, time_croma},
    {e4, time_croma},
    {d4, time_croma},
    {c4, time_croma},
    {b3, time_minima},
    {pause, time_semicroma},
    {c4, time_croma},
    {d4, time_croma},
    {e4, time_croma},
    {f4, time_croma},
    {g4, time_semicroma},
    {a4, time_semicroma},
    {pause, time_minima},
    {g4, time_semicroma},
    {a4, time_semicroma},
    {pause, time_semicroma},
    {c5, time_semicroma},
    {b4, time_croma},
    {a4, time_croma},
    {g4, time_croma},
    {f4, time_croma},
    {e4, time_semicroma},
    {pause, time_semicroma},
    {d4, time_croma},
    {c4, time_croma},
    {b3, time_minima}
};

NOTE WinOst[] =   
{
    {e4, time_croma},
    {g4, time_croma},
    {a4, time_croma},
    {b4, time_croma},
    {c5, time_minima},
    {pause, time_semicroma},
    {g4, time_croma},
    {f4, time_croma},
    {e4, time_croma},
    {d4, time_croma},
    {c4, time_croma},
    {b3, time_minima},
    {pause, time_semicroma},
    {c4, time_croma},
    {d4, time_croma},
    {e4, time_croma},
    {f4, time_croma},
    {g4, time_semicroma},
    {a4, time_semicroma},
    {pause, time_minima},
    {g4, time_semicroma},
    {a4, time_semicroma},
    {pause, time_semicroma},
    {c5, time_semicroma},
    {b4, time_croma},
    {a4, time_croma},
    {g4, time_croma},
    {f4, time_croma},
    {e4, time_semicroma},
    {pause, time_semicroma},
    {d4, time_croma},
    {c4, time_croma},
    {b3, time_minima}
};
NOTE LoseOst[] =   
{
    {g4, time_semicroma},
    {f4, time_semicroma},
    {e4, time_semicroma},
    {d4, time_semicroma},
    {c4, time_semicroma},
    {b3, time_minima},
    {pause, time_minima},
    {c4, time_croma},
    {d4, time_croma},
    {e4, time_croma},
    {f4, time_croma},
    {g4, time_semicroma},
    {pause, time_minima},
    {g4, time_croma},
    {f4, time_croma},
    {e4, time_croma},
    {d4, time_croma},
    {pause, time_minima}
};


extern int StatusGame;
NOTE current_note;
int currentNoteCounter = 0;
void ResetOst()
{
	currentNoteCounter = 0;
}	

int ShouldBePlaying()
{
	if(StatusGame == Opening || StatusGame == NormalOst)
		return 1;
	if(StatusGame == Win)
		if(currentNoteCounter < (sizeof(WinOst) / sizeof(WinOst[0])))
			return 1;
	if(StatusGame == Lose)
		if(currentNoteCounter < (sizeof(LoseOst) / sizeof(LoseOst[0])))
			return 1;
	return 0;
}

void SetOst()
{
	switch(StatusGame)
	{
		case Opening:
			current_note = OpOst[currentNoteCounter++];
			if(currentNoteCounter == (sizeof(OpOst) / sizeof(OpOst[0])))
				currentNoteCounter =0;
			break;
		case NormalOst:
			current_note = GameOst[currentNoteCounter++];
			if(currentNoteCounter == (sizeof(GameOst) / sizeof(GameOst[0])))
				currentNoteCounter = 0;
			break;
		case Win:
			current_note = WinOst[currentNoteCounter++];
			break;
		case Lose:
			current_note = LoseOst[currentNoteCounter++];
			break;
	}		
}

void MusicManager()
{
	static int note_time_played = 0;
	if(!ShouldBePlaying())
	{
		disable_timer(3);
		return;
	}
    if(LPC_TIM3->TCR == 0)
    {
        SetOst();
        playNote(current_note);
        note_time_played = 0;
    }
		if(note_time_played >= current_note.duration)
		{						
				disable_timer(3);
		}
		else
				note_time_played += WorldTimer;
}

void playNote(NOTE note)
{
	disable_timer(3);
	reset_timer(3);
	if(note.freq != pause)
	{
		init_timer(3, note.freq);
		enable_timer(3);
	}
}

int isNotePlaying(void)
{
    if((LPC_TIM3->TCR != 0))
    {
        return 1;
    }
    return 0;
}
