#include "view.h"
#include "service.h"
#include "utils.h"
#include <graphics.h>
#include <string>

// Service层与View层共用全局变量
extern DWORD* screenBuffer; // 获取整个屏幕的显示缓冲区，用于控制游戏明暗变化
extern DWORD* mazeImageBuffer; // 获取迷宫图片的显示缓冲区，用于判断迷宫图片中的墙和路
extern IMAGE batPic, monsterLR, monsterRL;  // 加载怪物图片
extern IMAGE exitPic;  // 加载出口图片  
extern IMAGE propPic;  // 用于加载道具图片


void characterCreateView() {
    cleardevice();//清屏

    //加载图片
    IMAGE img;
    if (firstGame) {
        loadimage(&img, L"./views/游戏开始时角色建立界面.png");
    }
    else {
        loadimage(&img, L"./views/游戏中角色建立界面.png");
    }
    putimage(0, 0, &img);

    setbkmode(OPAQUE);
    wenzi(300, 330,18, L"请输入角色ID",false);

    //监听鼠标事件
    ExMessage m;
    while (1) {
        m = getmessage(EX_MOUSE);
        switch (m.message) {
        case WM_LBUTTONDOWN:
            if (m.x > 270 && m.x < 430 && m.y> 482 && m.y < 535) {
                //第一次进游戏没有角色信息，禁止直接进游戏
                if (!firstGame)
                    mainView();
            }
            if (m.x > 200 && m.x < 500 && m.y> 323 && m.y < 360) {
                //输入框接受角色信息
                wchar_t inputText[30];
                InputBox(inputText, 30, L"请输入角色名");
                string str = wstringToString(inputText);
               
                //第一次进入游戏
                //随便输入，必定成功
                if (firstGame) {
                    //如果输入的角色名不存在，就存储该角色名
                    if (!hasCharacter(str)&&str!="") {
                        createCharacter(str);
                        wenzi(300, 330,18, L"角色创建成功",false);
                        firstGame = false;
                    }
                    else if(hasCharacter(str) && str != "") {
                        //如果输入的角色名存在，就直接使用该角色名进入游戏
                        wenzi(300, 330,18, L"角色加载成功",false);
                        firstGame = false;
                    }
                    //设置当前角色
                    setCurrentCharacter(str);
                }
                //在游戏里创建角色
                else {
                    //直到创建成功才行
                    while (1) {
                        //如果输入的角色名不存在，就存储该角色名
                        if (!hasCharacter(str) && str != "") {
                            createCharacter(str);
                            wenzi(280, 330, 18, L"角色创建成功！！！", false);
                            setCurrentCharacter(str);
                            break;
                        }
                        //如果输入的角色名存在或角色名为空，再次进行输入操作
                        else if (hasCharacter(str) || str == "") {
                            InputBox(inputText, 30, L"请再次输入角色名");
                            //将wchar_t字符串转化成string格式
                            str = wstringToString(inputText);
                        }
                    }
                }
            }
            break;
        }
    }
}

void characterSwitchMenuView() {
    cleardevice();//清屏
    //加载图片
    IMAGE img;
    loadimage(&img, L"./views/角色切换菜单界面.png");
    putimage(0, 0, &img);

    ExMessage m;
    //监听鼠标事件
    while (1)
    {
        m = getmessage(EX_MOUSE);
        switch (m.message)
        {
        case WM_LBUTTONDOWN:

            if (m.x > 90 && m.x < 255 && m.y> 480 && m.y < 530)
                characterCreateView();
            else if (m.x > 421 && m.x < 580 && m.y> 480 && m.y < 535)
                characterSwitchView();
            break;
        }
    }
}

void characterSwitchView() {
    cleardevice();//清屏
    //加载图片
    IMAGE img;
    loadimage(&img, L"./views/角色切换界面.png");
    putimage(0, 0, &img);

    setbkmode(OPAQUE);
    wenzi(300, 330,18 ,L"请输入角色ID",false);

    //监听鼠标事件
    ExMessage m;
    while (1)
    {
        m = getmessage(EX_MOUSE);
        switch (m.message)
        {
        case WM_LBUTTONDOWN:
            if (m.x > 199 && m.x < 500 && m.y> 323 && m.y < 360) {
                //输入框接受角色信息
                wchar_t inputText[30];
                InputBox(inputText, 30, L"请输入角色名");
                string str = wstringToString(inputText);

                //直到创建成功才行
                while (1) {
                    //如果输入的角色名存在，就更换当前角色
                    if (hasCharacter(str)) {
                        setCurrentCharacter(str);
                        wenzi(280, 330,18, L"角色更换成功！！！",false);
                        break;
                    }
                    //如果输入的角色名存在，再次进行输入操作
                    else {
                        InputBox(inputText, 30, L"角色不存在，请再次输入角色名");
                        //将wchar_t字符串转化成string格式
                        str = wstringToString(inputText);
                    }
                }
            }
            if (m.x > 270 && m.x < 430 && m.y> 482 && m.y < 535)
                mainView();
            break;
        }
    }
}

void mainView() {
    cleardevice();//清屏

    //加载图片
    IMAGE img;
    loadimage(&img, L"./views/mainView.png");
    putimage(0, 0, &img);

    //获得当前角色信息
    Character cur = getCurrentCharacter();
    //打印当前角色名
    setbkmode(TRANSPARENT);
    wenzi(35, 40, 18, L"当前角色：", false);
    wenzi(126, 40, 18, stringToWstring(cur.name).c_str(), false);
  
    BGM a = BGM::mainBGM;
    //如果背景音乐开启，播放背景音乐
    if (getBGMStatus())
    {
        switchBGM(a);
    }
    int tem = jianting();
    while (1) {
        switch (tem) {
        case 1:
            preStorylinesView(); break;
        case 2:
            //进入辅助切换角色界面
            characterSwitchMenuView(); break;
        case 3:
            //进入排行榜界面
            rankingListView(); break;
        case 4:
            //进入游戏设置界面
            settingsView(); break;
        case 5:
            //进入操作说明界面
            operatingInstructionsView(); break;
        case 6:
            //进入关于游戏界面
            aboutTheGameView(); break;
        case 7:
            exit(0);
        }
    }
}

void rankingListView() {
    cleardevice();

    IMAGE img;
    loadimage(&img, L"./views/排行榜界面.png"); //背景图片
    putimage(0, 1, &img);
    //获得当前角色信息
    Character cur = getCurrentCharacter();
   //打印当前角色名
    setbkmode(TRANSPARENT);
   //---------------------------------------------------------------- 
    int len;
    //调用Service层函数getSortedCharacterList(len)，获取character数组指针
    Character* characters = getSortedCharacterList(len);

    //打印排行榜字符
    if (len <= 8) {
        for (int i = 0; i < len; i++) {
            if (characters[i].biggestSAN == -1)  // 没有游戏SAN值记录就不打印在排行榜上
                continue;
            wenzi(345, 212 + i * 50, 28, stringToWstring(characters[i].name).c_str(), false);
            wenzi(460, 212 + i * 50, 28, stringToWstring(to_string(characters[i].biggestSAN)).c_str(), false);
        }
    }
    else {
        for (int i = 0; i < 8; i++) {
            if (characters[i].biggestSAN == -1)  // 没有游戏SAN值记录就不打印在排行榜上
                continue;
            wenzi(345, 212 + i * 50, 28, stringToWstring(characters[i].name).c_str(), false);
            wenzi(460, 212 + i * 50, 28, stringToWstring(to_string(characters[i].biggestSAN)).c_str(), false);
        }
    }
    //delete characters;
    //接收鼠标消息事件
    ExMessage msg;
    while (1) {
        if (peekmessage(&msg, EM_MOUSE)) {
            switch (msg.message)
            {
            case WM_LBUTTONDOWN:
                if (msg.x >= 529 && msg.x <= 676 && msg.y >= 627 && msg.y <= 677) {
                    mainView();
                }
            default:
                break;
            }
        }
    }
}

void settingsView() {
    cleardevice();//清屏
    //加载图片
    IMAGE img;
    loadimage(&img, L"./views/settingsView.png");
    putimage(0, 0, &img);

    //画滑动框
    if (getBGMStatus()) {
        //画一个红矩形
        setfillcolor(RED);//设置窗口填充色
        fillrectangle(380, 275, 450, 325);
        setfillcolor(BLACK);

        settextcolor(WHITE);
        settextstyle(30, 0, L"黑体");

        int width = textwidth(L"开");
        int height = textheight(L"开");

        outtextxy(70 / 2 - width / 2 + 380, 50 / 2 - height / 2 + 275, L"开");
        //画一个白矩形
        setfillcolor(WHITE);//设置窗口填充色
        fillrectangle(450, 275, 520, 325);
    }
    else {
        //画一个红矩形
        setfillcolor(RED);//设置窗口填充色
        fillrectangle(450, 275, 520, 325);
        //画一个白矩形
        setfillcolor(WHITE);//设置窗口填充色
        fillrectangle(380, 275, 450, 325);
    }
    if (getSoundEffectStatus()) {
        //画一个红矩形
        setfillcolor(RED);//设置窗口填充色
        fillrectangle(380, 376, 450, 427);

        settextcolor(WHITE);
        settextstyle(30, 0, L"黑体");

        int width = textwidth(L"开");
        int height = textheight(L"开");

        outtextxy(70 / 2 - width / 2 + 380, 50 / 2 - height / 2 + 376, L"开");
        //画一个白矩形
        setfillcolor(WHITE);//设置窗口填充色
        fillrectangle(450, 376, 520, 427);
    }
    else {
        //画一个红矩形
        setfillcolor(RED);//设置窗口填充色
        fillrectangle(450, 376, 520, 427);
        //画一个白矩形
        setfillcolor(WHITE);//设置窗口填充色
        fillrectangle(380, 376, 450, 427);
    }

    //接受鼠标点击事件
    ExMessage msg;
    BGM a = BGM::mainBGM;
    while (1)
    {
        if (peekmessage(&msg, EM_MOUSE))
        {
            switch (msg.message)
            {
            case WM_LBUTTONDOWN://左键点击
                if (msg.x >= 380 && msg.x <= 520 && msg.y >= 275 && msg.y <= 325)
                {
                    //开启音乐
                    if (!getBGMStatus())
                    {
                        //画一个红矩形
                        setfillcolor(RED);//设置窗口填充色
                        fillrectangle(380, 275, 450, 325);
                        setfillcolor(BLACK);
                        settextcolor(WHITE);
                        //画一个白矩形
                        setfillcolor(WHITE);//设置窗口填充色
                        fillrectangle(450, 275, 520, 325);
                        settextcolor(RED);

                        settextcolor(WHITE);
                        settextstyle(30, 0, L"黑体");

                        int width = textwidth(L"开");
                        int height = textheight(L"开");

                        outtextxy(70 / 2 - width / 2 + 380, 50 / 2 - height / 2 + 275, L"开");
                        setBGMStatus(true);
                        playBGM(a);
                    }
                    //关闭音乐
                    else if (getBGMStatus())
                    {
                        //画一个红矩形
                        setfillcolor(RED);//设置窗口填充色
                        fillrectangle(450, 275, 520, 325);
                        //画一个白矩形
                        setfillcolor(WHITE);//设置窗口填充色
                        fillrectangle(380, 275, 450, 325);
                        settextcolor(WHITE);
                        settextstyle(30, 0, L"黑体");

                        int width = textwidth(L"关");
                        int height = textheight(L"关");

                        outtextxy(70 / 2 - width / 2 + 450, 50 / 2 - height / 2 + 275, L"关");
                        setBGMStatus(false);
                        stopBGM();
                    }
                }
                if (msg.x >= 380 && msg.x <= 520 && msg.y >= 376 && msg.y <= 427)
                {
                    //开启音效
                    if (!getSoundEffectStatus())
                    {
                        //画一个红矩形
                        setfillcolor(RED);//设置窗口填充色
                        fillrectangle(380, 376, 450, 427);

                        settextcolor(WHITE);
                        settextstyle(30, 0, L"黑体");

                        int width = textwidth(L"开");
                        int height = textheight(L"开");

                        outtextxy(70 / 2 - width / 2 + 380, 50 / 2 - height / 2 + 376, L"开");
                        //画一个白矩形
                        setfillcolor(WHITE);//设置窗口填充色
                        fillrectangle(450, 376, 520, 427);
                        setSoundEffectStatus(true);
                    }
                    //关闭音效
                    else if (getSoundEffectStatus())
                    {
                        //画一个红矩形
                        setfillcolor(RED);//设置窗口填充色
                        fillrectangle(450, 376, 520, 427);
                        //画一个白矩形
                        setfillcolor(WHITE);//设置窗口填充色
                        fillrectangle(380, 376, 450, 427);

                        settextstyle(30, 0, L"黑体");

                        int width = textwidth(L"关");
                        int height = textheight(L"关");

                        outtextxy(70 / 2 - width / 2 + 450, 50 / 2 - height / 2 + 376, L"关");
                        setSoundEffectStatus(false);
                    }
                }
                if (msg.x >= 277 && msg.x <= 424 && msg.y >= 512 && msg.y <= 562)//返回菜单
                {
                    mainView();//跳转到主菜单
                }
                break;
            }
        }
    }
    return;
}

void operatingInstructionsView() {
	cleardevice();
	//加载图片
	IMAGE img;
	loadimage(&img, L"./views/operatingInstructionsView.png"); //背景图片
	putimage(0, 0, &img);
    
	//接收鼠标消息事件
	ExMessage msg;
	while (1) {
		if (peekmessage(&msg, EM_MOUSE)) {
			switch (msg.message)
			{
			case WM_LBUTTONDOWN:
				if (msg.x >= 518 && msg.x <= 665 && msg.y >= 612 && msg.y <= 662) {
					mainView();
				}
			default:
				break;
			}
		}
	}
}

void aboutTheGameView() {
    cleardevice();
    //加载图片
    IMAGE img;
    loadimage(&img, L"./views/aboutTheGameView.png");//背景图片
    putimage(0, 0, &img);

    //接收鼠标消息事件
    ExMessage msg;
    while (1) {
        if (peekmessage(&msg, EM_MOUSE)) {
            switch (msg.message)
            {
            case WM_LBUTTONDOWN:
                if (msg.x >= 277 && msg.x <= 424 && msg.y >= 570 && msg.y <= 620) {
                    mainView();
                }
            default:
                break;
            }
        }
    }
}

void preStorylinesView() {
    cleardevice(); //清屏

    IMAGE img; //定义背景图

    loadimage(&img, L"./game_materials/preStorylinesImage.png", WINDOW_WIDTH, WINDOW_HEIGHT); //加载背景图

    putimage(0, 0, &img); //输出背景图

    stopBGM();
    playBGM(BGM::storyBGM);

    ExMessage msg;

    while (1) //判断鼠标是否按到继续
    {
        if (peekmessage(&msg, EX_MOUSE))
        {
            switch (msg.message)
            {
            case WM_LBUTTONDOWN:
                if (msg.x >= 280 && msg.x <= 280 + 140 && msg.y >= 580 && msg.y <= 580 + 60)
                {
                    driveGame();
                }
                break;
            default:
                break;
            }
        }
    }
}

void gameView() {
    // 绘制背景在(0，0)点
    BeginBatchDraw();
    cleardevice();

    // 绘制该层迷宫、迷宫边界
    if (!getGameStatus()) 
        putimage(50, 50, &maze.mazeImage);
    
    // 绘制层数标记
    int curLevel = getCurrentMazeLevel();
    wstring str
        = L"第" + to_wstring(curLevel) + L"层(共" + to_wstring(MAZE_NUM) + L"层)";
    settextcolor(WHITE);
    settextstyle(0, 0, _T("黑体"));
    outtextxy(
        650 - textwidth(str.c_str()),
        50 - textheight(str.c_str()) - 2,
        str.c_str()
    );

    // 获取迷宫信息
    Maze ma = getMaze();

    // 绘制出口标记
    putimage(
        ma.exitP.x - 20 + (40 - exitPic.getwidth()) / 2,
        ma.exitP.y - 20 + (40 - exitPic.getheight()) / 2,
        &exitPic
    );

    // 绘制玩家
    Point pp = getPlayerP();
    setfillcolor(WHITE);
    solidcircle(pp.x, pp.y, 5);

    // 手电筒灯光绘制
    if (getGameStatus()) 
        drawLightEffect();
    
    // 绘制怪物
    for (Monster mon : maze.monsters) {
        if (!mon.isFetched) {
            if (mon.moveMode) {
                if (mon.curDirection)
                    putimage(
                        mon.curP.x - 20 + (40 - monsterLR.getwidth()) / 2,
                        mon.curP.y - 20 + (40 - monsterLR.getheight()) / 2,
                        &monsterLR
                    );
                else
                    putimage(
                        mon.curP.x - 20 + (40 - monsterRL.getwidth()) / 2,
                        mon.curP.y - 20 + (40 - monsterRL.getheight()) / 2,
                        &monsterRL
                    );
            }
            else {
                putimage(
                    mon.curP.x - 20 + (40 - batPic.getwidth()) / 2,
                    mon.curP.y - 20 + (40 - batPic.getheight()) / 2,
                    &batPic
                );
            }
        }
    }

    // 绘制道具
    for (Prop prop : maze.props) {
        if (!prop.isFetched) {
            putimage(
                prop.location.x - 20 + (40 - propPic.getwidth()) / 2,
                prop.location.y - 20 + (40 - propPic.getheight()) / 2,
                &propPic
            );
        }
    }

    // 绘制SAN值条及数值
    int sanBarVolume = getSANBar().curVolume;
    str = L"SAN值条";
    settextcolor(RED);
    settextstyle(0, 0, _T("黑体"));
    int textW = textwidth(str.c_str());
    int textH = textheight(str.c_str());
    outtextxy(50, 650 + (50 - textH) / 2, str.c_str());
    // 外部
    setlinecolor(RGB(255, 94, 11));
    setlinestyle(PS_SOLID, 2);
    rectangle(
        50 + textW + 3 - 1,
        650 + (50 - 20) / 2 - 1,
        50 + textW + 3 + 300 + 1,
        650 + (50 - 20) / 2 + 20 + 1
    );
    // 内部
    setfillcolor(RED);
    fillrectangle(
        50 + textW + 3,
        650 + (50 - 20) / 2,
        50 + textW + 3 + sanBarVolume * 3,
        650 + (50 - 20) / 2 + 20
    );
    str = to_wstring(sanBarVolume) + L"/100";
    settextcolor(WHITE);
    settextstyle(0, 0, _T("黑体"));
    textW = textwidth(str.c_str());
    textH = textheight(str.c_str());
    outtextxy(
        50 + textW + 3 + (300 - textW) / 2,
        650 + (50 - 20) / 2 + (20 - textH) / 2,
        str.c_str()
    );

    // 绘制当前角色信息
    str = L"当前角色: " + stringToWstring(getCurrentCharacter().name);
    settextcolor(WHITE);
    settextstyle(0, 0, _T("黑体"));
    outtextxy(
        650 - textwidth(str.c_str()),
        650 + (50 - textheight(str.c_str())) / 2,
        str.c_str()
    );
   EndBatchDraw();

    // 检测和处理
   detectHorrorEvent();
   detectStorylines();
   detectProp();
   detectMonster();
   detectExit();
   detectSANBarEmpty();
}

void drawLightEffect() {    
    Point pp = getPlayerP();
    Point mp = getMouseP();

    double dx = mp.x - pp.x;  // 鼠标和人x轴方向的距离
    double dy = mp.y - pp.y;  // 鼠标和人y轴方向的距离

    // 求灯光角度
    double angle;
    if (dx == 0 && dy == 0)
        angle = 0;
    else if (dx != 0 && dy != 0)
        angle = atan(dy / dx);
    else if (dx == 0)
        angle = dy > 0 ? PI / 2 : PI * 3 / 2;
    else
        angle = 0;
    if (dx < 0)
        angle += PI; 
    if (angle < 0)
        angle += 2 * PI;

    double a1 = angle - LIGHT_ANGLE / 2;
    double a2 = angle + LIGHT_ANGLE / 2;

    for (double a = a1; a < a2; a += PI / 360) {
        for (int d = 0; d < LIGHT_DISTANCE; d++) {
            int x = (int)(pp.x + d * cos(a));
            int y = (int)(pp.y + d * sin(a));
            if (x <= 0 || x >= WINDOW_WIDTH || y <= 0 || y >= WINDOW_HEIGHT)
                break;
            if (mazeImageBuffer[(y - 50) * MAZE_WIDTH + x - 50] != ROAD_COLOR)   // 墙，不绘制光线
                break;
            screenBuffer[y * WINDOW_WIDTH + x] += 0x202000;
        }
    }
}

void gameDarken() {
    // 第一步闪
    int time[7] = { 1000, 50, 500, 50, 50, 50, 50 };
    for (int i = 0; i < 7; i++) {
        if (i % 2 == 0) {
            gameView();
        }
        else {
            cleardevice();
        }
        Sleep(time[i]);
    }

    // 第二步慢慢变暗消失不见
    for (int i = 255; i >= 0; i -= 5) {
        for (int x = 50; x < WINDOW_WIDTH - 50; x++) {
            for (int y = 50; y < WINDOW_HEIGHT - 50; y++) {
                if (screenBuffer[y * WINDOW_WIDTH + x] != ROAD_COLOR) {
                    screenBuffer[y * WINDOW_WIDTH + x] -= 0x050505;
                }
            }
        }
        Sleep(20);
        EndBatchDraw();
    }
    setGameStatus(true);
}

void pauseView() {
    IMAGE img;
    loadimage(&img, L"./views/pauseView.png", 468, 330);
    putimage(111, 197, &img);
    ExMessage msg;
    while (1)
    {
        if (peekmessage(&msg, EX_MOUSE))
        {
            switch (msg.message)
            {
            case WM_LBUTTONDOWN:
                if (msg.x >= 214 && msg.x <= 214 + 98 && msg.y >= 341 && msg.y <= 341 + 41)
                {
                    setPauseStatus(false);
                    break;
                }
                if (msg.x >= 375 && msg.x <= 375 + 98 && msg.y >= 341 && msg.y <= 341 + 41)
                {
                    mainView();
                    break;
                }
            default:
                break;
            }
        }
    }
}

void winView() {
    cleardevice();
    IMAGE img;
    loadimage(&img, L"./views/winView.png", WINDOW_WIDTH, WINDOW_HEIGHT);
    putimage(0, 0, &img);
    switchBGM(BGM::winBGM);

    updateRecord();
    setCurrentMazeLevel(1);

    ExMessage msg;
    while (1)
    {
        if (peekmessage(&msg, EX_MOUSE))
        {
            switch (msg.message)
            {
            case WM_LBUTTONDOWN:
                if (msg.x >= 96 && msg.x <= 96 + 184 && msg.y >= 616 && msg.y <= 616 + 66)
                {
                    driveGame();
                    break;
                }
                if (msg.x >= 403 && msg.x <= 403 + 184 && msg.y >= 616 && msg.y <= 616 + 66)
                {
                    mainView();
                    break;
                }
            default:
                break;
            }
        }
    }
}

void loseView() {
    cleardevice();
    IMAGE img;
    loadimage(&img, L"./views/loseView.png", WINDOW_WIDTH, WINDOW_HEIGHT);
    putimage(0, 0, &img);

    setCurrentMazeLevel(1);

    ExMessage msg;
    while (1)
    {
        if (peekmessage(&msg, EX_MOUSE))
        {
            switch (msg.message)
            {
            case WM_LBUTTONDOWN:
                if (msg.x >= 118 && msg.x <= 118 + 185 && msg.y >= 350 && msg.y <= 350 + 64)
                {
                    driveGame();
                    break;
                }
                if (msg.x >= 413 && msg.x <= 413 + 185 && msg.y >= 350 && msg.y <= 350 + 64)
                {
                    mainView();
                    break;
                }
            default:
                break;
            }
        }
    }
}
