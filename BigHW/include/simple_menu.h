/*2353986 闫宇菲 大数据*/
#ifndef SIMPLE_MENU_H
#define SIMPLE_MENU_H
#include <iostream>
#include <string.h>
#include <Windows.h>
#include <tchar.h>
#include <iomanip>
#include<conio.h>
using namespace std;
//这是我的两个普通函数的声明
bool yan(char xuan, const char* choice);
char simple_menu(const char* menu, const char* choice);

//处理一维数组
template<typename T, int N>
char simple_menu(T(&menu)[N], const char* choice) {
	char xuan;
	while (true) {
		system("cls");
		for (int i = 0; i < N; i++) {
			if (menu[i] == nullptr) {
				break;
			}
			cout << menu[i] << endl;
		}
		cout << "[请选择:]";
		xuan = _getche();
		if (yan(xuan, choice)) {
			break;
		}
		else {
			continue;
		}
	}
	return xuan;
}
//处理二维数组
template<typename T, int N1, int N2>
char simple_menu(T(&menu)[N1][N2], const char* choice) {
	char sel;
	while (1) {
		system("cls");
		for (int i = 0; i < N1; i++) {
			if (strlen(menu[i]) == 0) {
				break;
			}
			cout << menu[i] << endl;
		}
		cout << "[请选择:]";
		sel = _getche();
		if (yan(sel, choice)) {
			break;
		}
		else {
			continue;
		}
	}
	return sel;
}

#endif