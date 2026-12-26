/* 2353986 „∆”Ó∑∆ ¥Û ˝æ›*/
#define _CRT_SECURE_NO_WARNINGS
#include <fstream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <map>
#include <sstream>
#include <vector>
#include <iostream>
#include <cstring>
#include <set>
//#include <filesystem>
#include <ctime>
#include <Windows.h>
#include "../include/txt_compare.h"
#include "../include/test_exe_running.h"
#include "../include/class_aat.h"
#include "../include/cmd_console_tools.h"
#include "../include/class_cft.h" 
#include "../include_mariadb_x86/mysql/mysql.h"
using namespace std;
string normalize_brackets(const string& str);
void trim(string& str);
string get_parent_group(config_file_tools& cfg, const string& group_name);
//bool has_hierarchy(const string& group_name);
bool is_child_group(config_file_tools& cfg, const string& group_name);
string get_item_name_prefix(const string& group_name);
void process_include(config_file_tools& cfg, const string& target_group, const string& current_group, map<string, string>& final_config);
void generate_item_names(const string& group_name, const string& cmd_style, int items_num, map<string, string>& config, const bool de);
vector<pair<string, string>> filter_config(config_file_tools& cfg, const map<string, string>& config, const string& group_name);
void print_database_group(config_file_tools& cfg);
bool file_or_dir_exists(const string& path);
int check_config_validity(config_file_tools& cfg, const map<string, string>& config, const string& group_name, const bool fu,const bool is_check_only,int recursion_count);
string get_parent_exe_style(config_file_tools& cfg, const string& child_group);
string generate_result_filename(const map<string, string>& config);
string get_current_time();
string get_current_time1();
