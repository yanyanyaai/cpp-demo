/* 大数据 2363986 闫宇菲 */
#include <iostream>
#include <string.h>
#include <Windows.h>
#include <tchar.h>
#include <iomanip>
#include <cstdio>
#include<conio.h>
#include "90-01-b1-hanoi.h"
#include "../include/cmd_console_tools.h"
#include "90-01-b1-hanoi_const_value.h"
#include "../include/cmd_hdc_tools.h"
using namespace std;

/* ----------------------------------------------------------------------------------

     本文件功能：
    1、存放被 hanoi_main.cpp 中根据菜单返回值调用的各菜单项对应的执行函数

     本文件要求：
    1、不允许定义外部全局变量（const及#define不在限制范围内）
    2、允许定义静态全局变量（具体需要的数量不要超过文档显示，全局变量的使用准则是：少用、慎用、能不用尽量不用）
    3、静态局部变量的数量不限制，但使用准则也是：少用、慎用、能不用尽量不用
    4、按需加入系统头文件、自定义头文件、命名空间等

   ----------------------------------------------------------------------------------- */

   // 定义常量
#define MAX_DISKS       10
#define BASE_LINE       15  // 基准线位置，替换原来的G变量

// 静态全局变量
static int bushu = 0;        // 步数计数
static int Speed = 0;        // 移动速度
static int top_A = -1;       // A柱栈顶指针
static int top_B = -1;       // B柱栈顶指针
static int top_C = -1;       // C柱栈顶指针
static int A[MAX_DISKS] = { 0 };  // A柱上的盘子
static int B[MAX_DISKS] = { 0 };  // B柱上的盘子
static int C[MAX_DISKS] = { 0 };  // C柱上的盘子

/***************************************************************************
  函数名称：shuru
  功    能：获取用户输入的汉诺塔参数
  输入参数：x-操作类型, n-盘子数量, src-源柱子, dst-目标柱子, tmp-中间柱子
  返 回 值：无
  说    明：处理输入验证，确保输入有效
***************************************************************************/
static void shuru(int x, int& n, char& src, char& dst, char& tmp, int& sp)
{
    // 获取并验证盘子数量
    while (true) {
        cout << endl;
        cout << endl;
        cout << endl;
        cout << "请输入汉诺塔的层数(1-" << MAX_DISKS << ")" << endl;
        cin >> n;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(9999, '\n');
            cout << "输入错误，请输入数字！" << endl;
            continue;
        }
        if (n < 1 || n > MAX_DISKS) {
            cin.clear();
            cin.ignore(9999, '\n');
            cout << "请输入" << 1 << "到" << MAX_DISKS << "之间的数字！" << endl;
            continue;
        }
        break;
    }
    cin.clear();
    cin.ignore(9999, '\n');

    // 获取并验证起始柱
    while (true) {
        cout << "请输入起始柱(A-C)" << endl;
        cin >> src;
        src = toupper(src);  // 转换为大写
        if (cin.fail() || (src != 'A' && src != 'B' && src != 'C')) {
            cin.clear();
            cin.ignore(9999, '\n');
            cout << "输入错误，请输入A、B或C！" << endl;
            continue;
        }
        break;
    }
    cin.clear();
    cin.ignore(9999, '\n');

    // 获取并验证目标柱
    while (true) {
        cout << "请输入目标柱(A-C)" << endl;
        cin >> dst;
        dst = toupper(dst);  // 转换为大写
        if (cin.fail() || (dst != 'A' && dst != 'B' && dst != 'C')) {
            cin.clear();
            cin.ignore(9999, '\n');
            cout << "输入错误，请输入A、B或C！" << endl;
            continue;
        }
        if (dst == src) {
            cout << "目标柱(" << dst << ")不能与起始柱(" << src << ")相同，请重新输入！" << endl;
            continue;
        }
        break;
    }
    cin.clear();
    cin.ignore(9999, '\n');

    // 确定中间柱
    if (x != 9) {
        if ((src == 'A' && dst == 'B') || (src == 'B' && dst == 'A')) {
            tmp = 'C';
        }
        else if ((src == 'A' && dst == 'C') || (src == 'C' && dst == 'A')) {
            tmp = 'B';
        }
        else if ((src == 'B' && dst == 'C') || (src == 'C' && dst == 'B')) {
            tmp = 'A';
        }

        // 初始化柱子上的盘子
        if (src == 'A') {
            top_A = n - 1;
            for (int i = 0; i < n; i++) {
                A[i] = n - i;
            }
        }
        else if (src == 'B') {
            top_B = n - 1;
            for (int i = 0; i < n; i++) {
                B[i] = n - i;
            }
        }
        else if (src == 'C') {
            top_C = n - 1;
            for (int i = 0; i < n; i++) {
                C[i] = n - i;
            }
        }
    }
    // 获取并验证移动速度
    if (x == 4 || x == 8) {
        while (true) {
            cout << "请输入移动速度(0-5:0-按回车单步演示 1-5:延时对应为200ms/100ms/50ms/20ms/0ms)" << endl;
            cin >> Speed;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(9999, '\n');
                cout << "输入错误，请输入数字！" << endl;
                continue;
            }
            if (Speed < 0 || Speed > 5) {
                cin.clear();
                cin.ignore(9999, '\n');
                cout << "请输入0到5之间的数字！" << endl;
                continue;
            }

            // 转换速度为毫秒数
            switch (Speed) {
            case 0: Speed = -1; break;  // 单步演示
            case 1: Speed = 200; break;
            case 2: Speed = 100; break;
            case 3: Speed = 50; break;
            case 4: Speed = 20; break;
            case 5: Speed = 1; break;
            }
            break;
        }
        cin.clear();
        cin.ignore(9999, '\n');
    }
    int s = 1;
    if (x == 7) {
        while (1) {
            cout << "请输入移动速度（0-1：0-按回车单步演示 1：延时1ms）";
            cin >> s;
            if (s != 0 && s != 1) {
                continue;
            }
            else {
                break;
            }
        }
        sp = s;
    }
}

static void zhuzi() {
    hdc_init(0, 7, 1500,1000);
    hdc_cls();

    // 绘制柱子底座
    for (int i = 0; i < 3; i++) {
        int x = HDC_Start_X + i * (HDC_Underpan_Distance + 23 * HDC_Base_Width);
        hdc_rectangle(x, HDC_Start_Y, 23 * HDC_Base_Width, HDC_Base_High,0,1,1, HDC_COLOR[11]);
        Sleep(HDC_Init_Delay);
    }
    // 绘制柱子
    for (int i = 0; i < 3; i++) {
        int x = HDC_Start_X + 11 * HDC_Base_Width + i * (HDC_Underpan_Distance + 23 * HDC_Base_Width);
        hdc_rectangle(x, HDC_Start_Y - 12 * HDC_Base_High, HDC_Base_Width, 12 * HDC_Base_High,0,1,1, HDC_COLOR[11]);
        Sleep(HDC_Init_Delay);
    }
}
/***************************************************************************
  函数名称：panzi
  功    能：绘制初始盘子
  输入参数：n-盘子数量, src-源柱子
  返 回 值：无
  说    明：在源柱子上绘制指定数量的盘子
***************************************************************************/
static void panzi(const int n, char src) {
    src = src - 'A';
    int length = HDC_Underpan_Distance + 23 * HDC_Base_Width;
    int base_pos = 0;
    // 确定盘子的基准位置
    base_pos = HDC_Start_X + src * length;
    for (int i = 0; i < n; i++) {
        int pw = HDC_Base_Width * (2 * (n - i) + 1);
        int x = base_pos - pw / 2 + HDC_Base_Width * 23 / 2;
        if (i == 0) {
            hdc_rectangle(x, HDC_Start_Y - HDC_Base_High * (i + 1) - 1, pw, HDC_Base_High, 0, 1, 1, HDC_COLOR[n - i]);
        }
        else {
            hdc_rectangle(x, HDC_Start_Y - HDC_Base_High * (i + 1) - 1, pw, HDC_Base_High - 1, 0, 1, 1, HDC_COLOR[n - i]);
        }
        Sleep(HDC_Init_Delay);
    }
}
void shuchu(char src, char dst, int n) {
    cct_setcolor(0, 7);
    cout << "从 " << src << " 移动到 " << dst << " ,共 " << n << " 层" << endl;
}
/*
* 盘子移动（上移，左右移动，下移）
*/
void move(char src, char dst, int sp) {
    int num = 0, y1 = 0, y2 = 0;
    int left = 0;
    if (dst == 'A') {
        num = A[top_A - 1];
    }
    else if (dst == 'B') {
        num = B[top_B - 1];
    }
    else {
        num = C[top_C - 1];
    }
    int width = (2 * num + 3) * HDC_Base_Width;

    int d = HDC_Underpan_Distance + 23 * HDC_Base_Width;
    int x1 = HDC_Start_X + (src - 'A') * d - width / 2 + HDC_Base_Width * 23 / 2;
    if (src == 'A') {
        y1 = HDC_Start_Y - ((top_A + 1) * HDC_Base_High);
    }
    else if (src == 'B') {
        y1 = HDC_Start_Y - ((top_B + 1) * HDC_Base_High);
    }
    else {
        y1 = HDC_Start_Y - ((top_C + 1) * HDC_Base_High);
    }

    int x2 = HDC_Start_X + (dst - 'A') * d - width / 2 + HDC_Base_Width * 23 / 2;
    if (x1 > x2) {
        left = -1;
    }
    else {
        left = 1;
    }
    if (dst == 'A') {
        y2 = HDC_Start_Y - ((top_A + 2) * HDC_Base_High);
    }
    else if (dst == 'B') {
        y2 = HDC_Start_Y - ((top_B + 2) * HDC_Base_High);
    }
    else {
        y2 = HDC_Start_Y - ((top_C + 2) * HDC_Base_High);
    }
    int pan = HDC_COLOR[num + 1];
    int back = HDC_COLOR[0];
    int zhu = HDC_COLOR[MAX_LAYER + 1];
    if (sp == 0) {
        while (_getch() == '\r') {
            break;
        }
    }
    for (int i = y1; i > HDC_Top_Y; i = i - HDC_Step_Y) {
        hdc_rectangle(x1, i + HDC_Base_High - HDC_Step_Y-1, width, HDC_Step_Y-1,0,1,1, back);
        if (i + HDC_Base_High - HDC_Step_Y >= HDC_Start_Y - 12 * HDC_Base_High) {
            hdc_rectangle(x1 + width / 2 - HDC_Base_Width / 2-1, i + HDC_Base_High - HDC_Step_Y, HDC_Base_Width, HDC_Step_Y-1,0,1,1, zhu);
        }
        hdc_rectangle(x1, i - HDC_Step_Y-1, width, HDC_Step_Y,0,1,1, pan);
        if (sp == 1) {
            Sleep(1);
        }
        else if (sp == 0) {
            cin.get();
            cct_gotoxy(Status_Line_X, Status_Line_Y / 2 + 1);
        }
    }
    if (left == 1) {
        for (int i = x1; i <= x2; i = i + HDC_Step_X * left) {
            hdc_rectangle(i, HDC_Top_Y-1, width, HDC_Base_High,0,1,1, back);
            hdc_rectangle(i + HDC_Step_X * left, HDC_Top_Y-1, width, HDC_Base_High,0,1,1, pan);
            if (sp == 1) {
                Sleep(1);
            }
            else if (sp == 0) {
                cin.get();
                cct_gotoxy(Status_Line_X, Status_Line_Y / 2 + 1);
            }
        }
    }
    else {
        for (int i = x1; i >= x2; i = i + HDC_Step_X * left) {
            hdc_rectangle(i, HDC_Top_Y-1, width, HDC_Base_High,0,1,1, back);
            hdc_rectangle(i + HDC_Step_X * left, HDC_Top_Y-1, width, HDC_Base_High,0,1,1, pan);
            if (sp == 1) {
                Sleep(1);
            }
            else if (sp == 0) {
                cin.get();
                cct_gotoxy(Status_Line_X, Status_Line_Y / 2 + 1);
            }
        }
    }
    for (int i = HDC_Top_Y; i < y2; i = i + HDC_Step_Y) {
        hdc_rectangle(x2-1, i-1, width + 5, HDC_Step_Y,0,1,1, back);
        if (i + HDC_Step_Y > HDC_Start_Y - 12 * HDC_Base_High) {
            hdc_rectangle(x2 + width / 2 - HDC_Base_Width / 2, i-1, HDC_Base_Width, HDC_Step_Y,0,1,1, zhu);
        }
        hdc_rectangle(x2, i + HDC_Step_Y-1, width - 1, HDC_Base_High,0,1,1, pan);
        if (sp == 1) {
            Sleep(1);
        }
        else if (sp == 0) {
            cin.get();
            cct_gotoxy(Status_Line_X, Status_Line_Y / 2 + 1);
        }
    }
    cct_setcolor(0,7);
}
static void bushuchushi(void)
{
    bushu = 0;
    top_A = top_B = top_C = -1;
    memset(A, 0, sizeof(A));
    memset(B, 0, sizeof(B));
    memset(C, 0, sizeof(C));
}
void hanoi_multiple_solutions(int xuanxiang) {
    bushuchushi();
    int sp = 0;
    int n = 0;
    char src = 'A', tmp = 'B', dst = 'C';
    switch (xuanxiang) {
    case 1:
        shuru(1, n, src, dst, tmp, sp);
        cct_cls();
        cout << endl;
        cout << "不需实现" << endl;
        cout << endl << "按回车键继续";
        while (_getch() == '\r') {
            break;
        }
        break;
    case 2:
        shuru(2, n, src, dst, tmp, sp);
        cct_cls();
        cout << endl;
        cout << "不需实现" << endl;
        cout << endl << "按回车键继续";
        while (_getch() == '\r') {
            break;
        }
        break;
    case 3:
        shuru(3, n, src, dst, tmp, sp);
        cct_cls();
        cout << endl;
        cout << "不需实现" << endl;
        cout << endl << "按回车键继续";
        while (_getch() == '\r') {
            break;
        }
        break;
    case 4:
        shuru(4, n, src, dst, tmp, sp);
        cct_cls();
        cout << endl;
        cout << "不需实现" << endl;
        cout << endl << "按回车键继续";
        while (_getch() == '\r') {
            break;
        }
        break;
    case 5:
        shuru(5, n, src, dst, tmp, sp);
        cct_cls();
        cout << endl;
        cout << "不需实现" << endl;
        cout << endl << "按回车键继续";
        while (_getch() == '\r') {
            break;
        }
        break;
    case 6:
        shuru(1, n, src, dst, tmp, sp);
        cct_cls();
        cout << endl;
        cout << "不需实现" << endl;
        cout << endl << "按回车键继续";
        while (_getch() == '\r') {
            break;
        }
        break;
    case 7:
        shuru(7, n, src, dst, tmp, sp);
        cct_cls();
        cct_gotoxy(Status_Line_X, Status_Line_Y / 2);
        zhuzi();
        shuchu(src, dst, n);
        panzi(n, src);
        move(src, dst, sp); 
        cout << endl << "按回车键继续";
        while (_getch() == '\r') {
            break;
        }
        break;
    case 8:
        shuru(8, n, src, dst, tmp, sp);
        cct_cls();
        cout << endl;
        cout << "不需实现" << endl;
        cout << endl << "按回车键继续";
        while (_getch() == '\r') {
            break;
        }
        break;
    case 9:
        shuru(9, n, src, dst, tmp, sp);
        cct_cls();
        cout << endl;
        cout << "不需实现" << endl;
        cout << endl << "按回车键继续";
        while (_getch() == '\r') {
            break;
        }
        break;
    }
}