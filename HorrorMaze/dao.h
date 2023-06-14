#ifndef HORRORMAZE_DAO_H
#define HORRORMAZE_DAO_H

#include <iostream>
#include <graphics.h>
#include <fstream>
#include <string>
#include <vector>
#include<sstream>
#include"base_data.h"
#include"service.h"
using namespace std;

/**
 * 负责人：
 *      萨摩
 * 功能：
 *      逐行查询角色信息文件中是否存在与所提供用户名匹配的记录
 * 参数：
 *      string characterName：待匹配的角色名
 * 返回值:
 *      bool：返回是否存在与所提供用户名匹配的记录
 */
bool isCharacterExisted(string characterName);

/**
 * 负责人：
 *      萨摩
 * 功能：
 *      向用户角色文件中加入一条记录
 * 参数：
 *      string dir：文件路径
 *      string text：文本内容
 * 返回值:
        void
 */
void appendOneCharacterLine(string text);

/**
 * 负责人：
 * 功能：
 *      萨摩
 *      统计指定文件内容的行数
 * 参数：
 *      string fileDir：待统计的文件路径
 * 返回值:
        int：行数
 */
int countFileLines(string fileDir);

/**
 * 负责人：
 *      萨摩
 * 功能：
 *      获取角色记录数组(存放角色记录文件每一行的string数组)，并返回其地址和长度
 *      1 获得角色记录文件的行数
 *          -> 调用DAO层countFileLines函数
 *          将结果存入引用参数len中
 *      2 创建string数组
 *          string *arr = new string[len];
 *      3 遍历角色记录文件，逐行存储到string数组中
 *      4 返回该数组的指针
 * 参数：
 *      string characterName：待匹配的角色名
 *      int &len：用于接收字符串的长度
 * 返回值:
 *       string *：返回一个string数组的指针
 * 注意：
 *      本函数通过引用参数len返回数组长度
 */
string* getCharacterInfo(int& len);

/**
 * 负责人：
 *      小真
 * 功能：
 *      读取指定目录的一张迷宫图片，并加载图片到项目数据maze中
 * 参数：
 *      wstring fileDir：图片文件的路径(maze/mazei.png)
 * 返回值:
 *      void
 */
void loadMazeImage(wstring fileDir);

/**
 * 负责人：
 *      小真
 * 功能：
 *      读取一个迷宫信息文件，并加载数据到项目数据maze中
 *      迷宫信息文件格式见：mazes/maze_info格式文件
 * 参数：
 *      string fileDir：迷宫信息文件的路径(mazes/maze1_info.png)
 * 返回值:
 *      void
 */
void loadMazeInfo(string fileDir);

/**
 * 负责人：
 *      萨摩
 * 功能：
 *      (弃用方案)
 *          根据角色名和提供的时间，更新角色最快完成时间记录
 *          若时间小于最快完成时间，则更新最快完成时间
 *          否则，不做更改
 *      新方案
 *          根据角色名和提供的SAN值，更新角色纪录最大SAN值纪录
 *          若SAN值小于最大SAN值纪录，则更新
 *          否则，不做更改
 * 参数：
 *      string characterName：角色名
 *      int biggestSAN：待更新的SAN值
 *      (弃用方案)long time：时间
 * 返回值:
 *      void
 */
void updateCharacterRecord(string characterName, int biggestSAN);

#endif //HORRORMAZE_DAO_H
