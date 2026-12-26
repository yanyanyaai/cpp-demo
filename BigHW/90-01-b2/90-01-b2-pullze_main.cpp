/* 2353986 闫宇菲 大数据 */
#include <iomanip>
#include <tchar.h>
#include <string.h>
#include <Windows.h>
#include "../include/cmd_console_tools.h"
#include "90-01-b2-pullze.h"
#include "../include/simple_menu.h"
#include <iostream>
#include <conio.h>
using namespace std;

int main() {
	char xuan = ' ', a = ' ', b = ' ', c = ' ', d = ' ';
	cct_setfontsize("宋体", 17, 8);
	cct_setconsoleborder(100, 30, 100, 30);
	const char menu2[][80] = {
		"---------------------------------------------------------",
		" A.内部数组，原样输出",
		" B.内部数组，生成提示行列并输出",
		" C.内部数组，游戏版",
		" --------------------------------------------------------",
		" D.n*n的框架(无分隔线)，原样输出",
		" E.n*n的框架(无分隔线)，含提示行列",
		" F.n*n的框架(无分隔线)，显示初始状态，鼠标移动可显示坐标",
		" G.cmd图形界面完整版(无分隔线)",
		" --------------------------------------------------------",
		" H.n*n的框架(有分隔线)，原样输出",
		" I.n*n的框架(有分隔线)，含提示行列",
		" J.n*n的框架(有分隔线)，显示初始状态，鼠标移动可显示坐标",
		" K.cmd图形界面完整版(有分隔线)",
		" --------------------------------------------------------",
		" Q.退出",
		"---------------------------------------------------------",
		""
	};
	const char* xuan2 = "ABCDEFGHIJKQabcdefghijkq";
	xuan = simple_menu(menu2, xuan2);
	if (xuan == 'q' || xuan == 'Q') {
		while (2) {
			system("cls");
			cct_gotoxy(1, 10);
			cout << "请按任意键继续...";
			d = _getch();
			system("cls");
			return 0;
		}
	}
	system("cls");
	if (xuan == 'I' || xuan == 'i') {
		solutions(xuan);
	}
	while (3) {
		if (xuan != 'I' && xuan != 'i') {
			cout << endl;
			cout << endl;
			cout << "无需实现" << endl;
			cout << endl;
			cout << endl;
		}
		cout << "本小题结束，请输入End继续...";
		cin >> a;
		if (a != 'E' && a != 'e') {
			cin.clear();
			cin.ignore('9999', '\n');
			cout << "输入错误，请重新输入" << endl;
			continue;
		}
		cin >> b;
		if (b != 'N' && b != 'n') {
			cin.clear();
			cin.ignore('9999', '\n');
			cout << "输入错误，请重新输入" << endl;
			continue;
		}
		cin >> c;
		if (c != 'D' && c != 'd') {
			cin.clear();
			cin.ignore('9999', '\n');
			cout << "输入错误，请重新输入" << endl;
			continue;
		}
		return main();


		return 0;
	}
}
