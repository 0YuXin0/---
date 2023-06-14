#ifndef HORRORMAZE_BASE_DATA_H
#define HORRORMAZE_BASE_DATA_H

#include <iostream>
#include <graphics.h>
using namespace std;

// ----------------------项目数据定义(常量)----------------------
// 基本参数
const int WINDOW_WIDTH = 700;  // 窗口宽度(点)
const int WINDOW_HEIGHT = 700;  // 窗口高度(点)
const double PI = 3.1415926;  // π

// 游戏相关
const int MAZE_WIDTH = 600;  // 迷宫高度(点)
const int MAZE_HEIGHT = 600;  // 迷宫宽度(点)
const int STORYLINES_NUM = 2;  // 剧情条数
const int MAZE_NUM = 3;  // 迷宫的关卡数量(层数)
const int MONSTERS_NUM = 4;  // 怪物数量
const int HORROR_EVENT_NUM = 5;  // 恐怖事件数量
const int PROPS_NUM = 6;  // 道具数量
const double LIGHT_ANGLE = PI / 3;  // 手电筒灯光的幅角(弧度)
const int LIGHT_DISTANCE = 120; // 手电筒灯光的距离(点)
const COLORREF ROAD_COLOR = 0xffc3c3c3;  // 路块的颜色

// 音乐相关
//下面分别是菜单背景音乐、剧情背景音乐、游戏背景音乐和胜利背景音乐
enum class BGM { mainBGM = 1, storyBGM, gameBGM1, gameBGM2, gameBGM3, winBGM };
//下面音效分别是恐怖事件音效和获得物品音效
enum class SoundEffect { horror = 1, getProps, injure, storylineBox};
// ----------------------项目数据定义(常量)----------------------



// ------------------------结构体------------------------
// 坐标点
struct Point {
    int x;  // 屏幕x坐标
    int y;  // 屏幕y坐标
};

// 角色
struct Character {
    string name;  // 角色名
    int biggestSAN = -1;  // 完成游戏的最大SAN值纪录，-1表示没有纪录，大于0表示SAN值
};

// 游戏剧情
struct Storyline {
    IMAGE storylineImage;  // 剧情图片
    Point location;  // 剧情位置
    bool isFetched;  // 是否已经触发过
};

// SAN值条
struct SANBar {
    int maxVolume = 100;  // 最大血量
    int curVolume = 100;  // 当前血量
};

// 恐怖事件
struct HorrorEvent {
    IMAGE horrorImage;  // 恐怖事件弹出的图片
    Point location;  // 触发恐怖事件的位置
    bool isFetched;  // 是否已被触发
};

// 怪物
struct Monster {
    // 只有两种移动方式：水平移动(沿x轴)、竖直移动(沿y轴)
    Point startP;  // 怪物移动范围的左/上端点
    Point endP;  // 怪物移动范围的右/下端点
    Point curP;  // 怪物当前位置
    bool moveMode;  // 移动模式：true-水平移动，false-上下移动
    bool curDirection; // 当前朝向：true-从上到下/从左到右，false-从下到上/从右到左
    bool isFetched;  // 是否触碰过怪物
    int harm;  // 怪物产生的伤害
};

// 道具
struct Prop {
    Point location;  // 道具位置
    bool isFetched = false;  // 是否已被获取
};

// 迷宫
struct Maze {
    IMAGE mazeImage;  // 图片
    Point exitP;  // 出口处的坐标(点)
    Point entranceP;  // 入口处的坐标(点)
    Prop props[PROPS_NUM];  // 道具信息
    Monster monsters[MONSTERS_NUM];  // 怪物信息
    HorrorEvent horrorEvents[HORROR_EVENT_NUM];  // 恐怖事件信息
    Storyline storylines[STORYLINES_NUM];  // 触发剧情
};
// ------------------------结构体------------------------



// ------------------------项目数据声明(公共变量)------------------------
// 以下仅声明，定义在base_data.cpp中
extern Character currentCharacter;  // 当前游戏使用角色
extern bool firstGame;  // 第一次进入游戏(用于角色逻辑)

extern bool isBegin;  // 游戏是否开始
extern bool isPaused;  // 游戏是否暂停
extern int currentMazeLevel;  // 当前所在层数
extern Point mouseP;  // 鼠标当前位置在窗口中的坐标(点)
extern Point playerP;  // 玩家当前位置在窗口中的坐标(点)
extern Maze maze;  // 当前玩家所在的迷宫
extern SANBar sanBar;  // SAN值条
extern bool bgmActivated;  // 是否启用背景音乐
extern bool soundEffectActivated;  // 是否启用音效


// ------------------------项目数据声明(公共变量)------------------------


#endif //HORRORMAZE_BASE_DATA_H
