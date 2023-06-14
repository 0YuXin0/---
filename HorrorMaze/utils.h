#ifndef HORRORMAZE_UTILS_H
#define HORRORMAZE_UTILS_H

#include <iostream>
#include <windows.h>
#include <Mmsystem.h>
#include "base_data.h"
#include <cassert>
#include <fstream>
#include <string>
#include "service.h"
#pragma comment(lib,"winmm.lib")
using namespace std;

const int M = 15;  // 迷宫一排的格数(必须是奇数)
const int N = 15;  // 迷宫一列的格数(必须是奇数)
const Point entranceLoc { 1, 0 };  // 迷宫字符矩阵的入口位置
const Point exitLoc { M - 2, N - 1 };  // 迷宫字符矩阵的出口位置
const char ROAD = '*';  // 迷宫字符矩阵的路表示
const char WALL = '#';  // 迷宫字符矩阵的墙表示
const int blockSize = 40;  // 迷宫一格的宽、高

/**
 * 负责人：
 *      白鳥
 * 功能：
 *      播放指定背景音乐(循环)
 * 参数：
 *      BGM music：背景音乐的枚举量
 * 返回值：
 *      void
 */
void playBGM(BGM music);

/**
 * 负责人：
 *      白鳥
 * 功能：
 *      停止播放指定背景音乐
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void stopBGM();

/**
 * 负责人：
 *      白鳥
 * 功能：
 *      播放指定音效
 * 参数：
 *      soundEffect music：音效的枚举量
 * 返回值：
 *      void
 */
void playSoundEffect(SoundEffect music);

/**
 * 负责人：
 *      白鳥
 * 功能：
 *      停止播放指定音效
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void stopSoundEffect();

/**
 * 负责人：
 *      小真
 * 功能：
 *      随机生成指定数量的迷宫矩阵，将行列数信息及迷宫矩阵存入txt文件
 *      生成后的示例：
 *          15 15
 *          # # # # # # # # # # # # # # #
 *          * * * * # * * * * * # * # * #
 *          # * # # # * # # # # # * # * #
 *          # * * * * * * * * * * * * * #
 *          # * # # # # # # # * # * # * #
 *          # * * * # * * * # * # * # * #
 *          # * # # # * # # # # # # # * #
 *          # * * * * * * * * * # * * * #
 *          # * # * # * # * # # # # # * #
 *          # * # * # * # * # * # * * * #
 *          # * # # # # # # # * # # # * #
 *          # * * * * * * * * * * * # * #
 *          # * # * # * # * # * # # # * #
 *          # * # * # * # * # * * * # * *
 *          # # # # # # # # # # # # # # #
 * 参数：
 *      const string& outputFileDir：输出的路径
 *      int num：生成迷宫的数量
 * 返回值：
 *      void
 */
void mazeArrayGenerate(const string& outputFileDir, int num);

/**
 * 负责人：
 *      小真
 * 功能：
 *      读取迷宫矩阵文件，绘制迷宫图片
 * 参数：
 *      string inputFileDir：迷宫矩阵的文件路径
 *		string outputFileDir：输出图片文件的路径(含图片.png)
 * 返回值：
 *      void
 */
void mazeImageGenerate(string inputFileDir, string outputFileDir);

/**
 * 负责人：
 *     白鳥
 * 功能：
 *     utils工具类--监听主菜单鼠标事件进行选择
 * 参数：
 *     void
 * 返回值：
 *     int 用于mainView中选择跳转的界面
 */
int jianting();

/**
 * 负责人：
 *     小浩
 * 功能：
 *     新添加的工具函数，用来绘制排行榜文字
 * 参数：
 *     void
 * 返回值：
 *     int 用于mainView中选择跳转的界面
 */
void wenzi(int x, int y, int size, const LPCTSTR text, boolean flag);

/**
 * 负责人：白鳥
 * 功能：
 *      将双字节字符串转换成单字节字符串  wchar_t*----->char*
 *      辅助的到string字符串
 * 参数：
 *      wchar_t* pWCStrKey  双字节字符串
 * 返回值：
 *      char*  单字节字符串
 */
char* wide_Char_To_Multi_Byte(wchar_t* pWCStrKey);

/**
 * 负责人：
 *      小真
 * 功能：
 *      将string对象转换成wstring对象
 * 参数：
 *      string s：string类型
 * 返回值：
 *      wstring：wstring类型
 */
wstring stringToWstring(string s);

/**
 * 负责人：
 *      小真
 * 功能：
 *      将wstring对象转换成string对象
 * 参数：
 *      wstring ws：swstring类型
 * 返回值：
 *      string string类型
 */
string wstringToString(wstring ws);

#endif //HORRORMAZE_UTILS_H
