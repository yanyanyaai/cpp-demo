/* 2353986 闫宇菲 大数据 */
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include "../include/class_aat.h"
//如有必要，可以加入其它头文件
using namespace std;

#if !ENABLE_LIB_COMMON_TOOLS //不使用lib才有效

/* ---------------------------------------------------------------
	 允许加入其它需要static函数（内部工具用）
   ---------------------------------------------------------------- */
static bool panip(const char* ip) {
	if (ip == NULL || strlen(ip) > 16)
		return false;
	int duan = 0, duanzhi = 0, count = 0;
	for (int i = 0; ip[i] != '\0'; i++) {
		if (ip[i] == '.') {
			if (duan >= 4 || count == 0) {
				return false;
			}
			duan++;
			duanzhi = 0;
			count = 0;
		}
		else if (ip[i] >= '0' && ip[i] <= '9') {
			duanzhi = duanzhi * 10 + (ip[i] - '0');
			count++;
			if (duanzhi > 255 || count > 3) {
				return false;
			}
		}
		else {
			return false;
		}
	}
	if (duan == 3 && count > 0) {
		return true;
	}
	return false;
}
static unsigned int outip(const char* ip) {
	unsigned int ip2 = 0;
	int duanzhi[4];
	sscanf(ip, "%d.%d.%d.%d", &duanzhi[0], &duanzhi[1], &duanzhi[2], &duanzhi[3]);
	ip2 |= duanzhi[0] << 24;
	ip2 |= duanzhi[1] << 16;
	ip2 |= duanzhi[2] << 8;
	ip2 |= duanzhi[3];
	return ip2;
}
static bool start(const char* const argv) {
	string str(argv);
	return(str.length() >= 2 && str[0] == '-' && str[1] == '-');
}
static int match(const string arg, const args_analyse_tools* args) {
	int index = 0;
	while (true) {
		string name = args->get_name();
		if (name.empty()) {
			break;
		}
		if (arg == name) {
			return index;
		}
		index++;
		args++;
	}
	return -1;
}
static bool panint(const string str) {
	int len = str.length();
	if (len == 0)
		return false;
	int start = 0;
	if (str[0] == '+' || str[0] == '-') {
		if (len == 1)
			return false;
		start = 1;
	}
	for (int i = start; i < len; i++) {
		if (str[i] < '0' || str[i]>'9') {
			return false;
		}
	}
	return true;
}
static void print2(int row, int col, const string* const str1) {
	if (row <= 0 || col <= 0)return;
	unsigned int* width = new unsigned int[col];
	if (width == NULL)
		exit(-1);
	for (int i = 0; i < col; i++) {
		width[i] = 0;
		for (int j = 0; j < row; j++) {
			int cl = str1[i + col * j].length();
			if (static_cast<unsigned int>(cl) > width[i]) {
				width[i] = cl;
			}
		}
	}
	cout << left;
	cout << setfill('=');
	for (int j = 0; j < col; j++) {
		cout << setw(width[j]) << "";
		if (j + 1 != col) {
			cout << "=";
		}
	}
	cout << "="<<endl;
	cout << setfill(' ');
	for (int j = 0; j < col; j++) {
		if (j + 1 != col) {
			cout << setw(width[j]) << str1[j];
			cout << " ";
		}
		else {
			cout << str1[j];
		}
	}
	cout << endl;
	cout << setfill('=');
	for (int j = 0; j < col; j++) {
		cout << setw(width[j]) << "";
		if (j + 1 != col) {
			cout << "=";
		}
	}
	cout <<"="<< endl;
	cout << setfill(' ');
	for (int i = 1; i < row; i++) {
		for (int j = 0; j < col; j++) {
			if (j < col - 1) {
				cout << setw(width[j]) << str1[j + i * col];
				cout << " ";
			}
			else {
				cout << str1[j + i * col];
			}
		}
		cout << endl;
	}
	cout << setfill('=');
	for (int j = 0; j < col; j++) {
		cout << setw(width[j]) << "";
		if (j + 1 != col) {
			cout << "=";
		}
	}
	cout <<"="<< endl;
	cout << endl;
	cout << right;
	cout << setfill(' ');
	delete[] width;
}
static string formatdouble(double value) {
	ostringstream oss;
	oss << fixed << value;
	string numstr = oss.str();
	size_t dotpos = numstr.find('.');
	if (dotpos != string::npos) {
		size_t last = numstr.find_last_not_of('0');
		if (last == dotpos) {
			numstr.erase(dotpos);
		}
		else {
			numstr.erase(last + 1);
		}
	}
	return numstr;
}
bool pandouble(const string& str) {
	bool pan = false;
	string::size_type i = 0;
	if (str[i] == '+' || str[i] == '-') {
		i++;
	}
	if (i >= str.length()) {
		return false;
	}
	for (; i < str.length(); i++) {
		if (str[i] == '.') {
			if (pan) {
				return false;
			}
			pan = true;
		}
		else if (str[i] < '0' || str[i]>'9') {
			return false;
		}
	}
	if (pan && str.length() == (i == 0 ? 1 : 2)) {
		return false;
	}
	return true;
}
/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：null
 ***************************************************************************/
args_analyse_tools::args_analyse_tools()
{
	args_name = "";
	extargs_type = ST_EXTARGS_TYPE::null;
	extargs_num = 0;
	args_existed = 0;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：boolean
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const  ST_EXTARGS_TYPE type, const int ext_num, const bool def)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	extargs_bool_default = def;
	args_existed = 0;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：int_with_default、int_with_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const ST_EXTARGS_TYPE type, const int ext_num, const int def, const int _min, const int _max)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	extargs_int_min = _min;
	extargs_int_max = _max;
	if (def >= _min && def <= _max) {
		extargs_int_default = def;
	}
	else {
		extargs_int_default = _min;
	}
	extargs_int_value = extargs_int_default;
	args_existed = 0;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：int_with_set_default、int_with_set_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const enum ST_EXTARGS_TYPE type, const int ext_num, const int def_of_set_pos, const int* const set)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	args_existed = 0;
	int n = 0;
	while (set[n] != INVALID_INT_VALUE_OF_SET) {
		n++;
	}
	n++;
	extargs_int_set = new int[n];
	if (extargs_int_set == NULL) {
		exit(-1);
	}
	for (int i = 0; i < n; i++) {
		extargs_int_set[i] = set[i];
	}
	if (def_of_set_pos >= 0 && def_of_set_pos < n - 1) {
		extargs_int_default = set[def_of_set_pos];
	}
	else {
		extargs_int_default = set[0];
	}
	extargs_int_value = extargs_int_default;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：str、ipaddr_with_default、ipaddr_with_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const ST_EXTARGS_TYPE type, const int ext_num, const string def)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	args_existed = 0;
	if (type == ST_EXTARGS_TYPE::ipaddr_with_default) {
		if (panip(def.c_str())) {
			extargs_ipaddr_default = outip(def.c_str());
		}
		else {
			extargs_ipaddr_default = 0;
		}
		extargs_ipaddr_value = extargs_ipaddr_default;
	}
	else if (type == ST_EXTARGS_TYPE::ipaddr_with_error) {
		extargs_ipaddr_default = 0;
		extargs_ipaddr_value = extargs_ipaddr_default;
	}
	else {
		extargs_string_default = def;
		extargs_string_value = extargs_string_default;
	}
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：str_with_set_default、str_with_set_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const ST_EXTARGS_TYPE type, const int ext_num, const int def_of_set_pos, const string* const set)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	args_existed = 0;
	int n = 0;
	while (!set[n].empty()) {
		n++;
	}
	n++;
	extargs_string_set = new string[n];
	if (extargs_string_set == NULL) {
		exit(-1);
	}
	for (int i = 0; i < n; i++) {
		extargs_string_set[i] = set[i];
	}
	if (def_of_set_pos>=0 && def_of_set_pos < n - 1) {
		extargs_string_default = set[def_of_set_pos];
	}
	else {
		extargs_string_default = set[0];
	}
	extargs_string_value = extargs_string_default;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：double_with_default、double_with_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const ST_EXTARGS_TYPE type, const int ext_num, const double	def, const double _min, const double _max)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	extargs_double_min = _min;
	extargs_double_max = _max;
	if (def >= _min - DOUBLE_DELTA && def <= _max + DOUBLE_DELTA) {
		extargs_double_default = def;
	}
	else {
		extargs_double_default = _min;
	}
	extargs_double_value = extargs_double_default;
	args_existed = 0;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：double_with_set_default、double_with_set_error
 ***************************************************************************/
args_analyse_tools::args_analyse_tools(const char* name, const enum ST_EXTARGS_TYPE type, const int ext_num, const int def_of_set_pos, const double* const set)
{
	args_name = name;
	extargs_type = type;
	extargs_num = ext_num;
	args_existed = 0;
	int n = 0;
	while (set[n] != INVALID_DOUBLE_VALUE_OF_SET) {
		n++;
	}
	extargs_double_set_len = n;
	extargs_double_set = new double[n];
	if (extargs_double_set == NULL) {
		exit(-1);
	}
	for (int i = 0; i < n; i++) {
		extargs_double_set[i] = set[i];
	}
	if (def_of_set_pos >= 0 && def_of_set_pos < n) {
		extargs_double_default = set[def_of_set_pos];
	}
	else {
		extargs_double_default = set[0];
	}
	extargs_double_value = extargs_double_default;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：
 ***************************************************************************/
args_analyse_tools::~args_analyse_tools()
{
	if ((extargs_type == ST_EXTARGS_TYPE::int_with_set_default || extargs_type == ST_EXTARGS_TYPE::int_with_set_error) && extargs_int_set != NULL) {
		delete[] extargs_int_set;
		extargs_int_set = NULL;
	}
	if ((extargs_type == ST_EXTARGS_TYPE::double_with_set_default || extargs_type == ST_EXTARGS_TYPE::double_with_set_error) && extargs_double_set != NULL) {
		delete[] extargs_double_set;
		extargs_double_set = NULL;
	}
	if ((extargs_type == ST_EXTARGS_TYPE::str_with_set_default || extargs_type == ST_EXTARGS_TYPE::str_with_set_error) && extargs_string_set != NULL) {
		delete[] extargs_string_set;
		extargs_string_set = NULL;
	}
}

/* ---------------------------------------------------------------
	 允许AAT中自定义成员函数的实现（private）
   ---------------------------------------------------------------- */

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：已实现，不要动
 ***************************************************************************/
const string args_analyse_tools::get_name() const
{
	return this->args_name;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：加!!后，只能是0/1
			已实现，不要动
 ***************************************************************************/
const int args_analyse_tools::existed() const
{
	return !!this->args_existed;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：已实现，不要动
 ***************************************************************************/
const int args_analyse_tools::get_int() const
{
	return this->extargs_int_value;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：已实现，不要动
 ***************************************************************************/
const double args_analyse_tools::get_double() const
{
	return this->extargs_double_value;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：已实现，不要动
 ***************************************************************************/
const string args_analyse_tools::get_string() const
{
	return this->extargs_string_value;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：已实现，不要动
 ***************************************************************************/
const unsigned int args_analyse_tools::get_ipaddr() const
{
	return this->extargs_ipaddr_value;
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：将 extargs_ipaddr_value 的值从 0x7f000001 转为 "127.0.0.1"
 ***************************************************************************/
const string args_analyse_tools::get_str_ipaddr() const
{
	unsigned char duan1 = (extargs_ipaddr_value >> 24) & 0xFF;
	unsigned char duan2 = (extargs_ipaddr_value >> 16) & 0xFF;
	unsigned char duan3 = (extargs_ipaddr_value >> 8) & 0xFF;
	unsigned char duan4 = extargs_ipaddr_value & 0xFF;
	return to_string(duan1) + "." + to_string(duan2) + "." + to_string(duan3) + "." + to_string(duan4);
}
static string get_default(u_int extargs_ipaddr_default) {
	unsigned char duan1 = (extargs_ipaddr_default >> 24) & 0xFF;
	unsigned char duan2 = (extargs_ipaddr_default >> 16) & 0xFF;
	unsigned char duan3 = (extargs_ipaddr_default >> 8) & 0xFF;
	unsigned char duan4 = extargs_ipaddr_default & 0xFF;
	return to_string(duan1) + "." + to_string(duan2) + "." + to_string(duan3) + "." + to_string(duan4);
}

/***************************************************************************
  函数名称：
  功    能：
  输入参数：follow_up_args：是否有后续参数
			0  ：无后续参数
			1  ：有后续参数
  返 回 值：
  说    明：友元函数
***************************************************************************/
int args_analyse_process(const int argc, const char* const *const argv, args_analyse_tools* const args, const int follow_up_args)
{
	int index = 1;
	while (index < argc) {
		const char* ca = argv[index];
		if (start(ca)) {
			int matched = match(ca, args);
			if (matched == -1) {
				if (follow_up_args) {
					return index;
				}
				else {
					cout << "参数[" << ca << "]非法." << endl;
					return -1;
				}
			}
			if (args[matched].args_existed) {
				cout << "参数[" << ca << "]重复." << endl;
				return -1;
			}
			args[matched].args_existed = 1;
			if (args[matched].extargs_num > 0) {
				if (index + 1 >= argc || start(argv[index + 1])) {
					cout << "参数[" << ca << "]" << (index + 1 >= argc ? "的附加参数不足 " : "缺少附加参数") << ".(类型:";
					switch (args[matched].extargs_type) {
					case ST_EXTARGS_TYPE::int_with_default:
					case ST_EXTARGS_TYPE::int_with_error: {
						cout << "int, 范围[" << args[matched].extargs_int_min << ".." << args[matched].extargs_int_max << "]";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::int_with_default) {
							cout << "缺省:" << args[matched].extargs_int_default;
						}
						break;
					}
					case ST_EXTARGS_TYPE::int_with_set_default:
					case ST_EXTARGS_TYPE::int_with_set_error: {
						cout << "int, 范围[";
						for (const int* p = args[matched].extargs_int_set; *p != INVALID_INT_VALUE_OF_SET; p++) {
							cout << *p;
							if (*(p + 1) != INVALID_INT_VALUE_OF_SET)
								cout << "/";
						}
						cout << "]";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::int_with_set_default) {
							cout << "缺省:" << args[matched].extargs_int_default;
						}
						break;
					}
					case ST_EXTARGS_TYPE::double_with_default:
					case ST_EXTARGS_TYPE::double_with_error: {
						cout << "double, 范围[" << args[matched].extargs_double_min << ".." << args[matched].extargs_double_max << "]";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::double_with_default) {
							cout << "缺省:" << args[matched].extargs_double_default;
						}
						break;
					}
					case ST_EXTARGS_TYPE::double_with_set_default:
					case ST_EXTARGS_TYPE::double_with_set_error: {
						cout << "double, 可取值[";
						for (int i = 0; i < args[matched].extargs_double_set_len; i++) {
							cout << formatdouble(args[matched].extargs_double_set[i]);
							if (i != args[matched].extargs_double_set_len - 1) {
								cout << "/";
							}
						}
						cout << "]";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::double_with_set_default) {
							cout << "缺省:" << formatdouble(args[matched].extargs_double_default);
						}
						break;
					}
					case ST_EXTARGS_TYPE::str: {
						cout << "string";
						if (!args[matched].extargs_string_default.empty()) {
							cout << "缺省:" << args[matched].extargs_string_default;
						}
						break;
					}
					case ST_EXTARGS_TYPE::ipaddr_with_default:
					case ST_EXTARGS_TYPE::ipaddr_with_error: {
						cout << "IP地址";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::ipaddr_with_default) {
							cout << "缺省:" << args[matched].get_str_ipaddr();
						}
						break;
					}
					case ST_EXTARGS_TYPE::str_with_set_default:
					case ST_EXTARGS_TYPE::str_with_set_error: {
						cout << "string, 可取值[";
						for (const string* p = args[matched].extargs_string_set; !p->empty(); p++) {
							cout << *p;
							if (!p->empty() && !(p + 1)->empty()) {
								cout << "/";
							}
						}
						cout << "]";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::str_with_set_default) {
							cout << "缺省:" << args[matched].extargs_string_default;
						}
						break;
					}
					default:
						break;
					}
					cout << ")" << endl;
					return -1;
				}
				const char* ea = argv[index + 1];
				switch (args[matched].extargs_type) {
				case ST_EXTARGS_TYPE::int_with_default:
				case ST_EXTARGS_TYPE::int_with_error: {
					if (!panint(ea)) {
						cout << "参数[" << ca << "]的附加参数不是整数.(类型:int,范围[" << args[matched].extargs_int_min << ".." << args[matched].extargs_int_max << "])";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::int_with_default) {
							cout << "缺省:" << args[matched].extargs_int_default;
						}
						cout << ")" << endl;
						return -1;
					}
					int zhi = atoi(ea);
					if (zhi<args[matched].extargs_int_min || zhi>args[matched].extargs_int_max) {
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::int_with_error) {
							cout << "参数[" << ca << "]的附加参数值(" << zhi << ")非法. (类型:int, 范围[" << args[matched].extargs_int_min << ".." << args[matched].extargs_int_max << "])"<<endl;
							return -1;
						}
						else {
							zhi = args[matched].extargs_int_default;
						}
					}
					args[matched].extargs_int_value = zhi;
					index++;
					break;
				}
				case ST_EXTARGS_TYPE::int_with_set_default:
				case ST_EXTARGS_TYPE::int_with_set_error: {
					if (!panint(ea)) {
						cout << "参数[" << ca << "]的附加参数不是整数.(类型:int,范围[";
						for (const int* p = args[matched].extargs_int_set; *p != INVALID_INT_VALUE_OF_SET; p++) {
							cout << *p;
							if (*(p + 1) != INVALID_INT_VALUE_OF_SET) {
								cout << "/";
							}
						}
						cout << "]";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::int_with_set_default) {
							cout << "缺省:" << args[matched].extargs_int_default;
						}
						cout << ")" << endl;
						return -1;
					}
					int zhi1 = atoi(ea);
					bool in1 = false;
					for (const int* p = args[matched].extargs_int_set; *p != INVALID_INT_VALUE_OF_SET; p++) {
						if (*p == zhi1) {
							in1 = true;
							break;
						}
					}
					if (!in1) {
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::int_with_set_error) {
							cout << "参数[" << ca << "]的附加参数值(" << zhi1 << ")非法. (类型:int, 可取值[";
							for (const int* p = args[matched].extargs_int_set; *p != INVALID_INT_VALUE_OF_SET; p++) {
								cout << *p;
								if (*(p + 1) != INVALID_INT_VALUE_OF_SET) {
									cout << "/";
								}
							}
							cout << "])" << endl;
							return -1;
						}
						else {
							zhi1 = args[matched].extargs_int_default;
						}
					}
					args[matched].extargs_int_value = zhi1;
					index++;
					break;
				}
				case ST_EXTARGS_TYPE::double_with_default:
				case ST_EXTARGS_TYPE::double_with_error:{
					if (!pandouble(ea)) {
						cout << "参数[" << ca << "]的附加参数不是浮点数. (类型:double,范围[" << args[matched].extargs_double_min << ".." << args[matched].extargs_double_max << "])";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::double_with_default) {
							cout << "缺省:" << args[matched].extargs_double_default;
						}
						cout << ")" << endl;
						return -1;
					}
					double zhi = stod(ea);
					if (zhi<args[matched].extargs_double_min || zhi>args[matched].extargs_double_max) {
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::double_with_error) {
							cout << "参数[" << ca << "]的附加参数值(" << zhi << ")非法. (类型:double, 范围[" << args[matched].extargs_double_min << ".." << args[matched].extargs_double_max << "])" << endl;
							return -1;
						}
						else {
							args[matched].extargs_double_value = args[matched].extargs_double_default;
						}
					}
					else {
						args[matched].extargs_double_value = zhi;
					}
					index++;
					break;
				}
				case ST_EXTARGS_TYPE::double_with_set_default:
				case ST_EXTARGS_TYPE::double_with_set_error: {
					if (!pandouble(ea)) {
						cout << "参数[" << ca << "]的附加参数不是浮点数. (类型:double, 可取值[";
						for (int i = 0; i < args[matched].extargs_double_set_len; i++) {
							cout<<formatdouble(args[matched].extargs_double_set[i]);
							if (i != args[matched].extargs_double_set_len - 1) {
								cout<< "/";
							}
						}
						cout << "]";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::double_with_set_default) {
							cout << "缺省:" << args[matched].extargs_double_default;
						}
						cout << ")" << endl;
						return -1;
					}
					double zhi1 = stod(ea);
					bool in1 = false;
					for (const double* p = args[matched].extargs_double_set; abs((*p)- INVALID_DOUBLE_VALUE_OF_SET)>= DOUBLE_DELTA; p++) {
						if (abs(*p-zhi1)< DOUBLE_DELTA) {
							in1 = true;
							break;
						}
					}
					if (!in1) {
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::double_with_set_error) {
							cout << "参数[" << ca << "]的附加参数值(" << zhi1 << ")非法. (类型:double, 可取值[";
							for (int i = 0; i < args[matched].extargs_double_set_len; i++) {
								cout << formatdouble(args[matched].extargs_double_set[i]);
								if (i != args[matched].extargs_double_set_len - 1) {
									cout << "/";
								}
							}
							cout << "])" << endl;;
							return -1;
						}
						else {
							zhi1 = args[matched].extargs_double_default;
						}
					}
					args[matched].extargs_double_value = zhi1;
					index++;
					break;
				}
				case ST_EXTARGS_TYPE::str: {
					if (start(ea)) {
						cout << "参数[" << ca << "]的附加参数格式非法(不能是--开头)." << endl;
						return -1;
					}
					args[matched].extargs_string_value = ea;
					index++;
					break;
				}
				case ST_EXTARGS_TYPE::ipaddr_with_default:
				case ST_EXTARGS_TYPE::ipaddr_with_error: {
					if (!panip(ea)) {
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::ipaddr_with_default) {
						}
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::ipaddr_with_error) {
							cout << "参数[" << ca << "]的附加参数值("<< ea <<")非法. (类型:IP地址)"<<endl;
							return -1;
						}
					}
					else {
						args[matched].extargs_ipaddr_value = outip(ea);
					}
					index++;
					break;
				}
				case ST_EXTARGS_TYPE::str_with_set_default: {
					bool in1 = false;
					for (const string* p = args[matched].extargs_string_set; !p->empty(); p++) {
						if (*p == ea) {
							in1 = true;
							break;
						}
					}if (in1) {
						args[matched].extargs_string_value = ea;
					}
					index++;
					break;
				}
				case ST_EXTARGS_TYPE::str_with_set_error: {
					bool in = false;
					for (const string* p = args[matched].extargs_string_set; !p->empty(); p++) {
						if (*p == ea) {
							in = true;
							break;
						}
					}
					if (!in) {
						cout << "参数[" << ca << "]的附加参数值(" << ea << ")非法. (类型:string, 可取值[";
						for (const string* p = args[matched].extargs_string_set; !p->empty(); p++) {
							cout << *p;
							if (!p->empty() && !(p + 1)->empty()) {
								cout << "/";
							}
						}
						cout << "]";
						if (args[matched].extargs_type == ST_EXTARGS_TYPE::str_with_set_default) {
							cout << "缺省:" << args[matched].extargs_string_default << ")" << endl;
							args[matched].extargs_string_value = args[matched].extargs_string_default;
						}
						else {
							cout << ")" << endl;
							return -1;
						}
					}
					else {
						args[matched].extargs_string_value = ea;
					}
					index++;
					break;
				}
				default:
					break;
				}

			}

		}
		else {
			if (follow_up_args) {
				return index;
			}
			else {
				cout<< "参数[" << ca << "]格式非法(不是--开头的有效内容)." << endl;
				return -1;
			}
		}
		index++;
	}
	return 0; //此句根据需要修改
}
/***************************************************************************
  函数名称：
  功    能：
  输入参数：
  返 回 值：
  说    明：友元函数
***************************************************************************/
int args_analyse_print(const args_analyse_tools* const args)
{
	int line = 0;
	while (!args[line++].args_name.empty());
	string* str1 = new string[line * 6]{ " name","type","default","exists","value","range/set" };
	if (str1 == NULL)
		exit(-1);
	for (int i = 1; i < line; i++) {
		const args_analyse_tools& arg = args[i - 1];
		int rowindex = 6 * i;
		str1[rowindex] = " " + arg.get_name();
		switch (arg.extargs_type) {
		case ST_EXTARGS_TYPE::boolean: {
			str1[rowindex + 1] = "Bool";
			str1[rowindex + 2] = arg.extargs_bool_default ? "true" : "false";
			str1[rowindex + 5] = "/";
			break;
		}
		case ST_EXTARGS_TYPE::int_with_default: {
			str1[rowindex + 1] = "IntWithDefault";
			str1[rowindex + 2] = to_string(arg.extargs_int_default);
			str1[rowindex + 5] = "[" + to_string(arg.extargs_int_min) + ".." + to_string(arg.extargs_int_max) + "]";
			break;
		}
		case ST_EXTARGS_TYPE::int_with_error:
			str1[rowindex + 1] = "IntWithError";
			str1[rowindex + 2] = "/";
			str1[rowindex + 5] = "[" + to_string(arg.extargs_int_min) + ".." + to_string(arg.extargs_int_max) + "]";
			break;
		case ST_EXTARGS_TYPE::int_with_set_default:
			str1[rowindex + 1] = "IntSETWithDefault";
			str1[rowindex + 2] = to_string(arg.extargs_int_default);
			for (const int* p = arg.extargs_int_set; *p != INVALID_INT_VALUE_OF_SET;) {
				str1[rowindex + 5] += to_string(*p++);
				str1[rowindex + 5] += (*p == INVALID_INT_VALUE_OF_SET ? "" : "/");
			}
			break;
		case ST_EXTARGS_TYPE::int_with_set_error:
			str1[rowindex + 1] = "IntSETWithError";
			str1[rowindex + 2] = "/";
			for (const int* p = arg.extargs_int_set; *p != INVALID_INT_VALUE_OF_SET;) {
				str1[rowindex + 5] += to_string(*p++);
				str1[rowindex + 5] += (*p == INVALID_INT_VALUE_OF_SET ? "" : "/");
			}
			break;
		case ST_EXTARGS_TYPE::double_with_default: {
			str1[rowindex + 1] = "DoubleWithDefault";
			str1[rowindex + 2] = to_string(arg.extargs_double_default);
			str1[rowindex + 5] = "[" + to_string(arg.extargs_double_min) + ".." + to_string(arg.extargs_double_max) + "]";
			break;
		}
		case ST_EXTARGS_TYPE::double_with_error:
			str1[rowindex + 1] = "DoubleWithError";
			str1[rowindex + 2] = "/";
			str1[rowindex + 5] = "[" + to_string(arg.extargs_double_min) + ".." + to_string(arg.extargs_double_max) + "]";
			break;
		case ST_EXTARGS_TYPE::double_with_set_default:
			str1[rowindex + 1] = "DoubleSETWithDefault";
			str1[rowindex + 2] = to_string(arg.extargs_double_default);
			for (int i = 0; i < arg.extargs_double_set_len; i++) {
				str1[rowindex + 5] += to_string(arg.extargs_double_set[i]);
				if (i != arg.extargs_double_set_len - 1) {
					str1[rowindex + 5] += "/";
				}
			}
			break;
		case ST_EXTARGS_TYPE::double_with_set_error:
			str1[rowindex + 1] = "DoubleSETWithError";
			str1[rowindex + 2] = "/";
			for (int i = 0; i < arg.extargs_double_set_len; i++) {
				str1[rowindex + 5] += to_string(arg.extargs_double_set[i]);
				if (i != arg.extargs_double_set_len - 1) {
					str1[rowindex + 5] += "/";
				}
			}
			break;
		case ST_EXTARGS_TYPE::str:
			str1[rowindex + 1] = "String";
			str1[rowindex + 2] = arg.extargs_string_default.empty() ? "/" : arg.extargs_string_default;
			str1[rowindex + 5] = "/";
			break;
		case ST_EXTARGS_TYPE::str_with_set_default:
			str1[rowindex + 1] = "StringSETWithDefault";
			str1[rowindex + 2] = arg.extargs_string_default;
			for (const string* p = arg.extargs_string_set; !p->empty();) {
				str1[rowindex + 5] += *p++;
				str1[rowindex + 5] += (p->empty() ? "" : "/");
			}
			break;
		case ST_EXTARGS_TYPE::str_with_set_error:
			str1[rowindex + 1] = "StringSETWithError";
			str1[rowindex + 2] = "/";
			for (const string* p = arg.extargs_string_set; !p->empty();) {
				str1[rowindex + 5] += *p++;
				str1[rowindex + 5] += (p->empty() ? "" : "/");
			}
			break;
		case ST_EXTARGS_TYPE::ipaddr_with_default:
			str1[rowindex + 1] = "IPAddrWithDefault";
			str1[rowindex + 2] = get_default(arg.extargs_ipaddr_default);
			str1[rowindex + 5] = "/";
			break;
		case ST_EXTARGS_TYPE::ipaddr_with_error:
			str1[rowindex + 1] = "IPAddrWithError";
			str1[rowindex + 2] = "/";
			str1[rowindex + 5] = "/";
			break;
		}
		if (arg.existed()) {
			str1[rowindex + 3] = "1";
			switch (arg.extargs_type) {
			case ST_EXTARGS_TYPE::boolean:
				str1[rowindex + 4] = "true";
				break;
			case ST_EXTARGS_TYPE::int_with_default:
			case ST_EXTARGS_TYPE::int_with_error:
			case ST_EXTARGS_TYPE::int_with_set_default:
			case ST_EXTARGS_TYPE::int_with_set_error:
				str1[rowindex + 4] = to_string(arg.extargs_int_value);
				break;
			case ST_EXTARGS_TYPE::double_with_default:
			case ST_EXTARGS_TYPE::double_with_error:
			case ST_EXTARGS_TYPE::double_with_set_default:
			case ST_EXTARGS_TYPE::double_with_set_error:
				str1[rowindex + 4] = to_string(arg.extargs_double_value);
				break;
			case ST_EXTARGS_TYPE::str:
			case ST_EXTARGS_TYPE::str_with_set_default:
			case ST_EXTARGS_TYPE::str_with_set_error:
				str1[rowindex + 4] = arg.extargs_string_value;
				break;
			case ST_EXTARGS_TYPE::ipaddr_with_default:
			case ST_EXTARGS_TYPE::ipaddr_with_error:
				str1[rowindex + 4] = arg.get_str_ipaddr();
				break;
			}
		}
		else {
			str1[rowindex + 3] = "0";
			str1[rowindex + 4] = "/";
		}
	}
	print2(line, 6, str1);
	cout << left;
	return 0; //此句根据需要修改
}
#endif // !ENABLE_LIB_COMMON_TOOLS
