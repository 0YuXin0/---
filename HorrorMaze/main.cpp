#include <iostream>
#include "view.h"
#include "base_data.h"
#include "utils.h"
using namespace std;

void setupProject()
{
	initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);
	characterCreateView();  // 入口是角色建立页面
}


int main()
{
	setupProject();
	return 0;
}