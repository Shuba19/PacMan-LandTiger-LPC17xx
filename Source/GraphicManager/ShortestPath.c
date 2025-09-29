#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include "StartingScene.h"

int x  = L;
extern char map[H][L];
extern POSITION Player, GHPos, nGhostPos;
int Mov_Dir[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};

typedef struct Node
{
    uint8_t x, y, parent_index, own_index;
    uint16_t f, g, h;
	
}Node;  

int isValidCell(int x, int y)
{
    return (x >= 0 && x < L && y >= 0 && y < H && (map[y][x] =='N' || map[y][x] == 'B' || map[y][x] == 'X'));
}
int heuristic(int x, int y, int destX, int destY)
{
    return abs(x - destX) + abs(y - destY);
}
Node openList[100];
Node allNodes[H*L];
int closedList[H][L];
Node currentNode;
int NumList, allNodesIndex;
int SearchPath()
{
    int i, j;
    NumList = 0;
    for(i = 0; i < H; i++)
    {
        for(j = 0; j < L; j++)
        {
            closedList[i][j] = 0;
        }
    }
    Node start = {GHPos.x, GHPos.y, -1, 0, 0, 0, 0};
    openList[0] = start;
    allNodes[0] = start;
    NumList++;
    allNodesIndex = 1;
    while(NumList > 0)
    {
        int minIndex = 0;
        for(i = 1; i < NumList; i++)
        {
            if(openList[i].f < openList[minIndex].f)
            {
                minIndex = i;
            }
        }
        currentNode = openList[minIndex];
        openList[minIndex] = openList[--NumList];
        closedList[currentNode.x][currentNode.y] = 1;
        if(currentNode.x == Player.x && currentNode.y == Player.y)
        {
						while(currentNode.parent_index != 0)
							currentNode = allNodes[currentNode.parent_index];
            GHPos.x = currentNode.x;
            GHPos.y = currentNode.y;
            return 1;            
        }
        for(i = 0; i < 4; i++)
        {
            int newX = currentNode.x + Mov_Dir[i][0];
            int newY = currentNode.y + Mov_Dir[i][1];
            if(isValidCell(newX, newY) && !closedList[newX][newY])
            {
                int gNew = currentNode.g + 1;
                int hNew = heuristic(newX, newY, Player.x, Player.y);
                int fNew = gNew + hNew;
                int found = 0;
                for(j = 0; j < NumList; j++)
                {
                    if(openList[j].x == newX && openList[j].y == newY)
                    {   
                        found = 1;
                        break;
                    }
                }
                if(!found)
                {
                    Node neighbor = {newX, newY, currentNode.own_index, allNodesIndex, fNew, gNew, hNew};
                    allNodes[allNodesIndex++] = neighbor;
                    openList[NumList++] = neighbor;
                }
            }
        }
    }
return -1;
}