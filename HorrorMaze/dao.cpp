#include "dao.h"

bool isCharacterExisted(string characterName) {
    string str = characterName;
    ifstream ifs("./character_list.txt");//读取文件
    if (!ifs.good())
    {
        cerr << "ifstream open file error!\n";
        return false;
    }
    string line;
    while (getline(ifs, line))    //获取每一行数据
    {
        istringstream s(line);
        string out;
        while (s >> out) {
            if (str == out)
            {
                ifs.close();
                return true;
            }
        }
    }
    return false;
}

void appendOneCharacterLine(string text) {
    string str = text;
    string dir = "./character_list.txt";
    ofstream ofs(dir, std::ios::app); //在文档中添加字符串
    if (!ofs)
    {
        cerr << "ofstream error!" << endl;
    }
    ofs << str << '\n';  //在文件末尾追加字符串
    ofs.close();
}

int countFileLines(string fileDir) {
    string str = fileDir;
    ifstream ifs(fileDir);  //读取文件
    if (!ifs.good())
    {
        cerr << "ifstream open file error!\n";
        return -1;
    }
    string line;
    //vector<string> lines;
    int i = 0;

    while (getline(ifs, line))    //获取每一行数据
    {
        //lines.push_back(line);   //将每一行依次存入到vector中
        if (line == "")
            continue;	//不统计空行
        i++;
    }
    ifs.close();
    return i;
}

string* getCharacterInfo(int& len) {
    ifstream ifs("./character_list.txt");
    len = countFileLines("./character_list.txt");

    string* arr = new string[len];
    string line;
    int i = 0;
    while (getline(ifs, line))    //获取每一行数据
    {
        if (line == "")
            continue;	//不加入空行
        arr[i++] = line;
    }
    return arr;
}

void loadMazeImage(wstring fileDir) {
    IMAGE img;
    loadimage(&img, fileDir.c_str());
    maze.mazeImage = img;
}

void loadMazeInfo(string fileDir) {
    wfstream inFile;
    inFile.open(fileDir);
    if (!inFile.is_open()) {
        cout << "不能打开该文件！" << endl;
        exit(EXIT_FAILURE);
    }

    inFile >> maze.entranceP.x >> maze.entranceP.y;
    inFile >> maze.exitP.x >> maze.exitP.y;

    for (auto& horrorEvent : maze.horrorEvents) {
        inFile >> horrorEvent.location.x >> horrorEvent.location.y;
        wstring dir;
        inFile >> dir;
        IMAGE img;
        loadimage(&img, dir.c_str(), 700, 700);
        horrorEvent.horrorImage = img;
        horrorEvent.isFetched = false;
    }

    for (auto& prop : maze.props) {
        inFile >> prop.location.x >> prop.location.y;
        prop.isFetched = false;
    }

    for (auto& mon : maze.monsters) {
        inFile >> mon.startP.x >> mon.startP.y >> mon.endP.x >> mon.endP.y
            >> mon.moveMode >> mon.curDirection >> mon.harm;
        if (mon.curDirection)
            mon.curP = mon.startP;
        else
            mon.curP = mon.endP;
        mon.isFetched = false;
    }

    for (auto& storyline : maze.storylines) {
        wstring dir;
        inFile >> dir;
        IMAGE img;
        loadimage(&img, dir.c_str());
        storyline.storylineImage = img;
        inFile >> storyline.location.x >> storyline.location.y;
        storyline.isFetched = false;
    }

    inFile.close();
}

void updateCharacterRecord(string characterName, int biggestSAN) {
    string str = characterName;
    int san = biggestSAN;
    ifstream ifs("character_list.txt");  //读取文件
    if (!ifs.good())
    {
        cerr << "ifstream open file error!\n";
        return;
    }
    string line;
    vector<string> lines;
    vector<string> a;
    string b;
    while (getline(ifs, line))    //获取每一行数据
    {
        lines.push_back(line);   //将每一行依次存入到vector中
        istringstream s(line);
        string out;
        while (s >> out) {
            if (out == str)
            {
                b = line;
            }
        }
    }

    istringstream st(b);
    string out1;
    while (st >> out1) {
        a.push_back(out1);
    }
    int num = 0;

    istringstream ss(a[1]);
    ss >> num;
    if (san > num)
    {
        auto& val2 = a.back();
        val2 = to_string(san);
    }
    string d = a[0] + ' ' + a[1];

    for (int j = 0; j < lines.size(); j++)
    {
        istringstream st1(lines[j]);
        string out2;
        while (st1 >> out2) {
            if (out2 == a[0])
            {
                lines[j] = d;
            }
        }
    }
    ifs.close();

    ofstream ofs("character_list.txt");    //把内容输出到txt文件中
    if (!ofs.good())
    {
        cerr << "ofstream open file error!\n";
        return;
    }
    for (auto& line : lines)
    {
        ofs << line << '\n';
    }
    ofs.close();
}
