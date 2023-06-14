#ifndef HORRORMAZE_VIEW_H
#define HORRORMAZE_VIEW_H

#include <graphics.h>
// ----------------------非游戏界面----------------------

/**
 * 负责人：
 *		白鳥
 * 功能：
 *      绘制角色建立界面，为用户创建角色
 *      1 绘制界面
 *          背景、角色建立标题、输入角色名的文本框、创建角色按钮
 *      2 接收用户输入
 *          (1) 用户单击输入角色名的文本框后，接收用户输入(InputBox)
 *          (2) 用户单击创建角色按钮，接收鼠标事件，尝试创建角色
 *      3 尝试创建角色
 *          使用用户提供的角色名判断角色是否存在 -> 调用Service层函数hasCharacter
 *              若角色不存在：
 *                  创建角色 -> 调用Service层函数createCharacter
 *                  更新当前使用角色 -> 调用Service层函数setCurrentCharacter
 *                  提示用户创建成功
 *                  进入主界面 -> 调用View层函数mainView
 *              若角色已存在：
 *                  提示用户角色已存在，请重新选择角色名
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void characterCreateView();

/**
 * 负责人：
 *		白鳥
 * 功能：
 *		辅助切换角色
 *      选择怎么切换角色，是通过创建新角色的方式还是更换已有角色的方式
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void characterSwitchMenuView();

/**
 * 负责人：
 *		白鳥
 * 功能：
 *      绘制角色切换界面，切换当前角色
 *      1 绘制界面
 *          背景、角色切换标题、输入角色名的文本框、切换角色按钮
 *      2 接收用户输入
 *          (1) 用户单击输入角色名的文本框后，接收用户输入(InputBox)
 *          (2) 用户单击切换角色按钮，接收鼠标事件，尝试切换角色
 *      3 尝试切换角色
 *          使用用户提供的角色名判断角色是否存在 -> 调用Service层函数hasCharacter
 *              若角色不存在：
 *                  提示用户该角色不存在，重新输入角色名
 *              若角色已存在：
 *                  更新当前角色为该角色 -> 调用Service层函数setCurrentCharacter
 *                  进入主界面 -> 调用View层函数mainView
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void characterSwitchView();

/**
 * 负责人：
 *      白鳥
 * 功能：
 *      绘制主界面，接收用户功能选择
 *      1 绘制界面
 *          背景、标题、一系列进入不同界面的按钮
 *      2 若启用背景音乐，则播放主界面音乐
 *          判断背景音乐是否启用 -> 调用Service层getBGMStatus
 *          播放背景音乐 -> 调用Utils层playBGM函数
 *      3 接收用户功能选择(单击按钮)的鼠标事件，进入不同界面
 *          [开始游戏]
 *              进入游戏前置剧情界面 -> 调用View层preStorylinesView函数
 *          [切换角色]
 *              进入角色切换界面 -> 调用View层characterSwitchView函数
 *          [排行榜]
 *              进入排行榜界面 -> 调用View层rankingListView函数
 *          [游戏设置]
 *              进入游戏设置界面 -> 调用View层settingsView函数
 *          [操作说明]
 *              进入操作说明界面 -> 调用View层operatingInstructionsView函数
 *          [关于游戏]
 *              进入关于游戏界面 -> 调用View层aboutTheGameView函数
 *          [退出游戏]
 *              结束程序
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void mainView();

/**
 * 负责人：
 *		小浩
 * 功能：
 *      绘制排行榜界面
 *      绘制静态信息：
 *          背景、图标、排行榜标题、排行榜方框、返回主菜单按钮
 *      绘制动态信息：
 *          当前使用角色信息
 *              获取角色信息 -> 调用Service层函数getCurrentCharacter
 *              绘制
 *          排行榜内容
 *              排名前8名的用户名次、角色名、最快完成时间，例：第1名 XXX 00:10:03
 *              (1) 获取经过排序的角色记录数组sortedArr
 *                  -> 调用Service层函数getSortedCharacterList(len)
 *                  若len < 8：
 *                      绘制数组中所有信息
 *                  若len >= 8：
 *                      绘制数组前8个信息
 *                  时间怎么格式化？ -> 调用utils层的timeFormat函数
 *              (2) 释放sortedArr空间
 *                  delete []sortedArr
 *      接收用户单击返回主菜单按钮的鼠标事件
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void rankingListView();

/**
 * 负责人：
 *      白鳥、宇昕(完善开关细节)
 * 功能：
 *      绘制游戏设置界面
 *      绘制静态信息：
 *          背景、游戏设置标题、音效标题、背景音乐标题、返回主菜单按钮
 *      绘制动态信息：
 *          当前角色信息
 *              获取角色信息 -> 调用Service层getCurrentCharacter函数
 *              绘制
 *          音效按钮 & 背景音乐按钮默认打开状态
 *      接收用户单击音效/背景音乐按钮的鼠标事件：
 *          单击背景音乐按钮：
 *              按钮状态改变，重新绘制
 *              启用/关闭音效 -> 调用Service层setBGMStatus函数
 *          单击音效按钮：
 *              按钮状态改变，重新绘制
 *              启用/关闭音效 -> 调用Service层函数setSoundEffectStatus
 *      接收用户单击返回主菜单按钮的鼠标事件
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void settingsView();

/**
 * 负责人：
 *		小浩
 * 功能：
 *      绘制操作说明界面
 *      1 绘制背景、操作说明相关图片和文字、返回按钮
 *      2 接收用户单击返回主菜单按钮的鼠标事件
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void operatingInstructionsView();

/**
 * 负责人：
 *		小浩
 * 功能：
 *      绘制关于游戏界面
 *      绘制静态信息：
 *          背景、关于游戏标题、开发人员信息、游戏信息
 *      绘制动态信息：
 *          当前角色信息
 *              获取角色信息 -> 调用Service层函数getCurrentCharacter
 *              绘制
 *      接收用户单击返回主菜单按钮的鼠标事件
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void aboutTheGameView();
// ----------------------非游戏界面----------------------


// ----------------------游戏界面----------------------
/**
 * 负责人：
 *      宇昕
 * 功能：
 *      绘制游戏前置剧情界面
 *      1 绘制界面
 *          背景、剧情内容、继续按钮
 *          剧情内容：写死即可！
 *      2 接收用户单击继续按钮的鼠标事件
 *          若单击，则进入游戏界面 -> 调用Service层driveGame函数
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void preStorylinesView();

/**
 * 负责人：
 *		小真
 * 功能：
 *      绘制游戏界面
 *      把获取到的对象直接绘制在屏幕上
 *          1 绘制背景在(0，0)点
 *          2 绘制该层迷宫、迷宫边界、层数标记、出口标记、玩家、绘制怪物、道具
 *              获取当前层数 -> 调用Service层getCurrentMazeLevel函数
 *              获取当前迷宫信息(迷宫图片、出口位置、怪物、道具) -> 调用Service层getMaze函数
 *              获取玩家位置 -> 调用Service层getPlayerP函数
 *              只绘制未拾起的道具！
 *          3 明暗变化、电筒灯光
 *              判断游戏是否开始 -> 调用Service层getGameStatus函数
 *              若未开始，
 *                  进行明暗变化 -> 调用View层函数gameDarken函数
 *                      if (!getGameStatus())
 *                          gameDarken();
 *                  设置游戏开始 -> 调用Service层函数setGameStatus函数
 *              若开始，
 *                  进行手电筒灯光的绘制 -> 调用View层drawLightEffect函数
 *                      if (getGameStatus())
 *                          lightEffect();
 *          4 绘制SAN值条及其标题、当前角色信息、暂停按钮
 *              获取SAN值条信息 -> 调用Service层getSANBar函数
 *              获取当前角色信息 -> 调用Service层getCurrentCharacter函数
 *          5 接收用户单击暂停按钮的鼠标事件
 *              若用户点击按钮，设置暂停状态 -> 调用Service层setPauseStatus函数
 *          6 检测玩家是否触发恐怖事件并进行处理
 *              -> 调用Service层detectHorrorEvent函数
 *          7 检测玩家是否触发剧情并进行处理
 *              -> 调用Service层detectStorylines函数
 *          8 检测玩家是否拾起道具，若拾起则产生道具效果
 *              -> 调用Service层detectProp函数
 *          9 检测玩家是否抵达出口，若抵达则进入下一关或进入游戏胜利界面
 *              -> 调用Service层detectExit函数
 *          10 检测玩家SAN值是否为空，若为空则进入游戏失败界面
 *              -> 调用Service层detectSANBarEmpty函数
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void gameView();

/**
 * 负责人：
 *		木易分
 * 功能：
 *      绘制手电筒灯光
 *		根据项目参数绘制
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void drawLightEffect();

/**
* 负责人：
*	   木易分
* 功能：
*      实现界面明暗变化
*      设置游戏开始：调用Service层函数setGameStatus
* 参数：
*      void
* 返回值：
*      void
*/
void gameDarken();

/**
 * 负责人：
 *      宇昕
 * 功能：
 *      绘制游戏暂停界面
 *      接收用户单击继续游戏按钮的鼠标事件
 *          设置暂停状态为false -> 调用Service层setPauseStatus
 *      接收用户单击退出游戏按钮的鼠标事件
 *          -> 调用View层mainView函数
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void pauseView();

/**
 * 负责人：
 *      宇昕
 * 功能：
 *      绘制游戏胜利界面
 *		播放游戏胜利的音乐
 *      更新玩家的最佳SAN值记录 -> 调用Service层updateRecord函数
 *      接收用户单击重新开始按钮的鼠标事件 -> 调用Service层driveGame函数
 *      接收用户单击返回菜单按钮的鼠标事件 -> 调用View层mainView函数
 *		更新当前层数为1
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void winView();

/**
 * 负责人：
 *      宇昕
 * 功能：
 *      绘制游戏失败界面
 *      接收用户单击重新开始按钮的鼠标事件 -> 调用Service层driveGame函数
 *      接收用户单击返回菜单按钮的鼠标事件 -> 调用View层mainView函数
 *		更新当前层数为1
 * 参数：
 *      void
 * 返回值：
 *      void
 */
void loseView();
// ----------------------游戏界面----------------------

#endif //HORRORMAZE_VIEW_H
