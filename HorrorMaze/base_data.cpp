#include "base_data.h"

Character currentCharacter;  // 当前游戏使用角色
bool firstGame = true;  // 第一次进入游戏

bool isBegin = false;  // 游戏是否开始
bool isPaused = false;  // 游戏是否暂停
int currentMazeLevel = 1;  // 当前所在层数
Point mouseP;  // 鼠标当前位置在窗口中的坐标(点)
Point playerP;  // 玩家当前位置在窗口中的坐标(点)
Maze maze;  // 迷宫
SANBar sanBar;  // SAN值条
bool bgmActivated = true;  // 是否启用背景音乐
bool soundEffectActivated = true;  // 是否启用音效