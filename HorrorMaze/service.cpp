#include "service.h"
#include "view.h"
#include "dao.h"
#include "utils.h"
#include <string>
#include <graphics.h>
#include <cassert>

// Service层与View层共用全局变量
DWORD* screenBuffer; // 获取整个屏幕的显示缓冲区，用于控制游戏明暗变化
DWORD* mazeImageBuffer; // 获取迷宫图片的显示缓冲区，用于判断迷宫图片中的墙和路
IMAGE batPic, monsterLR, monsterRL; // 用于加载怪物图片
IMAGE exitPic;   // 用于加载出口标记
IMAGE propPic;   // 用于加载道具图片

bool hasCharacter(string characterName) {
    if (isCharacterExisted(characterName)) {
        return true;
    }
    else {
        return false;
    }
}

void createCharacter(string characterName) {
    Character new_character;
    new_character.name = characterName;
    new_character.biggestSAN = -1;
    string text = new_character.name + " " + to_string(new_character.biggestSAN);
    appendOneCharacterLine(text);
}

void createCharacter(string characterName, int biggestSAN) {
    Character new_character;
    new_character.name = characterName;
    new_character.biggestSAN = biggestSAN;
    string text = new_character.name + " " + to_string(new_character.biggestSAN);
    appendOneCharacterLine(text);
}

Character getCurrentCharacter() {
    return currentCharacter;
}

void setCurrentCharacter(string characterName) {
    currentCharacter.name = characterName;
    currentCharacter.biggestSAN = -1;
}

void setCurrentCharacter(string characterName, int biggestSan) {
    currentCharacter.name = characterName;
    currentCharacter.biggestSAN = biggestSan;
    string txt = characterName + "    " + to_string(biggestSan);
    appendOneCharacterLine(txt);
}

int partition(Character arr[], int low, int high) {
    int pivot_san = arr[low].biggestSAN;
    string pivot_name = arr[low].name;

    while (low < high) {
        while (low < high && arr[high].biggestSAN <= pivot_san) {
            --high;
        }
        arr[low] = arr[high];
        while (low < high && arr[low].biggestSAN >= pivot_san) {
            ++low;
        }
        arr[high] = arr[low];
    }
    arr[low].biggestSAN = pivot_san;
    arr[low].name = pivot_name;

    return low;
}

void quickSort(Character arr[], int low, int high) {
    if (low < high) {
        int pivot_index = partition(arr, low, high);
        quickSort(arr, low, pivot_index - 1);
        quickSort(arr, pivot_index + 1, high);
    }
}

Character* getSortedCharacterList(int& len) {
    string* characters_info = getCharacterInfo(len);

    Character* characters = new Character[len];
    for (int i = 0; i < len; i++) {
        string name;
        int san = 0;
        string s = characters_info[i];
        int j = 0;
        while (j < s.length()) {
            if (s[j] != ' ')
                j++;
            else
                break;
        }
        name = s.substr(0, j);
        while (j < s.length()) {
            if (s[j] == ' ')
                j++;
            else
                break;
        }
        try {
            san = stoi(s.substr(j, s.length() - j));
        }
        catch (std::invalid_argument&) {
            cout << "Invalid_argument" << endl;
        }
        characters[i].name = name;
        characters[i].biggestSAN = san;
    }

    delete[]characters_info;
    quickSort(characters, 0, len - 1);
    return characters;
}

Maze getMaze() {
    return maze;
}

int getCurrentMazeLevel() {
    return currentMazeLevel;
}

Point getPlayerP() {
    return playerP;
}

Point getMouseP() {
    return mouseP;
}

SANBar getSANBar() {
    return sanBar;
}

bool getGameStatus() {
    return isBegin;
}

bool getPauseStatus() {
    return isPaused;
}

void setMonster(int i, Point curP, bool curDirection)
{
    maze.monsters[i].curP.x = curP.x;
    maze.monsters[i].curP.y = curP.y;
    maze.monsters[i].curDirection = curDirection;
}

void setProp(int i, bool status)
{
    maze.props[i].isFetched = status;
}

void setMaze(IMAGE mazeImage, Point exitP, Point entranceP, Prop* props,
    Monster* monsters, HorrorEvent* horrorEvents, Storyline* storylines) {
    maze.mazeImage = mazeImage;
    maze.exitP = exitP;
    maze.entranceP = entranceP;

    for (int i = 0; i < PROPS_NUM; i++)
        maze.props[i] = props[i];
    for (int i = 0; i < MONSTERS_NUM; i++)
        maze.monsters[i] = monsters[i];
    for (int i = 0; i < HORROR_EVENT_NUM; i++)
        maze.horrorEvents[i] = horrorEvents[i];
    for (int i = 0; i < STORYLINES_NUM; i++)
        maze.storylines[i] = storylines[i];
}

void setCurrentMazeLevel(int level) {
    currentMazeLevel = level;
}

void setPlayerP(Point loc) {
    playerP = loc;
}

void setMouseP(Point loc) {
    mouseP = loc;
}

void setSANBar(int volume, int maxVolume) {
    if (volume > 100) {
        sanBar.curVolume = 100;
    }
    else if (volume < 0) {
        sanBar.curVolume = 0;
    }
    else {
        sanBar.curVolume = volume;
    }
    sanBar.maxVolume = maxVolume;
}

void setGameStatus(bool status) {
    isBegin = status;
}

void setPauseStatus(bool status) {
    isPaused = status;
}

void driveGame() {
    initGame();
    stopBGM();
    playBGM(BGM::gameBGM1);
    gameDarken();

    int cnt = 0;
    while (true) {
        cnt++;
        Sleep(15);
        if (!getPauseStatus()) {
            gameView();
            updatePlayer();
            updateMouse();
            if (cnt == 5) {
                updateMonsters();
                cnt = 0;
            }
        }
        else
            pauseView();
    }
}

void initGame() {
    int mazeLevel = getCurrentMazeLevel();
    wstring mazeImageDir = L"./mazes/maze" + to_wstring(mazeLevel) + L".png";
    loadMazeImage(mazeImageDir);
    string mazeInfoDir = "./mazes/maze" + to_string(mazeLevel) + "_info.txt";
    loadMazeInfo(mazeInfoDir);

    stopBGM();
    playBGM(BGM::gameBGM1);

    // 加载怪物的图片
    loadimage(&monsterLR, L"./game_materials/monster2-leftToRight.png", 25, 25, true);
    loadimage(&monsterRL, L"./game_materials/monster2-RightToLeft.png", 25, 25, true);
    loadimage(&batPic, L"./game_materials/monster.png", 25, 25, true);
   
    // 加载出口标记图片
    loadimage(&exitPic, L"./game_materials/exitMark.png");

    // 加载道具图片
    loadimage(&propPic, L"./game_materials/prop.png", 25, 25);

    // 加载显示缓冲区
    screenBuffer = GetImageBuffer();
    mazeImageBuffer = GetImageBuffer(&maze.mazeImage);

    // 设置出入口坐标
    Maze curMaze = getMaze();
    setPlayerP(curMaze.entranceP);
    setMouseP(curMaze.entranceP);

    if (mazeLevel == 1) {
        setSANBar(100, 100);
        switchBGM(BGM::mainBGM);
    }

    setGameStatus(false);
}

void updatePlayer() {
    int r = 5;  // 玩家半径
    Point p = getPlayerP();

    // 接收用户键盘操作
    // W键和方向上键
    if (GetAsyncKeyState(VK_UP) & 0x8000 || GetAsyncKeyState('W') & 0x8000) {
        int x = p.x - r;
        int y = p.y - r - 1;
        while (x <= p.x + r) {
            if (mazeImageBuffer[(y - 50) * MAZE_WIDTH + x - 50] != ROAD_COLOR)
                break;
            x++;
        }
        if (x == p.x + r + 1)
            setPlayerP({ p.x, p.y - 1 });
    }

    // A键和方向左键
    if (GetAsyncKeyState(VK_LEFT) & 0x8000 || GetAsyncKeyState('A') & 0x8000) {
        int x = p.x - r - 1;
        int y = p.y - r;
        while (y <= p.y + r) {
            if (mazeImageBuffer[(y - 50) * MAZE_WIDTH + x - 50] != ROAD_COLOR)
                break;
            y++;
        }
        if (y == p.y + r + 1)
            setPlayerP({ p.x - 1, p.y });
    }

    // S键和方向下键
    if (GetAsyncKeyState(VK_DOWN) & 0x8000 || GetAsyncKeyState('S') & 0x8000) {
        int x = p.x - r;
        int y = p.y + r + 1;
        while (x <= p.x + r) {
            if (mazeImageBuffer[(y - 50) * MAZE_WIDTH + x - 50] != ROAD_COLOR)
                break;
            x++;
        }
        if (x == p.x + r + 1)
            setPlayerP({ p.x, p.y + 1 });
    }

    // D键和方向右键
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000 || GetAsyncKeyState('D') & 0x8000) {
        int x = p.x + r + 1;
        int y = p.y - r;
        while (y <= p.y + r) {
            if (mazeImageBuffer[(y - 50) * MAZE_WIDTH + x - 50] != ROAD_COLOR)
                break;
            y++;
        }
        if (y == p.y + r + 1)
            setPlayerP({ p.x + 1, p.y });
    }
}

void updateMouse() {
    MOUSEMSG m;
    while (MouseHit())
    {
        m = GetMouseMsg();
        setMouseP({ m.x, m.y });
    }
}

void updateMonsters() {
    Maze ma = getMaze();
    for (int i = 0; i < MONSTERS_NUM; i++) {
        int step = 5;  // 怪物每次移动的步长
        Monster m = ma.monsters[i];
        Point curP = m.curP;
        Point endP = m.endP;
        Point startP = m.startP;
        if (m.moveMode) {  // 水平移动
            if (m.curDirection) {  // 从左到右
                if (curP.x + step < endP.x)
                    setMonster(i, { curP.x + step, curP.y }, true);
                else
                    setMonster(i, { endP.x, curP.y }, false);
            }
            else {  // 从右到左
                if (curP.x - step > startP.x)
                    setMonster(i, { curP.x - step,curP.y }, false);
                else
                    setMonster(i, { startP.x, curP.y }, true);
            }
        }
        else {  // 竖直移动
            if (m.curDirection) {  // 从上到下
                if (curP.y + step < endP.y)
                    setMonster(i, { curP.x, curP.y + step }, true);
                else
                    setMonster(i, { curP.x, endP.y }, false);
            }
            else {  // 从下到上 e -> s
                if (curP.y - step > startP.y)
                    setMonster(i, { curP.x,curP.y - step }, false);
                else
                    setMonster(i, { curP.x, startP.y }, true);
            }
        }
    }
}

void detectHorrorEvent() {
    for (int i = 0; i < HORROR_EVENT_NUM; i++) {
        if (maze.horrorEvents[i].isFetched)
            continue;
        int a = playerP.x - maze.horrorEvents[i].location.x;
        int b = playerP.y - maze.horrorEvents[i].location.y;
        int s = a * a + b * b;
        if (s < 200) {
            maze.horrorEvents[i].isFetched = true;
            playSoundEffect(SoundEffect::horror);
            putimage(0, 0, &maze.horrorEvents[i].horrorImage);
            setSANBar(sanBar.curVolume - 5, 100);
            Sleep(2000);
            stopSoundEffect();
            gameView();
        }
    }
}

void detectStorylines() {
    for (int i = 0; i < STORYLINES_NUM; i++) {
        if (maze.storylines[i].isFetched)
            continue;
        int a = playerP.x - maze.storylines[i].location.x;
        int b = playerP.y - maze.storylines[i].location.y;
        int s = a * a + b * b;
        if (s < 200) {
            playSoundEffect(SoundEffect::storylineBox);
            maze.storylines[i].isFetched = true;
            putimage(25, 480, &maze.storylines[i].storylineImage);
            Sleep(1000);
            stopSoundEffect();
            ExMessage msg;
            while (true) {
                if (peekmessage(&msg, EX_MOUSE)) {
                    switch (msg.message) {
                    case WM_LBUTTONDOWN:
                        if (msg.x >= 619 && msg.x <= 666 && msg.y >= 491 && msg.y <= 534)
                            return;
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}

void detectProp() {
    for (int i = 0; i < PROPS_NUM; i++) {
        int a = playerP.x - maze.props[i].location.x;
        int b = playerP.y - maze.props[i].location.y;
        int s = a * a + b * b;      //计算距离
        if (s < 150 && !maze.props[i].isFetched) {        //如果距离小于10且道具未被获取
            playSoundEffect(SoundEffect::getProps);
            srand((int)time(0));
            int r = (rand() % (50 + 50 + 1)) - 50;
            if (r > 0) {
                wstring t1 = L"你获得了增益道具，SAN + " + to_wstring(r);
                outtextxy(250, 350, t1.c_str());
                Sleep(1000);
            }
            else if (r < 0) {
                wstring t1 = L"你获得了减益道具，SAN - " + to_wstring(-r);
                outtextxy(250, 350, t1.c_str());
                Sleep(1000);
            }
            else {
                wstring t1 = L"你获得了无效道具，SAN不变";
                outtextxy(250, 350, t1.c_str());
                Sleep(1000);
            }
            setProp(i, true);
            setSANBar(sanBar.curVolume + r, sanBar.maxVolume);
            stopSoundEffect();
        }
    }
}

void detectExit() {
    int a = playerP.x - maze.exitP.x;
    int b = playerP.y - maze.exitP.y;
    int s = a * a + b * b;  //计算距离
    if (s < 100) {           //如果距离小于5
        if (currentMazeLevel < MAZE_NUM) {
            setCurrentMazeLevel(currentMazeLevel + 1);
            driveGame();
        }
        else if (currentMazeLevel == MAZE_NUM) {
            winView();
        }
    }
}

void detectSANBarEmpty() {
    if (sanBar.curVolume == 0)
        loseView();
}

void detectMonster()
{
    for (int i = 0; i < MONSTERS_NUM; i++) {
        int a = playerP.x - maze.monsters[i].curP.x;
        int b = playerP.y - maze.monsters[i].curP.y;
        int s = a * a + b * b;      //计算距离
        if (s < 200 && !maze.monsters[i].isFetched) {
            playSoundEffect(SoundEffect::injure);
            setSANBar(sanBar.curVolume - maze.monsters[i].harm, sanBar.maxVolume);
            maze.monsters[i].isFetched = true;
            Sleep(500);
            stopSoundEffect();
        }
    }
}

void detectPause() {}

void updateRecord() {
    updateCharacterRecord(
        getCurrentCharacter().name,
        getSANBar().curVolume
    );
}

void switchBGM(BGM newMusic) {
    stopBGM();
    playBGM(newMusic);
}

bool getBGMStatus() {
    return bgmActivated;
}

bool getSoundEffectStatus() {
    return soundEffectActivated;
}

void setBGMStatus(bool status) {
    bgmActivated = status;
}

void setSoundEffectStatus(bool status) {
    soundEffectActivated = status;
}
