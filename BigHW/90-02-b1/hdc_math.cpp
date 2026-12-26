/*2353986 闫宇菲 大数据*/
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <Windows.h>
#include <stdio.h>  
#include <stdlib.h>  
#include <conio.h>  
#include <math.h>
#include <time.h>
#include "../include/cmd_hdc_tools.h"
using namespace std;

//参考点坐标
const int point_x = 400;//圆锥底面中心 x 坐标
const int point_y = 500;//圆锥底面中心 y 坐标
const int base_radius = 150;//圆锥底面初始半径
const int base_height = 310;//圆锥初始高度
const int duan = 40;//底面圆周的分段数，太小的话像棱锥
const double angle_step = 0.1;//角度调节步长
const int ceng = 8;//圆锥面的分层

#define ANGLE_RESTRICT 1 //转角限制

/*
	数学曲线名称：直纹面 - 圆锥面.
	操作方式：按w，拉伸；按s，压缩；按a，扩张；按d，收缩；按q，顺时针转；按e，逆时针转；按c，退出（若将转角限制改为0，即可放开，体验长按动画）.
 */

void hdc_draw_Mathematical_curve_2353986() {
	hdc_cls();
	//动态调节参数
	double current_radius = base_radius;
	double current_height = base_height;
	double my_angle = 0.0;
	char ch;

	while (1) {
		hdc_cls();
		cct_showstr(2, 1, "<可调节的圆锥面>", 7, 0);
		cct_showstr(2, 2, "[按w增高，按s降低，按a扩径，按d缩径，按q顺转，按e逆转，按c退出]", 7, 0);
		cct_showstr(2, 3, "当前状态：半径 = ", 7, 0);
		cout << current_radius;
		cct_showstr(2, 4, "          高度 = ", 7, 0);
		cout << current_height;
		cct_showstr(2, 5, "          旋转 = ", 7, 0);
		cout << my_angle * 180 / 3.141592653;
		cout << "°   ";

		int apex_x = point_x + (int)(current_height * sin(my_angle) * 0.3);
		int apex_y = point_y - (int)(current_height * cos(my_angle));
		int x = 0, y = 0;
		//画底面
		for (int i = 0; i <= duan; i++) {
			double angle1 = 2 * 3.141592653 * i / duan;
			double current_x = current_radius;
			double current_y = current_radius * 0.7;
			int base_x = point_x + (int)(current_x * cos(angle1 + my_angle));
			int base_y = point_y + (int)(current_y * sin(angle1 + my_angle));

			if (i > 0) {
				hdc_line(x, y, base_x, base_y, 2);
			}
			hdc_line(apex_x, apex_y, base_x, base_y, 1);

			x = base_x;
			y = base_y;
		}
		//面上的分层圆
		for (int i = 0; i < ceng; i++) {
			double cratio = (double)i / ceng;
			double cradius = current_radius * (1 - cratio);
			double cheight = current_height * cratio;
			double cradius_x = cradius;
			double cradius_y = cradius * 0.7;
			int cx = point_x + (int)(cheight * sin(my_angle) * 0.3);
			int cy = point_y - (int)(cheight * cos(my_angle));

			int prev_x = 0, prev_y = 0;

			for (int j = 0; j <= duan; j++) {
				double angle1 = 2 * 3.141592653 * j / duan;
				int cx1 = cx + (int)(cradius_x * cos(angle1 + my_angle));
				int cy1 = cy + (int)(cradius_y * sin(angle1 + my_angle));

				if (j > 0) {
					hdc_line(prev_x, prev_y, cx1, cy1, 1,RGB(120,120,120));
				}
				prev_x = cx1;
				prev_y = cy1;
			}
		}
		//画中轴线
		hdc_line(point_x, point_y, apex_x, apex_y, 2,RGB(0,0,0));

		//交互
		int loop = 1;
		while (loop) {
			ch = _getch();
			switch (ch) {
			case'w':
				if (current_height < 350) {
					current_height += 10;
				}
				loop = 0;
				break;

			case's':
				if (current_height > 250) {
					current_height -= 10;
				}
				loop = 0;
				break;


			case'a':
				if (current_radius < 250) {
					current_radius += 5;
				}
				loop = 0;
				break;

			case'd':
				if (current_radius > 30) {
					current_radius -= 5;
				}
				loop = 0;
				break;

			case'q':
#if ANGLE_RESTRICT
				if (my_angle < 1.5708)
#endif
					my_angle += angle_step;
				loop = 0;
				break;

			case'e':
#if ANGLE_RESTRICT
				if (my_angle > -1.5708)
#endif
					my_angle -= angle_step;
				loop = 0;
				break;

			case'c':
				return;
			default:
				continue;
				break;
			}
		}
	}
}