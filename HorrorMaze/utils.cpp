#include "utils.h"

void playBGM(BGM music) {
    //如果音乐开启，播放音乐
    //如果音乐关闭，此函数什么也不做
    if (getBGMStatus()) {
        switch (music) {
        case BGM::mainBGM:
        {
            mciSendString(L"open ./music/菜单背景音乐.mp3", 0, 0, 0);
            mciSendString(L"play ./music/菜单背景音乐.mp3 repeat", 0, 0, 0);
            break;
        }
        case BGM::storyBGM:
        {
            mciSendString(L"open ./music/剧情背景音乐.mp3", 0, 0, 0);
            mciSendString(L"play ./music/剧情背景音乐.mp3 repeat", 0, 0, 0);
            break;
        }
        case BGM::gameBGM1:
        {
            mciSendString(L"open ./music/游戏背景音乐1.mp3", 0, 0, 0);
            mciSendString(L"play ./music/游戏背景音乐1.mp3 repeat", 0, 0, 0);
            break;
        }
        case BGM::winBGM:
        {
            mciSendString(L"open ./music/胜利音乐.mp3", 0, 0, 0);
            mciSendString(L"play ./music/胜利音乐.mp3 repeat", 0, 0, 0);
            break;
        }
        }
    }
}

void stopBGM() {
    mciSendString(L"stop ./music/菜单背景音乐.mp3", 0, 0, 0);
    mciSendString(L"close ./music/菜单背景音乐.mp3", 0, 0, 0);
    mciSendString(L"stop  ./music/剧情背景音乐.mp3", 0, 0, 0);
    mciSendString(L"close ./music/剧情背景音乐.mp3", 0, 0, 0);
    mciSendString(L"stop ./music/胜利音乐.mp3", 0, 0, 0);
    mciSendString(L"close ./music/胜利音乐.mp3", 0, 0, 0);
    mciSendString(L"stop  ./music/游戏背景音乐1.mp3", 0, 0, 0);
    mciSendString(L"close ./music/游戏背景音乐1.mp3", 0, 0, 0);
}

void playSoundEffect(SoundEffect music) {
    //如果音效开启，播放音效
    //如果音效关闭，此函数什么也不做
    if (getSoundEffectStatus()) {
        switch (music) {
        case SoundEffect::horror:
        {
            mciSendString(L"open ./music/尖叫.mp3", 0, 0, 0);//把音乐地址放入
            mciSendString(L"play ./music/尖叫.mp3", 0, 0, 0);
            break;
        }
        case SoundEffect::getProps:
        {
            mciSendString(L"open ./music/道具获得.wav", 0, 0, 0);//把音乐地址放入
            mciSendString(L"play ./music/道具获得.wav", 0, 0, 0);
            break;
        }
        case SoundEffect::injure:
        {
            mciSendString(L"open ./music/受到伤害.wav", 0, 0, 0);//把音乐地址放入
            mciSendString(L"play ./music/受到伤害.wav", 0, 0, 0);
            break;
        }
        case SoundEffect::storylineBox:
        {
            mciSendString(L"open ./music/剧情框.mp3", 0, 0, 0);//把音乐地址放入
            mciSendString(L"play ./music/剧情框.mp3", 0, 0, 0);
            break;
        }
        }
    }
}

void stopSoundEffect() {
    mciSendString(L"close ./music/尖叫.mp3", 0, 0, 0);
    mciSendString(L"close ./music/道具获得.wav", 0, 0, 0);
    mciSendString(L"close ./music/受到伤害.wav", 0, 0, 0);
    mciSendString(L"close ./music/剧情框.mp3", 0, 0, 0);
}

void mazeArrayGenerate(const std::string& outputFileDir, int num)
{
    assert(M % 2 && N % 2);  // 矩阵长宽必须是奇数(迷宫性质)

    char maze[M][N];
    for (int k = 0; k < num; k++) {
        for (int i = 0; i < M; i++) {
            for (int j = 0; j < N; j++) {
                if (i % 2 && j % 2)
                    maze[i][j] = ROAD;
                else
                    maze[i][j] = WALL;
            }
        }
        maze[entranceLoc.x][entranceLoc.y] = ROAD;
        maze[exitLoc.x][exitLoc.y] = ROAD;

        bool visited[M][N]{ false };
        const int d[4][2]{
                {0, -1},
                {-1, 0},
                {1, 0},
                {0, 1}
        };  // 四个方向
        Point randomQueue[N * M];
        int top = -1;  // 指向最后一个元素
        Point first;
        first.x = entranceLoc.x;
        first.y = entranceLoc.y + 1;
        randomQueue[++top] = first;
        visited[first.x][first.y] = true;

        while (top != -1) {
            if (top > 0) {
                srand((unsigned int)time(nullptr));
                int randomIdx = rand() % top;  // 生成[0, top)的随机整数
                std::swap(randomQueue[randomIdx], randomQueue[top]);
            }
            Point curP = randomQueue[top--];
            for (int i = 0; i < 4; i++) {
                Point newP;
                newP.x = curP.x + d[i][0] * 2;
                newP.y = curP.y + d[i][1] * 2;
                if (newP.x >= 0 && newP.x < M && newP.y >= 0 && newP.y < N && !visited[newP.x][newP.y]) {
                    randomQueue[++top] = newP;
                    visited[newP.x][newP.y] = true;
                    maze[(curP.x + newP.x) / 2][(curP.y + newP.y) / 2] = ROAD;
                }
            }
        }

        // 文件输出
        std::ofstream outFile;  // 声明一个文件输出对象
        outFile.open(outputFileDir, std::ios::app);  // 关联一个文件(不存在将会创建)，直接覆盖写入
        outFile << M << ' ' << N << std::endl;
        for (auto& row : maze) {
            for (auto col : row) {
                outFile << col << ' ';
            }
            outFile << std::endl;
        }
        outFile << std::endl;
        outFile.close();  // 关闭文件 (忘记的话程序终止也会自动关闭)
    }
}

void mazeImageGenerate(std::string inputFileDir, std::string outputFileDir)
{
    int screenWidth = blockSize * M;
    int screenHeight = blockSize * N;

    // 初始化窗口
    initgraph(screenWidth, screenHeight);

    // 逐行绘制
    std::ifstream inFile;  // 声明一个文件输入对象
    inFile.open(inputFileDir);  // 关联一个文件
    if (!inFile.is_open()) {  // 没有成功打开文件(如文件不存在)
        std::cout << "不能打开该文件！" << std::endl;
        exit(EXIT_FAILURE);  // 中止程序
    }
    int m, n;
    std::string strLine;
    while (inFile >> m >> n) {
        getline(inFile, strLine);
        int xt = 0, yt = 0;
        int xb = blockSize, yb = blockSize;
        for (int i = 0; i < m; i++) {
            getline(inFile, strLine);
            for (char c : strLine) {
                if (c == ROAD) {  // 绘制路块
                    //setfillcolor(BLACK);
                    //solidrectangle(xt, yt, xb, yb);
                    setfillcolor(RGB(195, 195, 195));
                    solidrectangle(xt, yt, xb, yb);
                }
                else if (c == WALL) {  // 绘制墙块
                    //setfillcolor(WHITE);
                    //solidrectangle(xt, yt, xb, yb);
                    IMAGE img;
                    loadimage(&img, L"墙.png", 40, 40);
                    putimage(xt, yt, &img);
                }
                else continue;
                xt += blockSize;
                xb += blockSize;
            }
            yt += blockSize;
            yb += blockSize;
            xt = 0;
            xb = blockSize;
        }
        break;
    }

    // 保存
    saveimage(stringToWstring(outputFileDir).c_str());
}

int jianting() {
    ExMessage m;
    //监听鼠标事件
    while (1)
    {
        m = getmessage(EX_MOUSE);
        switch (m.message)
        {
        case WM_LBUTTONDOWN:

            if (m.x > 345 && m.x < 490 && m.y> 350 && m.y < 420)
                return 1;
            else if (m.x > 25 && m.x < 160 && m.y > 225 && m.y < 265)
                return 2;
            else if (m.x > 25 && m.x < 160 && m.y > 280 && m.y < 320)
                return 3;
            else if (m.x > 25 && m.x < 160 && m.y > 335 && m.y < 377)
                return 4;
            else if (m.x > 25 && m.x < 160 && m.y > 392 && m.y < 435)
                return 5;
            else if (m.x > 25 && m.x < 160 && m.y > 455 && m.y < 493)
                return 6;
            else if (m.x > 25 && m.x < 160 && m.y > 514 && m.y < 550)
                return 7;
            break;
        }
    }
}

void wenzi(int x, int y, int size, const LPCTSTR text, boolean flag) {
    //参数依次是横坐标，纵坐标，尺寸，文本，判断文字是否居中            
    LOGFONT f;//创建结构体
    gettextstyle(&f);                   // 获取当前字体设置
    f.lfHeight = size;                  //字体高度
    _tcscpy_s(f.lfFaceName, _T("黑体"));//设置字体
    f.lfQuality = PROOF_QUALITY;        //文字抗锯齿
    settextstyle(&f);
    if (flag) {
        int texts_x = x - textwidth(text) / 2;
        int texts_y = y - textheight(text) / 2;
        outtextxy(texts_x, texts_y, text);//在指定位置输出字符串
    }
    else {
        outtextxy(x, y, text);
    }
}

wstring stringToWstring(string s) {
    wstring ws;
    for (auto c : s) 
        ws += c;
    return ws;
}

string wstringToString(wstring ws) {
    string s;
    for (auto c : ws)
        s += c;
    return s;
}