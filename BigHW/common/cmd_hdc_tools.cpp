/* 2353986 闫宇菲 大数据 */

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <Windows.h>
#include <vector>
#include <algorithm>
#include "../include/cmd_hdc_tools.h"
using namespace std;

#if !HDC_SERIES_BY_TEACHER	//未定义的情况下才打开条件编译

/* 允许添加需要的头文件 */

extern "C" WINBASEAPI HWND WINAPI GetConsoleWindow(); //VS中此处会有波浪线，不影响正常使用

/* 已定义的静态全局变量 */
static HWND hWnd = GetConsoleWindow();
static HDC hdc = NULL;
static const double PI = 3.14159;
static int _BgColor_, _FgColor_, _Width_, _High;
static int _Delay_ms;

/* 允许适度使用静态全局变量，但仅限static，即外部不可见 */

/* 此处允许添加自定义函数，但仅限static，即外部不可见 */

/* 下面给出了几个基本函数的完整实现，不要改动 */
/***************************************************************************
  函数名称：
  功    能：初始化
  输入参数：const int bgcolor：背景色
			const int fgcolor：前景色
			const int width  ：屏幕宽度（点阵）
			const int high   ：屏幕高度（点阵）
  返 回 值：
  说    明：
***************************************************************************/
void hdc_init(const int bgcolor, const int fgcolor, const int width, const int high)
{
	/* 先释放，防止不release而再次init（hdc_release可重入） */
	hdc_release();

	/* 窗口init后，用一个静态全局量记录，后续hdc_cls()会用到 */
	_BgColor_ = bgcolor;
	_FgColor_ = fgcolor;
	_Width_ = width;
	_High = high;

	hdc = GetDC(hWnd);

	cct_setcursor(CCT_CURSOR_INVISIBLE);
	cct_setcolor(bgcolor, fgcolor);
	cct_setfontsize("点阵字体", 16);
	cct_setconsoleborder(width / 8 + !!(width % 8), high / 16 + !!(high % 16)); //将点阵的宽度及高度转换为特定字体的行列数，!!的含义：如果不是8/16的倍数，行列多+1
	cct_cls();
}

/***************************************************************************
  函数名称：
  功    能：释放画图资源
  输入参数：
  返 回 值：
  说    明：可重入
***************************************************************************/
void hdc_release()
{
	if (hdc) {
		ReleaseDC(hWnd, hdc);
		hdc = NULL;
		cct_setcursor(CCT_CURSOR_VISIBLE_NORMAL);
	}
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void hdc_set_delay(int ms)
{
	if (ms > 0)
		_Delay_ms = ms;
	else
		_Delay_ms = 0;
}

/***************************************************************************
  函数名称：
  功    能：设置画笔颜色，传入RGB值
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void hdc_set_pencolor(const int RGB_value)
{
	SelectObject(hdc, GetStockObject(DC_PEN));
	SetDCPenColor(hdc, RGB_value);
}

/***************************************************************************
  函数名称：
  功    能：设置画笔颜色，传入RGB三色，值0-255
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void hdc_set_pencolor(const unsigned char red, const unsigned char green, const unsigned char blue)
{
	hdc_set_pencolor(RGB(red, green, blue));
}

/***************************************************************************
  函数名称：
  功    能：清除屏幕上现有的图形
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void hdc_cls()
{
	/* 发现一定要换一种颜色初始化才能清除像素点，找到更简便方法的同学可以通知我 */
	hdc_init(_BgColor_, (_FgColor_ + 1) % 16, _Width_, _High);

	hdc_init(_BgColor_, _FgColor_, _Width_, _High);

	/* 部分机器上运行demo时，会出现hdc_cls()后第一根线有缺线的情况，加延时即可
	   如果部分机器运行还有问题，调高此延时值 */
	Sleep(30);
}

/***************************************************************************
  函数名称：
  功    能：在(x,y)位置处用指定颜色画出一个像素点
  输入参数：const int x：x坐标，左上角为(0,0)
			const int y：y坐标，左上角为(0,0)
  返 回 值：
  说    明：颜色直接用当前设定，可以在调用处指定
***************************************************************************/
static inline void hdc_base_point(const int x, const int y)
{
	MoveToEx(hdc, x - 1, y - 1, NULL);
	LineTo(hdc, x, y);
	if (_Delay_ms > 0)
		Sleep(_Delay_ms);
}

/***************************************************************************
  函数名称：
  功    能：在(x1,y1)-(x2,y2)之间画出一个像素点的连线
  输入参数：const int x1：起点x坐标，左上角为(0,0)
			const int y1：起点y坐标，左上角为(0,0)
			const int x2：终点y坐标，左上角为(0,0)
			const int y2：终点y坐标，左上角为(0,0)
  返 回 值：
  说    明：颜色直接用当前设定
***************************************************************************/
static inline void hdc_base_line(const int x1, const int y1, const int x2, const int y2)
{
	MoveToEx(hdc, x1, y1, NULL);
	LineTo(hdc, x2, y2);
	if (_Delay_ms > 0)
		Sleep(_Delay_ms);
}

/***************************************************************************
  函数名称：
  功    能：在(x,y)位置处用指定颜色画一个指定粗细的点(用画实心圆来模拟)
  输入参数：const int x			：x坐标，左上角为(0,0)
			const int y			：y坐标，左上角为(0,0)
			const int thickness	：点的粗细，下限位1，上限不限(如过大会导致不完全填充)（有缺省值）
			const int RGB_value	：点的颜色（有缺省值）
  返 回 值：
  说    明：改进运行效率
***************************************************************************/
void hdc_point(const int x, const int y, const int thickness, const int RGB_value)
{
	int tn = thickness;
	if (tn < 1)
		tn = 1;		//处理下限
	/* 不卡点直径的上限，但是单上限超过一定大小是，画出的圆部分位置未实心 */

	const int tn_end = (tn <= 1) ? 1 : tn / 2;

	int angle, level;
	int old_x1 = INT_MAX, old_y1 = INT_MAX, x1, y1;
	int count = 0;

	if (RGB_value != INVALID_RGB)
		hdc_set_pencolor(RGB_value);

	/* 用画圆的方式模拟粗点 */
	for (level = 1; level <= tn_end; level++) {
		for (angle = 0; angle <= 360; angle++) {
			/* 注意，系统的坐标轴，0°在圆的最下方 */
			x1 = x + (int)(level * sin(angle * PI / 180));
			y1 = y - (int)(level * cos(angle * PI / 180));

			/* 当半径很小时，角度变化不会引起int型的x1/y1变化，因此加判断语句，避免重复画同一像素点 */
			if (x1 != old_x1 || y1 != old_y1) {
				old_x1 = x1;
				old_y1 = y1;
				hdc_base_point(x1, y1);
				++count;
			}
		}
	}
#if 0
	/* 放开此注释，可以看到一个粗点用了几个像素点组成 */
	cct_gotoxy(0, 41);
	printf("count=%d           ", count);
	getchar();
#endif
}

/* -------------------------------------------------------------------------
	给出下列函数的实现，函数名及参数表不准改动
	1、不需要调用系统的其他有关图形操作的函数
	2、下列函数的实现都基于hdc_base_point/hdc_base_line函数的组合
	3、想一想，是不是所有函数都需要给出独立的实现过程？应该先实现哪些函数？
	4、填充是实现中最复杂的部分
	5、系统的角度与函数参数中的角度含义相差180°
   ------------------------------------------------------------------------- */
   /**
   * 所需的辅助函数：角度转换、坐标旋转、线段的粗细、三角形填充、椭圆填充
   */
static inline void rotate_point(const int x, const int y, const int ox, const int oy, const int angle, int& nx, int& ny) {
	if (angle == 0) {
		nx = x;
		ny = y;
		return;
	}
	double rad = angle * PI / 180.0;
	double cos_r = cos(rad);
	double sin_r = sin(rad);
	nx = ox + (int)((x - ox) * cos_r - (y - oy) * sin_r);
	ny = oy + (int)((x - ox) * sin_r + (y - oy) * cos_r);
}
static void draw_thick_line(const int x1, const int y1, const int x2, const int y2, const int thickness, const int RGB_value) {
	int tn = thickness;
	if (tn < 1) tn = 1;

	if (RGB_value != INVALID_RGB) {
		hdc_set_pencolor(RGB_value);
	}

	for (int level = -tn / 2; level < -tn / 2 + tn; level++) {
		hdc_base_line(x1 + level, y1, x2 + level, y2);
	}
	for (int level = -tn / 2; level < -tn / 2 + tn; level++) {
		hdc_base_line(x1, y1 + level, x2, y2 + level);
	}
}
static void fill_triangle(int x1, int y1, int x2, int y2, int x3, int y3, const int RGB_value) {
	if (RGB_value != INVALID_RGB) {
		hdc_set_pencolor(RGB_value);
	}
	auto swap = [](int& a, int& b) { int t = a; a = b; b = t; };
	if (y1 > y2) { swap(x1, x2); swap(y1, y2); }
	if (y1 > y3) { swap(x1, x3); swap(y1, y3); }
	if (y2 > y3) { swap(x2, x3); swap(y2, y3); }

	auto get_slope = [](int x0, int y0, int x1, int y1) -> float {
		if (y1 == y0) return 0.0f;
		return (float)(x1 - x0) / (y1 - y0);
		};

	float slope1 = get_slope(x1, y1, x2, y2);
	float slope2 = get_slope(x1, y1, x3, y3);
	float slope3 = get_slope(x2, y2, x3, y3);
	if (y1 != y2) {
		for (int y = y1; y <= y2; y++) {
			int startX = (int)(x1 + (y - y1) * slope1);
			int endX = (int)(x1 + (y - y1) * slope2);
			hdc_base_line(startX, y, endX, y);
		}
	}
	if (y3 != y2) {
		for (int y = y2; y <= y3; y++) {
			int startX = (int)(x2 + (y - y2) * slope3);
			int endX = (int)(x1 + (y - y1) * slope2);
			hdc_base_line(startX, y, endX, y);
		}
	}
}
static void ellipse_point(const int cx, const int cy, const int a, const int b, const double angle, const int rotation, int& x, int& y) {
	double rad = angle * PI / 180.0;
	int x0 = (int)(a * cos(rad));
	int y0 = (int)(b * sin(rad));
	rotate_point(x0, y0, 0, 0, rotation, x, y);
	x += cx;
	y += cy;
}
static void fill_ellipse(const int cx, const int cy, const int a, const int b, const int rotation, const int RGB_value) {
	if (RGB_value != INVALID_RGB) {
		hdc_set_pencolor(RGB_value);
	}

	int y_min = cy - b;
	int y_max = cy + b;

	for (double y = (double)(y_min); y <= (double)(y_max); y=y+0.5) {
		double dy = y - cy;
		double dy_sq = dy * dy;
		double b_sq = b * b;
		double a_sq = a * a;
		double x_half = a * sqrt(1.0 - dy_sq / b_sq);
		if (x_half < 0) continue;

		int x_left = (int)(cx - x_half + 0.5);
		int x_right = (int)(cx + x_half + 0.5);

		int rx_left, ry_left;
		int rx_right, ry_right; 
		rotate_point(x_left, (int)(y), cx, cy, rotation, rx_left, ry_left);
		rotate_point(x_right, (int)(y), cx, cy, rotation, rx_right, ry_right);

		draw_thick_line(rx_left, ry_left, rx_right, ry_right, 3, RGB_value);
	}
}
static int zhuan(int angle) {
	angle %= 360;
	if (angle < 0) angle += 360;
	return angle;
}
static void hdc_convert_angle(int& angle_begin, int& angle_end, int cha, bool i)
{
	angle_begin = zhuan(angle_begin);
	angle_end = zhuan(angle_end);

	angle_begin += cha;
	angle_end += cha;

	if (i) {
		angle_begin %= 360;
		angle_end %= 360;
		if (angle_end <= angle_begin) {
			angle_end += 360;
		}
		if (angle_end - angle_begin > 360) {
			angle_end = angle_begin + 360;
		}
	}
	else {
		while (angle_end >= angle_begin)
			angle_end -= 360;
	}
}
   /***************************************************************************
	 函数名称：
	 功    能：画线段
	 输入参数：const int x1		：起点的x
			   const int y1		：起点的y
			   const int x2		：终点的x
			   const int y2		：终点的y
			   const int thickness	：线段的粗细（有缺省值）
			   const int RGB_value	：线段的颜色（有缺省值）
	 返 回 值：
	 说    明：本函数可以用基于hdc_point的组合（速度慢）
					 也可以用hdc_base_point/hdc_base_line的组合（速度快）
   ***************************************************************************/
void hdc_line(const int x1, const int y1, const int x2, const int y2, const int thickness, const int RGB_value)
{
	if (RGB_value != INVALID_RGB) {
		hdc_set_pencolor(RGB_value);
	}
	draw_thick_line(x1, y1, x2, y2, thickness, RGB_value);
	if (_Delay_ms > 0)
		Sleep(_Delay_ms);
}

/***************************************************************************
  函数名称：
  功    能：给出三点的坐标，画一个三角形
  输入参数：const int x1		：第1个点的x
			const int y1		：第1个点的y
			const int x2		：第2个点的x
			const int y2		：第2个点的y
			const int x3		：第3个点的x
			const int y3		：第3个点的y
			bool filled			：是否需要填充（有缺省值）
			const int thickness	：边的粗细（有缺省值）
			const int RGB_value	：颜色（有缺省值）
  返 回 值：
  说    明：不判断三点是否共线，如果共线，划出一条直线即可
***************************************************************************/
void hdc_triangle(const int x1, const int y1, const int x2, const int y2, const int x3, const int y3, bool filled, const int thickness, const int RGB_value) {
	if (RGB_value != INVALID_RGB) {
		hdc_set_pencolor(RGB_value);
	}
	draw_thick_line(x1, y1, x2, y2, thickness, RGB_value);
	draw_thick_line(x2, y2, x3, y3, thickness, RGB_value);
	draw_thick_line(x3, y3, x1, y1, thickness, RGB_value);

	if (filled) {
		fill_triangle(x1, y1, x2, y2, x3, y3, RGB_value);
	}
}

/***************************************************************************
  函数名称：
  功    能：给出左上角坐标及宽度、高度，画出一个长方形
  输入参数：const int left_up_x			：左上角x
			const int left_up_y			：左上角y
			const int width				：宽度
			const int high				：高度
			const int rotation_angles	：以左上角为支点，与x轴的旋转倾角（向下转为正）
			bool filled					：是否需要填充（有缺省值）
			const int thickness			：边的粗细（有缺省值）
			const int RGB_value			：颜色（有缺省值）
  返 回 值：
  说    明：
***************************************************************************/
void hdc_rectangle(const int left_up_x, const int left_up_y, const int width, const int high, const int rotation_angles, const bool filled, const int thickness, const int RGB_value)
{
	if (RGB_value != INVALID_RGB) {
		hdc_set_pencolor(RGB_value);
	}
	int x1 = left_up_x, y1 = left_up_y;
	int x2 = left_up_x + width, y2 = left_up_y;
	int x3 = left_up_x + width, y3 = left_up_y + high;
	int x4 = left_up_x, y4 = left_up_y + high;
	int rx1 = 0, ry1 = 0, rx2 = 0, ry2 = 0, rx3 = 0, ry3 = 0, rx4 = 0, ry4 = 0;
	rotate_point(x1, y1, left_up_x, left_up_y, rotation_angles, rx1, ry1);
	rotate_point(x2, y2, left_up_x, left_up_y, rotation_angles, rx2, ry2);
	rotate_point(x3, y3, left_up_x, left_up_y, rotation_angles, rx3, ry3);
	rotate_point(x4, y4, left_up_x, left_up_y, rotation_angles, rx4, ry4);
	draw_thick_line(rx1, ry1, rx2, ry2, thickness, RGB_value);
	draw_thick_line(rx2, ry2, rx3, ry3, thickness, RGB_value);
	draw_thick_line(rx3, ry3, rx4, ry4, thickness, RGB_value);
	draw_thick_line(rx4, ry4, rx1, ry1, thickness, RGB_value);

	if (filled) {
		fill_triangle(rx1, ry1, rx2, ry2, rx3, ry3, RGB_value);
		draw_thick_line(rx1, ry1, rx3, ry3, thickness, RGB_value);
		fill_triangle(rx1, ry1, rx3, ry3, rx4, ry4, RGB_value);
	}

	if (_Delay_ms > 0)
		Sleep(_Delay_ms);
}

/***************************************************************************
  函数名称：
  功    能：给出左上角坐标及边长，画出一个正方形
  输入参数：const int left_up_x			：左上角x
			const int left_up_y			：左上角y
			const int length			：边长
			const int rotation_angles	：以左上角为支点，与x轴的旋转倾角（向下转为正）（有缺省值）
			const bool filled			：是否需要填充（有缺省值）
			const int thickness			：边的粗细（有缺省值）
			const int RGB_value			：颜色（有缺省值）
  输入参数：
  返 回 值：
  说    明：
***************************************************************************/
void hdc_square(const int left_up_x, const int left_up_y, const int length, const int rotation_angles, const bool filled, const int thickness, const int RGB_value)
{
	hdc_rectangle(left_up_x, left_up_y, length, length, rotation_angles, filled, thickness, RGB_value);
}

/***************************************************************************
  函数名称：
  功    能：按照给出的参数画一段圆弧
  输入参数：const int point_x		：圆心的x
			const int point_y		：圆心的y
			const int radius		：半径
			const int angle_begin	：起始角度（以圆的最上方为0°，顺时针为正，注意：与系统坐标差了180°!!!）（有缺省值）
			const int angle_end		：结束角度（同上）（有缺省值）
			const int thickness		：粗细（有缺省值）
			const int RGB_value		：颜色（有缺省值）
  返 回 值：
  说    明：
***************************************************************************/
void hdc_arc(const int point_x, const int point_y, const int radius, const int angle_begin, const int angle_end, const int thickness, const int RGB_value)
{
	if (RGB_value != INVALID_RGB)
		hdc_set_pencolor(RGB_value);
	int angle1 = angle_begin, angle2 = angle_end;
	int x=0, y=0, x1=0, y1=0;
	hdc_convert_angle(angle1, angle2, 180, true);
	
	x = point_x - (int)(radius * sin(angle1 * PI / 180));
	y = point_y + (int)(radius * cos(angle1 * PI / 180));
	hdc_point(x, y, thickness, RGB_value);
	for (int angle = angle1; angle <= angle2; angle++) {
		x1 = x;
		y1 = y;
		x = point_x - (int)(radius * sin(angle * PI / 180));
		y = point_y + (int)(radius * cos(angle * PI / 180));

		hdc_line(x1, y1, x, y, thickness, RGB_value);
	}
	if (_Delay_ms > 0)
		Sleep(_Delay_ms);
}
/***************************************************************************
  函数名称：
  功    能：按照给出的参数画一个扇形
  输入参数：const int point_x		：圆心的x
			const int point_y		：圆心的y
			const int radius		：半径
			const int angle_begin	：起始角度（以圆的最上方为0°，顺时针为正，注意：与系统坐标差了180°!!!）（有缺省值）
			const int angle_end		：结束角度（同上）（有缺省值）
			const bool filled		：是否需要填充（有缺省值）
			const int thickness		：粗细（有缺省值）
			const int RGB_value		：颜色（有缺省值）
  输入参数：
  返 回 值：
  说    明：当起始/结束角度差值为360的倍数时，不画两条边
***************************************************************************/
void hdc_sector(const int point_x, const int point_y, const int radius, const int angle_begin, const int angle_end, const bool filled, const int thickness, const int RGB_value)
{
	int angle1 = angle_begin, angle2 = angle_end;
	int x1, y1, x2, y2;
	hdc_convert_angle(angle1, angle2, 180, true);
	if (RGB_value != INVALID_RGB)
		hdc_set_pencolor(RGB_value);
	x1 = point_x - (int)(radius * sin(angle1 * PI / 180));
	y1 = point_y + (int)(radius * cos(angle1 * PI / 180));
	x2 = point_x - (int)(radius * sin(angle2 * PI / 180));
	y2 = point_y + (int)(radius * cos(angle2 * PI / 180));
	if (fabs(angle_end-angle_begin)>=360.0||angle_end==angle_begin) {
		cout<<"";
	}
	else {
		draw_thick_line(point_x, point_y, x1, y1, thickness, RGB_value);
		draw_thick_line(point_x, point_y, x2, y2, thickness, RGB_value);
	}
	hdc_arc(point_x, point_y, radius, angle_begin, angle_end, thickness, RGB_value);
	if (filled) {
		vector<int> vertices_x;
		vector<int> vertices_y;
		vertices_x.push_back(point_x);
		vertices_y.push_back(point_y);
		vertices_x.push_back(x1);
		vertices_y.push_back(y1);
		vertices_x.push_back(x2);
		vertices_y.push_back(y2);

		const int arc_segments = 100;
		for (int i = 0; i <= arc_segments; ++i) {
			double angle = angle1 + (angle2 - angle1) * i / static_cast<double>(arc_segments);
			int x = point_x - (int)(radius * sin(angle * PI / 180));
			int y = point_y + (int)(radius * cos(angle * PI / 180));
			vertices_x.push_back(x);
			vertices_y.push_back(y);
		}

		int y_min = *min_element(vertices_y.begin(), vertices_y.end());
		int y_max = *max_element(vertices_y.begin(), vertices_y.end());

		struct Edge {
			int x1, y1, x2, y2;
		};
		vector<Edge> edges;
		edges.push_back({ point_x, point_y, x1, y1 });
		edges.push_back({ point_x, point_y, x2, y2 });
		for (int i = 0; i < arc_segments; ++i) {
			int idx1 = 3 + i;
			int idx2 = 3 + i + 1;
			edges.push_back({ vertices_x[idx1], vertices_y[idx1], vertices_x[idx2], vertices_y[idx2] });
		}

		for (int y = y_min; y <= y_max; ++y) {
			vector<int> intersections;
			for (const auto& edge : edges) {
				if ((edge.y1 <= y && edge.y2 > y) || (edge.y2 <= y && edge.y1 > y)) {
					int x = edge.x1 + (int)((static_cast<float>(edge.x2 - edge.x1) * (y - edge.y1)) / (edge.y2 - edge.y1));
					intersections.push_back(x);
				}
			}
			sort(intersections.begin(), intersections.end());
			for (size_t i = 0; i + 1 < intersections.size(); i += 2) {
				hdc_base_line(intersections[i], y, intersections[i + 1], y);
			}
		}
	}
	if (_Delay_ms > 0)
		Sleep(_Delay_ms);
}

/***************************************************************************
  函数名称：
  功    能：按照给出的参数画一个圆
  输入参数：const int point_x		：圆心的x
			const int point_y		：圆心的y
			const int radius		：半径
			const bool filled		：是否需要填充（有缺省值）
			const int thickness		：粗细（有缺省值）
			const int RGB_value		：颜色（有缺省值）
  返 回 值：
  说    明：
***************************************************************************/
void hdc_circle(const int point_x, const int point_y, const int radius, const bool filled, const int thickness, const int RGB_value)
{
	hdc_sector(point_x, point_y, radius, 0, 360, filled, thickness, RGB_value);
}

/***************************************************************************
  函数名称：
  功    能：按照给出的参数画一个椭圆
  输入参数：const int point_x			：圆心的x
			const int point_y			：圆心的y
			const int radius_a			：平行于X轴的半径
			const int radius_b			：平行于Y轴的半径
			const int rotation_angles	：以圆心为支点，与x轴的旋转倾角（向下转为正）（有缺省值）
			const bool filled			：是否需要填充（有缺省值）
			const int thickness			：粗细（有缺省值）
			const int RGB_value			：颜色（有缺省值）
  返 回 值：
  说    明：
***************************************************************************/
void hdc_ellipse(const int point_x, const int point_y, const int radius_a, const int radius_b, const int rotation_angles, const bool filled, const int thickness, const int RGB_value)
{
	if (RGB_value != INVALID_RGB) {
		hdc_set_pencolor(RGB_value);
	}
	if (!filled) {
		int x_prev = 0, y_prev = 0;
		int x_curr = 0, y_curr = 0;
		for (int angle = 0; angle <= 360; angle++) {
			ellipse_point(point_x, point_y, radius_a, radius_b, angle, rotation_angles, x_curr, y_curr);

			if (angle > 0) {
				draw_thick_line(x_prev, y_prev, x_curr, y_curr, thickness, RGB_value);
			}

			x_prev = x_curr;
			y_prev = y_curr;
		}
	}
	if (filled) {
		fill_ellipse(point_x, point_y, radius_a, radius_b, rotation_angles, RGB_value);
	}
	if (_Delay_ms > 0)
		Sleep(_Delay_ms);
}

#endif !HDC_SERIES_BY_TEACHER