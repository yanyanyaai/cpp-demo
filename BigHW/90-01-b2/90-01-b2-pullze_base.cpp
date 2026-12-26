/* 2353986 闫宇菲 大数据 */
#include <iomanip>
#include <tchar.h>
#include <string.h>
#include <Windows.h>
#include "../include/cmd_console_tools.h"
#include "90-01-b2-pullze.h"
#include <iostream>
using namespace std;

void solutions(char xuan) {
	int n = 0;
	while (1) {
		cout << "请输入区域大小（5/10/15）：";
		cin >> n;
		if (n != 5 && n != 10 && n != 15) {
			continue;
		}
		else {
			break;
		}
	}
	system("cls");
	beijing(n);
}
