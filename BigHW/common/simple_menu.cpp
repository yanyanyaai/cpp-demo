/* 大数据 2353986 闫宇菲 */
#include <iostream>
#include <string.h>
#include <Windows.h>
#include <tchar.h>
#include <iomanip>
#include<conio.h>
#include "../include/simple_menu.h"
using namespace std;
/* ----------------------------------------------------------------------------------

	 本文件功能：
	1、放被 hanoi_main.cpp 调用的菜单函数，要求显示各菜单项，读入正确的选项后返回

	 本文件要求：
	1、不允许定义外部全局变量（const及#define不在限制范围内）
	2、不允许定义静态全局变量（全局变量的使用准则是：少用、慎用、能不用尽量不用）
	3、静态局部变量的数量不限制，但使用准则也是：少用、慎用、能不用尽量不用
	4、按需加入系统头文件、自定义头文件、命名空间等

   ----------------------------------------------------------------------------------- */


   /***************************************************************************
	 函数名称：
	 功    能：
	 输入参数：
	 返 回 值：
	 说    明：
   ***************************************************************************/
bool yan(char xuan, const char* choice) {
	for (int i = 0; choice[i] != '\0'; i++) {
		if (xuan == choice[i]) {
			return true;
		}
	}
	return false;
}
//处理其他两种情况使用了模板函数，所以放到了simple_menu.h文件中
//处理一维字符指针数组
char simple_menu(const char* menu, const char* choice) {
	char xuan;
	while (1) {
		system("cls");
		cout << menu << endl;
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