#ifndef HORRORMAZE_SERVICE_H
#define HORRORMAZE_SERVICE_H

#include <iostream>
#include "base_data.h"
using namespace std;

// ----------------------角色相关服务----------------------
/*
 * 负责人：
 *      晴天
 * 功能：
 *      查询是否存在角色记录
 *          -> 直接返回Dao层isCharacterExisted函数
 * 参数：
 *      string characterName：待查询的角色名
 * 返回值:
        bool：是否存在(false：不存在，true：存在)
 */
bool hasCharacter(string characterName);

/*
 * 负责人：
 *      晴天
 * 功能：
 *      创建一个角色
 *         -> 调用DAO层appendOneCharacterLine函数
 *      重载函数1：
 *         只提供角色名，最快完成时间设为-1(表示没有完成游戏的记录)
 *      重载函数2：
 *         同时提供角色名和最快完成游戏时间
 * 参数：
 *      string characterName：待插入角色的角色名
 *      int biggestSAN：待插入角色的完成游戏的最大SAN值
 * 返回值:
        void
 */
void createCharacter(string characterName);
void createCharacter(string characterName, int biggestSan);

/*
 * 负责人：
 *      晴天
 * 功能：
 *      获取当前使用角色(项目数据currentCharacter)
 * 参数：
 *      void
 * 返回值:
        Character：当前角色的对象
 */
Character getCurrentCharacter();

/**
* 负责人：
*       晴天
* 功能：
*       设置当前角色
*       即更新项目数据currentCharacter
*       重载函数1：
*          currentCharacter.name = characterName
*          currentCharacter.biggestSAN = -1
*       重载函数2：
*          currentCharacter.name = characterName
*          currentCharacter.biggestSAN = biggestSAN
* 参数：
*       string characterName：需要更新信息的用户名
*       int biggestSAN：需要更新的最大SAN值
* 返回值：
*      void
*/
void setCurrentCharacter(string characterName);
void setCurrentCharacter(string characterName, int biggestSan);

/**
* 负责人：
*      晴天
* 功能：
*      获取按最快完成游戏时间排名的角色数组
*      1 获得角色记录数组characterInfoArr -> 调用DAO层函数getCharacterInfo(len);
*          角色记录数组是存放角色记录文件每一行的string数组
*          该函数会返回数组的指针，并通过传入实参len获取数组长度
*      2 创建Character数组
*          Character *characterArr = new string[len];
*      3 提取角色记录数组中的角色名和最快完成时间信息，逐一建立Character对象，存入Character数组中
*      4 释放角色记录数组所占用的内存
*          delete []characterInfoArr;
*      5 对Character数组进行排序(按照最快完成游戏时间从小到大排序)
*      6 返回Character数组指针
* 参数：
*      int& len：用于返回Character数组长度
* 返回值：
*      Character *：存放所有角色的Character数组的指针
* 注意：
*      本函数通过引用参数len返回Character数组长度
*/
Character* getSortedCharacterList(int& len);
int partition(Character arr[], int low, int high);  // 排序使用函数
void quickSort(Character arr[], int low, int high);  // 排序使用函数
// ----------------------角色相关服务----------------------


// ----------------------游戏相关服务----------------------
/**
* 负责人：
*      语
* 功能：
*      获取并返回项目数据对象
*      获取项目数据都要经过Getter
*      每一个Setter都与一个Getter一一对应
* 参数：
*      void
* 返回值：
*      项目数据对象
*/
Maze getMaze();  // maze
int getCurrentMazeLevel();  // currentMazeLevel
Point getPlayerP();  // playerP
Point getMouseP();  // mouseP
SANBar getSANBar();  // sanBar
bool getGameStatus();  // isBegin
bool getPauseStatus();  // isPaused

/**
* 负责人：
*      语
* 功能：
*      设置项目数据
*      设置项目数据都要经过Setter
*      每一个Setter都与一个Getter一一对应
*      设置SAN值时，需保证volume在0~100之间
*           若超过100，则设置100
*           若低于0，则设置0
* 参数：
*      赋值给项目数据的参数
* 返回值：
*      void
*/
void setMaze(IMAGE mazeImage, Point exitP, Point entranceP, Prop* props,
    Monster* monsters, HorrorEvent* horrorEvents, Storyline* storylines);  // maze
void setMonster(int i, Point curP, bool curDirection);  // i->怪物在数组中的下标
void setProp(int i, bool status);  // i->道具在数组中的下标
void setCurrentMazeLevel(int level);  // currentMazeLevel
void setPlayerP(Point loc);  // playerP
void setMouseP(Point loc);  // mouseP
void setSANBar(int volume, int maxVolume);  // sanBar
void setGameStatus(bool status);  // isBegin
void setPauseStatus(bool status);  // isPaused

/**
* 负责人：
*       小真
* 功能：
*       驱动游戏的开始、切换游戏背景音乐
*       设置当前层数为1 -> 调用Service层setCurrentMazeLevel函数
* 参数：
*      void
* 返回值：
*      void
*/
void driveGame();

/**
* 负责人：
*      小真
* 功能：
*       对游戏进行初始化
*       1 获取当前迷宫层数i
*           -> 调用Service层getCurrentMazeLevel函数
*       2 读取并初始化第i层迷宫图片及其信息
*          获取第i层迷宫图片 -> 调用DAO层loadMaze函数
*               mazei.png
*          初始化第i层迷宫信息(恐怖事件、怪物、道具、剧情内容) -> 调用DAO层loadMazeInfo函数
*               mazei_info.txt
*       3 加载迷宫需要使用的的图片
*       4 设置玩家、鼠标坐标为地图的入口位置
*           -> 调用Service层setPlayerP、setMouseP函数
*       5 若i == 1，
*           初始化SAN值条为100 -> 调用Service层setSANBar函数
*           切换主界面BGM为游戏BGM -> 调用Service层switchBGM函数
*       6 设置显示缓冲区
*          设置整个屏幕区域的显示缓冲区
*          设置迷宫区域的显示缓冲区
*       7 设置游戏为未开始状态
*          -> 调用Service层setGameStatus函数
* 参数：
*      void
* 返回值：
*      void
*/
void initGame();

/**
* 负责人：
*      小真
* 功能：
*      根据用户键盘操作更新玩家坐标(项目数据：playerP对象)
* 参数：
*      void
* 返回值：
*      void
*/
void updatePlayer();

/**
* 负责人：
*      小真
* 功能：
*      获取并更新鼠标坐标(项目数据：mouseP对象)
* 参数：
*      void
* 返回值：
*      void
*/
void updateMouse();

/**
* 负责人：
*      小真
* 功能：
*      获取并更新怪物的位置(项目数据：monster对象)
* 参数：
*      void
* 返回值：
*      void
*/
void updateMonsters();

/**
* 负责人：
*       方也
* 功能：
*       检测玩家当前位置是否触发了恐怖事件，若触发弹出对应恐怖图片
*           1 获取恐怖事件(数组) ->  调用Service层getMaze函数
*           2 获取玩家位置 ->  调用Service层getPlayerP函数
*           3 计算玩家当前位置与各恐怖事件位置之间的距离，若距离小于10，则弹出对应恐怖图片
*           4 播放音效
* 参数：
*      void
* 返回值：
*      void
*/
void detectHorrorEvent();

/**
* 负责人：
*       方也
* 功能：
*       检测玩家当前位置是否触发了剧情，若触发弹出剧情框
*           1 获取剧情(数组) ->  调用Service层getMaze函数
*           2 获取玩家位置 ->  调用Service层getPlayerP函数
*           3 计算玩家当前位置与各剧情位置之间的距离，若距离小于10，则弹出剧情框
*           4 播放音效
* 参数：
*      void
* 返回值：
*      void
*/
void detectStorylines();

/**
* 负责人：
*       方也
* 功能：
*       检测玩家当前位置是否碰到道具，若触发则产生效果
*           1 获取道具(数组) ->  调用Service层getMaze函数
*           2 获取玩家位置 ->  调用Service层getPlayerP函数
*           3 计算玩家当前位置与各道具位置之间的距离，
*               若距离小于10，则获取道具：
*                   产生SAN值影响：
*                       生成一个[-50, 50]的伪随机数
*                       判断伪随机数正负，
*                           若为正，在屏幕上输出消息
*                           若为负，在屏幕上输出消息
*                       更新SAN值条信息：
*                           获取SAN值条当前血量 -> 调用Service层getSANBar函数
*                           将当前血量与伪随机数相加，更新SAN值条 -> 调用Service层setSANBar函数
*           4 播放音效
* 参数：
*      void
* 返回值：
*      void
*/
void detectProp();

/**
* 负责人：
*       方也
* 功能：
*       检测玩家是否抵达出口，若抵达则进入下一关或进入游戏胜利界面
*           判断玩家是否抵达出口(半径为5的范围内)
*           若抵达：
*               判断是否还有下一层
*                   获取当前层数 -> 调用Service层getCurrentMazeLevel函数
*                   直接比较MAZE_NUM(迷宫层数)与当前层数确定是否还有下一层
*                   若有下一层:
*                       设置当前迷宫层数+1，并进入下一关
*                          -> 调用Service层setCurrentMazeLevel函数
*                          -> 调用Service层initGame函数
*                   若没有下一层：
*                       进入游戏胜利界面 -> 调用View层winView函数
* 参数：
*      void
* 返回值：
*      void
*/
void detectExit();

/**
* 负责人：
*       方也
* 功能：
*       检测SAN值条是否为0，若抵达则进入下一关或进入游戏胜利界面
*           判断玩家当前SAN值是否为0
*              获取SAN值条 -> 调用Service层getSANBar函数
*           若为0，则游戏失败 -> 调用View层loseView函数
* 参数：
*      void
* 返回值：
*      void
*/
void detectSANBarEmpty();

/**
* 负责人：
*       小真
* 功能：
*       检测玩家当前位置是否碰到怪物，若碰到则受到怪物伤害
*           1 获取怪物(数组) ->  调用Service层getMaze函数
*           2 获取玩家位置 ->  调用Service层getPlayerP函数
*           更新SAN值条信息：
*               获取SAN值条当前血量 -> 调用Service层getSANBar函数
*               将当前血量减去怪物伤害，更新SAN值条 -> 调用Service层setSANBar函数
*           3 播放音效
* 参数：
*      void
* 返回值：
*      void
*/
void detectMonster();

/**
* 负责人：
*       小真
* 功能：
*       检测暂停
* 参数：
*      void
* 返回值：
*      void
*/
void detectPause();

/**
* 负责人：
*      方也
* 功能：
*      (弃用方案)
*           更新玩家最快完成时间，只需调用DAO层updateCharacterRecord函数即可
*           获取当前角色名 -> 调用Service层getCurrentCharacter函数
*       新方案
*           更新玩家最大SAN值纪录，只需调用DAO层updateCharacterRecord函数即可
*               获取当前SAN值 -> 调用Service层getSANBar函数
*               获取当前角色名 -> 调用Service层getCurrentCharacter函数
* 参数：
*      void
* 返回值：
*      void
*/
void updateRecord();
// ----------------------游戏相关服务----------------------


// ----------------------音乐相关服务----------------------
/**
 * 负责人：
 *      语
 * 功能：
 *      音乐切换
 *          -> 调用utils层playBGM和stopBGM函数
 *          关闭正在播放的音乐，播放要切换的音乐
 * 参数：
 *      BGM newMusic：要切换的音乐
 * 返回值：
 *      void
 */
void switchBGM(BGM newMusic);

/**
* 负责人：
*      语
* 功能：
*      查询背景音乐是否启用
*      即返回项目数据bgmActivated
* 参数：
*      void
* 返回值：
*      bool：true-启用，false-不启用
*/
bool getBGMStatus();

/**
* 负责人：
*      语
* 功能：
*      查询音效是否启用
*      即返回项目数据soundEffectedActivated
* 参数：
*      void
* 返回值：
*      bool：true-启用，false-不启用
*/
bool getSoundEffectStatus();

/**
* 负责人：
*       语
* 功能：
*       设置背景音乐是否启用
*       即设置项目数据 bgmActivated = status
* 参数：
*      bool status：false-不启用，true-启用
* 返回值：
*      void
*/
void setBGMStatus(bool status);

/**
* 负责人：
*       语
* 功能：
*       设置音效是否启用
*       即设置项目数据 soundEffectActivated = status
* 参数：
*      bool status：false-不启用，true-启用
* 返回值：
*      void
*/
void setSoundEffectStatus(bool status);
// ----------------------音乐相关服务----------------------

#endif //HORRORMAZE_SERVICE_H
