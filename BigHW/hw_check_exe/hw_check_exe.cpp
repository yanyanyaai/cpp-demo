/* 2353986 闫宇菲 大数据 */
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
#include <sys/stat.h>
#include <errno.h>
#include "../include/txt_compare.h"
#include "../include/test_exe_running.h"
#include "../include/class_aat.h"
#include "../include/cmd_console_tools.h"
#include "../include/class_cft.h" 
#include "../include_mariadb_x86/mysql/mysql.h"
#include "hw_check_exe.h"
using namespace std;
static const string EMPTY_STR = "<EMPTY>";
static const int EMPTY_INT = 0;
void fill_mandatory_defaults(map<string, string>& config) {
    vector<string> int_mandatory_keys = {
        "max_output_len", "timeout", "tc_lineskip", "tc_lineoffset",
        "tc_maxdiff", "tc_maxline", "items_num", "items_begin", "items_end"
    };
    for (const string& key : int_mandatory_keys) {
        if (config.find(key) == config.end() || config[key].empty()) {
            if (key == "max_output_len") {
                config[key] = to_string(1024); // max_output_len默认1024
            }
            else if (key == "timeout") {
                config[key] = to_string(1);    // timeout默认1
            }
            else {
                config[key] = to_string(EMPTY_INT); 
            }
        }
    }

    vector<string> str_mandatory_keys = {
        "demo_exe_name", "tc_trim", "tc_ignoreblank",
        "tc_not_ignore_linefeed", "tc_display"
    };
    for (const string& key : str_mandatory_keys) {
        if (config.find(key) == config.end() || config[key].empty()) {
            if (key == "tc_trim") {
                config[key] = "none";
            }
            else {
                config[key] = EMPTY_STR;
            }
        }
    }
}
string normalize_brackets(const string& str) {
    string temp = str;
    trim(temp);
    size_t start = temp.find_first_not_of("[]");
    if (start != string::npos) {
        temp = temp.substr(start);
    }
    else {
        temp.clear();
    }
    size_t end = temp.find_last_not_of("[]");
    if (end != string::npos) {
        temp = temp.substr(0, end + 1);
    }
    else {
        temp.clear();
    }
    if (temp.find('.') != std::string::npos ||
        temp.find("--") != std::string::npos ||
        temp.empty()) {
        return temp;
    }
    return "[" + temp + "]";
}
void trim(string& str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start != string::npos) str = str.substr(start);
    else str.clear();
    size_t end = str.find_last_not_of(" \t\r\n");
    if (end != string::npos) str = str.substr(0, end + 1);
    else str.clear();
}

string get_parent_group(config_file_tools& cfg, const string& group_name) {
    string std_group = group_name;
    if (std_group.front() != '[' || std_group.back() != ']') {
        std_group = "[" + std_group + "]";
    }

    string include_val;
    int ret = cfg.item_get_raw(std_group, "include", include_val, false, false);
    if (ret == 0) {
        ret = cfg.item_get_raw(std_group, "include", include_val, true, true);
    }
    trim(include_val);

    if (!include_val.empty()) {
        if (include_val.front() != '[' || include_val.back() != ']') {
            include_val = "[" + include_val + "]";
        }
    }
    return include_val;
}

bool is_child_group(config_file_tools& cfg, const string& group_name) {
    string parent_group = get_parent_group(cfg, group_name);
    return !parent_group.empty();
}

string get_item_name_prefix(const string& group_name) {
    string pure_name = group_name;
    if (pure_name.front() == '[' && pure_name.back() == ']') {
        pure_name = pure_name.substr(1, pure_name.size() - 2);
    }
    trim(pure_name);
    return pure_name;
}

void process_include(config_file_tools& cfg, const string& target_group, const string& current_group, map<string, string>& final_config) {
    string std_current = current_group;
    if (std_current.front() != '[' || std_current.back() != ']') {
        std_current = "[" + std_current + "]";
    }

    string include_val;
    // 读取include字段（无论是否存在）
    bool include_exists = cfg.item_get_raw(std_current, "include", include_val, false, false);
    trim(include_val); // 去除空格，确保空值判断准确

    // ========== 核心修改：仅当include字段存在且值非空时，才执行递归 ==========
    if (include_exists && !include_val.empty() && include_val != std_current && include_val != target_group) {
        process_include(cfg, target_group, include_val, final_config);
    }

    vector<string> raw_items;
    int item_cnt = cfg.get_all_item(std_current, raw_items, false);
    if (item_cnt <= 0) return;
    bool name_list_found = false;
    string exe_style = "none";
    bool zhaoexestyle = false;
    bool zhaocmdstyle = false;
    for (const string& raw_line : raw_items) {
        string line = raw_line;
        size_t comment_pos = min({ line.find("//"), line.find("#"), line.find(";") });
        if (comment_pos != string::npos) line.erase(comment_pos);
        trim(line);
        if (line.empty()) continue;

        size_t equal_pos = line.find("=");
        if (equal_pos == string::npos) continue;

        string key = line.substr(0, equal_pos);
        string value = line.substr(equal_pos + 1);
        trim(key);
        trim(value);

        if (key == "exe_style") {
            exe_style = value;
            trim(exe_style);
            break;
        }
    }

    // 定义需要保护的关键字前缀（父/前辈配置不被子组覆盖）
    const vector<string> protected_key_prefixes = { "item_fname_", "item_gname_", "item_args_" };

    for (const string& raw_line : raw_items) {
        string line = raw_line;
        size_t comment_pos = min({ line.find("//"), line.find("#"), line.find(";") });
        if (comment_pos != string::npos) line.erase(comment_pos);
        trim(line);
        if (line.empty()) continue;

        size_t equal_pos = line.find("=");
        if (equal_pos == string::npos) continue;

        string key = line.substr(0, equal_pos);
        string value = line.substr(equal_pos + 1);
        trim(key);
        trim(value);

        if (!key.empty()) {
            // 处理特殊key的默认值
            if (key == "exe_style") {
                zhaoexestyle = true;
                if (value.empty()) {
                    value = "multi";
                }
            }
            if (key == "cmd_style") {
                zhaocmdstyle = true;
                if (value.empty()) {
                    value = "normal";
                }
            }
            if (key == "name_list") {
                name_list_found = true;
                if (value.empty()) {
                    value = "database";
                }
            }

            bool is_protected_key = false;
            for (const string& prefix : protected_key_prefixes) {
                if (key.size() >= prefix.size() && key.substr(0, prefix.size()) == prefix) {
                    is_protected_key = true;
                    break;
                }
            }
            if (is_protected_key) {
                // 保护关键字新规则：
                // 1. final_config中不存在该key → 赋值
                // 2. final_config中存在但值为空 → 赋值（覆盖空值）
                // 3. final_config中存在且值非空 → 不赋值（保留前辈值）
                auto it = final_config.find(key);
                if (it == final_config.end() || it->second.empty()) {
                    final_config[key] = value;
                }
            }
            else {
                // 非保护关键字：子组覆盖父组（保持原有逻辑）
                final_config[key] = value;
            }
            // ===============================================
        }
    }

    if (!zhaoexestyle) {
        final_config["exe_style"] = "multi";
    }
    if (!zhaocmdstyle) {
        final_config["cmd_style"] = "normal";
    }
    //if (!name_list_found && (exe_style == "multi" || exe_style == "single")) {
        //cout << "在这里设置的" << endl;
        //final_config["name_list"] = "database";
    //}
    fill_mandatory_defaults(final_config);
}

void generate_item_names(const string& group_name, const string& cmd_style, int items_num, map<string, string>& config, const bool de) {
    if (cmd_style == "normal" || items_num <= 0) {
        if (de) {
            std::cout << "[调试] cmd_style=normal或items_num≤0，无需处理item_name" << std::endl;
        }
        return;
    }

    for (int i = 1; i <= items_num; i++) {
        string item_key = "item_name_" + to_string(i);
        string item_val;

        auto it = config.find(item_key);
        if (it != config.end()) {
            item_val = it->second;
            trim(item_val);
        }

        if (de) {
            if (item_val.empty()) {
                std::cout << "[调试] 配置文件中item_name_" << i << "为空，请检查配置" << std::endl;
            }
            else {
                std::cout << "[调试] 读取配置文件item_name：" << item_key << " = " << item_val << std::endl;
            }
        }

        config[item_key] = item_val;
    }
}
vector<pair<string, string>> filter_config(config_file_tools& cfg,const map<string, string>& config, const string& group_name) {
    vector<pair<string, string>> filtered_kv;
    bool is_child = is_child_group(cfg,group_name);

    string exe_style = "none";
    auto exe_style_it = config.find("exe_style");
    if (exe_style_it != config.end()) {
        exe_style = exe_style_it->second;
        trim(exe_style);
    }

    string cmd_style = "normal";
    auto cmd_style_it = config.find("cmd_style");
    if (cmd_style_it != config.end()) {
        cmd_style = cmd_style_it->second;
        trim(cmd_style);
    }

    vector<string> pipe_keys = {
        "pipe_get_input_data_exe_name", "pipe_data_file"
    };
    vector<string> redirect_keys = {
        "redirection_data_dirname"
    };
    vector<string> tc_keys = {
        "tc_trim", "tc_lineskip", "tc_lineoffset", "tc_ignoreblank",
        "tc_not_ignore_linefeed", "tc_maxdiff", "tc_maxline", "tc_display"
    };
    vector<string> items_keys = {
        "items_num", "items_begin", "items_end"
    };

    //if (!is_child) {
        //vector<string> parent_basic_keys = {
          //  "exe_style", "demo_exe_name", "cmd_style", "max_output_len", "timeout"
        //};
        //for (const string& key : parent_basic_keys) {
           // auto it = config.find(key);
           // if (it != config.end()) {
               // filtered_kv.emplace_back(key, it->second);
            //}
            //else {
               // if (key == "max_output_len" || key == "timeout") {
                   // filtered_kv.emplace_back(key, to_string(EMPTY_INT));
                //}
                //else {
                    //filtered_kv.emplace_back(key, EMPTY_STR);
                //}
            //}
       // }
    //}
    //else {
        auto it_exe_style = config.find("exe_style");
        if (it_exe_style != config.end()) {
            filtered_kv.emplace_back("exe_style", it_exe_style->second);
        }

        if (exe_style == "multi") {
            auto it_name_list = config.find("name_list");
            if (it_name_list != config.end()) {
                filtered_kv.emplace_back("name_list", it_name_list->second);
            }
            auto it_multi_main = config.find("multi_exe_main_dirname");
            if (it_multi_main != config.end()) {
                filtered_kv.emplace_back("multi_exe_main_dirname", it_multi_main->second);
            }
            auto it_multi_sub = config.find("multi_exe_sub_dirname");
            if (it_multi_sub != config.end()) {
                filtered_kv.emplace_back("multi_exe_sub_dirname", it_multi_sub->second);
            }
            auto it_stu_exe = config.find("stu_exe_name");
            if (it_stu_exe != config.end()) {
                filtered_kv.emplace_back("stu_exe_name", it_stu_exe->second);
            }
        }
        else if (exe_style == "single") {
            auto it_name_list = config.find("name_list");
            if (it_name_list != config.end()) {
                filtered_kv.emplace_back("name_list", it_name_list->second);
            }
            auto it_single = config.find("single_exe_dirname");
            if (it_single != config.end()) {
                filtered_kv.emplace_back("single_exe_dirname", it_single->second);
            }
            auto it_stu_exe = config.find("stu_exe_name");
            if (it_stu_exe != config.end()) {
                filtered_kv.emplace_back("stu_exe_name", it_stu_exe->second);
            }
        }

        auto it_demo_exe = config.find("demo_exe_name");
        if (it_demo_exe != config.end()) {
            filtered_kv.emplace_back("demo_exe_name", it_demo_exe->second);
        }

        auto it_cmd_style = config.find("cmd_style");
        if (it_cmd_style != config.end()) {
            filtered_kv.emplace_back("cmd_style", it_cmd_style->second);
        }

        auto it_max_output = config.find("max_output_len");
        if (it_max_output != config.end()) {
            filtered_kv.emplace_back("max_output_len", it_max_output->second);
        }

        auto it_timeout = config.find("timeout");
        if (it_timeout != config.end()) {
            filtered_kv.emplace_back("timeout", it_timeout->second);
        }
    //}
    if (cmd_style == "pipe") {
        for (const string& key : pipe_keys) {
            auto it = config.find(key);
            if (it != config.end()) {
                filtered_kv.emplace_back(key, it->second);
            }
        }
    }
    else if (cmd_style == "redirection") {
        for (const string& key : redirect_keys) {
            auto it = config.find(key);
            if (it != config.end()) {
                filtered_kv.emplace_back(key, it->second);
            }
        }
    }
    filtered_kv.emplace_back("", "");

    for (const string& key : tc_keys) {
        auto it = config.find(key);
        if (it != config.end()) {
            filtered_kv.emplace_back(key, it->second);
        }
        else {
            if (key == "tc_lineskip" || key == "tc_lineoffset" || key == "tc_maxdiff" || key == "tc_maxline") {
                filtered_kv.emplace_back(key, to_string(EMPTY_INT));
            }
            else {
                filtered_kv.emplace_back(key, EMPTY_STR);
            }
        }
    }
    filtered_kv.emplace_back("", "");

    for (const string& key : items_keys) {
        auto it = config.find(key);
        if (it != config.end()) {
            filtered_kv.emplace_back(key, it->second);
        }
    }

    int items_num = 0;
    auto items_num_it = config.find("items_num");
    if (items_num_it != config.end()) {
        try {
            items_num = stoi(items_num_it->second);
        }
        catch (...) {
            items_num = 0;
        }
    }
    string item_prefix;
    if (cmd_style == "pipe") {
        item_prefix = "item_gname_";
    }
    else if (cmd_style == "redirection") {
        item_prefix = "item_fname_";
    }
    else if (cmd_style == "main_with_arguments") {
        item_prefix = "item_args_";
    }
    else {
        item_prefix = "";
    }

    if (items_num > 0 && cmd_style != "normal") {
        for (int i = 1; i <= items_num; i++) {
            string item_key = "item_name_" + to_string(i);
            string item_val = EMPTY_STR;

            if (!item_prefix.empty()) {
                string old_key = item_prefix + to_string(i);
                auto it_old = config.find(old_key);
                if (it_old != config.end()) {
                    if (old_key.find("item_args_") == 0) {
                        // item_args 直接使用原始值，不处理[]
                        item_val = it_old->second;
                    }
                    else {
                        item_val = normalize_brackets(it_old->second);
                    }
                }
            }

            if (item_prefix != "item_args_" && item_val.empty()) {
                auto it_name = config.find(item_key);
                if (it_name != config.end()) {
                    item_val = it_name->second;
                }
            }
            filtered_kv.emplace_back(item_key, item_val);
        }
    }
    return filtered_kv;
}

void print_database_group(config_file_tools& cfg) {
    string db_group = "[数据库]";
    map<string, string> db_config;
    process_include(cfg, db_group, db_group, db_config);

    vector<string> raw_items;
    int item_cnt = cfg.get_all_item(db_group, raw_items, false);
    if (item_cnt <= 0) return;

    vector<pair<string, string>> db_kv;
    for (const string& raw_line : raw_items) {
        string line = raw_line;
        size_t comment_pos = min({ line.find("//"), line.find("#"), line.find(";") });
        if (comment_pos != string::npos) line.erase(comment_pos);
        trim(line);
        if (line.empty()) continue;

        size_t equal_pos = line.find("=");
        if (equal_pos == string::npos) continue;

        string key = line.substr(0, equal_pos);
        string value = line.substr(equal_pos + 1);
        trim(key);
        trim(value);

        if (!key.empty() && key != "db_passwd") {
            db_kv.emplace_back(key, value);
        }
    }

    if (db_kv.empty()) return;

    size_t max_key_length = 0;
    for (const auto& kv : db_kv) {
        if (!kv.first.empty()) {
            max_key_length = max(max_key_length, kv.first.length());
        }
    }

    cout << "" << db_group << "：" << endl;
    const string indent = "  ";
    const int key_padding = 0;
    const string equal_str = " =";

    for (const auto& kv : db_kv) {
        if (kv.first.empty()) {
            cout << endl;
            continue;
        }

        string value = kv.second;
        cout << indent
            << left << setw(max_key_length + key_padding) << kv.first
            << equal_str
            << (value.empty() ? "" : " " + value) << endl;
    }
    cout << endl;
}
bool file_or_dir_exists(const string& path) {
    if (path.empty()) {
        return false;
    }

    struct stat file_stat;
    if (stat(path.c_str(), &file_stat) == -1) {
        return false;
    }
    return ((file_stat.st_mode & _S_IFDIR) == _S_IFDIR) ||
        ((file_stat.st_mode & _S_IFREG) == _S_IFREG);
}
int check_config_validity(config_file_tools& cfg, const map<string, string>& config, const string& group_name, const bool fu,const bool is_check_only,int recursion_count) {
    //cout <<"最终的"<< recursion_count << endl;
    string exe_style = "none";
    auto exe_style_it = config.find("exe_style");
    if (exe_style_it != config.end()) exe_style = exe_style_it->second;
    trim(exe_style);

    string cmd_style = "normal";
    auto cmd_style_it = config.find("cmd_style");
    if (cmd_style_it != config.end()) cmd_style = cmd_style_it->second;
    trim(cmd_style);

    string name_list = "";
    auto name_list_it = config.find("name_list");
    if (name_list_it != config.end()) name_list = name_list_it->second;
    trim(name_list);

    vector<string> required_keys = { "demo_exe_name", "max_output_len", "timeout", "tc_trim",
                                  "tc_lineskip", "tc_lineoffset", "tc_ignoreblank",
                                  "tc_not_ignore_linefeed", "tc_maxdiff", "tc_maxline",
                                  "tc_display", "items_num", "items_begin", "items_end" };
    //cout << endl;
    //cout << is_child_group(cfg, group_name) << "   " << fu << endl;
    //cout << endl;
    for (const string& key : required_keys) {
        if (config.find(key) == config.end() && (recursion_count == -1)) {
                cout << endl;
            cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
            cout << group_name << "缺少必填参数：" << key << endl;
            return -1;
        }
    }

    if (exe_style != "none" && exe_style != "single" && exe_style != "multi" && (recursion_count == -1)) {
            cout << endl;
        cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
        cout << group_name << "exe_style取值非法（仅支持none/single/multi）：" << exe_style << endl;
        return -1;
    }

    vector<string> valid_cmd_styles = { "normal", "pipe", "redirection", "main_with_arguments" };
    if (find(valid_cmd_styles.begin(), valid_cmd_styles.end(), cmd_style) == valid_cmd_styles.end() && (recursion_count == -1)) {
            cout << endl;
        cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
        cout << group_name << "cmd_style取值非法：" << cmd_style << endl;
        return -1;
    }

    int items_num = 0, items_begin = 0, items_end = 0;
    try {
        items_num = stoi(config.at("items_num"));
        items_begin = stoi(config.at("items_begin"));
        items_end = stoi(config.at("items_end"));
    }
    catch (...) {
        if (recursion_count == -1) {
                cout << endl;
            cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
            cout << group_name << "items_num/items_begin/items_end必须为数字" << endl;
            return -1;
        }
    }
    if ((items_num < 1 || items_num > 1024 || items_begin < 1 || items_end > items_num || items_begin > items_end)
        && (recursion_count == -1)) {
            cout << endl;
        cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
        cout << group_name << "items参数非法（1≤begin≤end≤1024）：num=" << items_num << ", begin=" << items_begin << ", end=" << items_end << endl;
        return -1;
    }

    vector<string> valid_tc_trim = { "none", "left", "right", "all" };
    string tc_trim = config.at("tc_trim");
    trim(tc_trim);
    if (find(valid_tc_trim.begin(), valid_tc_trim.end(), tc_trim) == valid_tc_trim.end() && (recursion_count == -1)) {
            cout << endl;
        cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
        cout << group_name << "tc_trim取值非法（仅支持none/left/right/all）：" << tc_trim << endl;
        return -1;
    }

    if (exe_style == "single") {
        if ((config.find("single_exe_dirname") == config.end() || config.find("stu_exe_name") == config.end())
            && (recursion_count == -1)) {
                cout << endl;
            cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
            cout << group_name << "exe_style=single时，必须配置single_exe_dirname和stu_exe_name" << endl;
            return -1;
        }
        string single_dir = config.at("single_exe_dirname");
        if (!file_or_dir_exists(single_dir) && (recursion_count == -1)) {
                cout << endl;
            cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
            cout << group_name << "single_exe_dirname目录不存在：" << single_dir << endl;
            return -1;
        }
    }
    else if (exe_style == "multi") {
        vector<string> multi_keys = { "multi_exe_main_dirname", "multi_exe_sub_dirname", "stu_exe_name" };
        for (const string& key : multi_keys) {
            if (config.find(key) == config.end() && (recursion_count == -1)) {
                    cout << endl;
                cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
                cout << group_name << "exe_style=multi时，必须配置" << key << endl;
                return -1;
            }
        }
        string multi_main_dir = config.at("multi_exe_main_dirname");
        if (!file_or_dir_exists(multi_main_dir) && (recursion_count == -1)) {
                cout << endl;
            cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
            cout << group_name << "multi_exe_main_dirname目录不存在：" << multi_main_dir << endl;
            return -1;
        }
    }

    if (cmd_style == "pipe") {
        vector<string> pipe_keys = { "pipe_get_input_data_exe_name", "pipe_data_file" };
        string pipe_data_file_path;
        for (const string& key : pipe_keys) {
            if (config.find(key) == config.end() && (recursion_count == -1)) {
                if (!is_check_only)
                    cout << endl;
                cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
                cout << group_name << "cmd_style=pipe时，必须配置" << key << endl;
                return -1;
            }
            if (!file_or_dir_exists(config.at(key)) && (recursion_count == -1)) {
                if (!is_check_only)
                    cout << endl;
                cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
                cout << group_name << key << "文件不存在：" << config.at(key) << endl;
                return -1;
            }
            if (key == "pipe_data_file") {
                pipe_data_file_path = config.at(key);
            }
        }
        set<string> pipe_data_groups;
        ifstream pipe_data_file(pipe_data_file_path);
        if (!pipe_data_file.is_open() && (recursion_count == -1)) {
            if (!is_check_only)
                cout << endl;
            cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
            cout << group_name << "无法打开pipe_data_file文件：" << pipe_data_file_path << endl;
            return -1;
        }
        string line;
        while (getline(pipe_data_file, line)) {
            trim(line);
            if (line.empty() || line.front() == '#' || line.front() == ';') {
                continue;
            }
            string normalized_group;
            if (cmd_style == "main_with_arguments") {
                // item_args 直接输出原始值，不加[]
                normalized_group = line;
            }
            else {
                normalized_group = normalize_brackets(line);
            }
            if (!normalized_group.empty()) {
                pipe_data_groups.insert(normalized_group);
            }
        }
        pipe_data_file.close();
        for (int i = 1; i <= items_num; i++) {
            string item_key = "item_gname_" + to_string(i);
            string item_val;
            string target_group = group_name;
            if (target_group.front() != '[' || target_group.back() != ']') {
                target_group = "[" + target_group + "]";
            }
            int ret = cfg.item_get_raw(target_group, item_key, item_val, false, false);
            if (ret == 0) {
                ret = cfg.item_get_raw(target_group, item_key, item_val, true, true);
            }
            if (ret == 0) {
                auto it = config.find(item_key);
                if (it == config.end() && (recursion_count == -1)) {
                    if (!is_check_only)
                        cout << endl;
                    cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
                    cout << group_name << "cmd_style=pipe时，缺少item_gname_" << i << endl;
                    return -1;
                }
                else if (it != config.end()) {
                    item_val = it->second;
                }
            }
            trim(item_val);
            if (!item_val.empty() && (recursion_count == -1)) {
                string normalized_item_val;
                if (cmd_style == "main_with_arguments") {
                    // item_args 直接输出原始值，不加[]
                    normalized_item_val = item_val;
                }
                else {
                    normalized_item_val = normalize_brackets(item_val);
                }
                if (pipe_data_groups.find(normalized_item_val) == pipe_data_groups.end()) {
                    if (!is_check_only)
                        cout << endl;
                    cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
                    cout << group_name << "cmd_style=pipe时，item_gname_" << i << "指定的组名不存在于pipe_data_file中：" << endl;
                    return -1;
                }
            }
        }
    }
    else if (cmd_style == "redirection") {
        if (config.find("redirection_data_dirname") == config.end() && (recursion_count == -1)) {
            if (!is_check_only)
                cout << endl;
            cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
            cout << group_name << "cmd_style=redirection时，必须配置redirection_data_dirname" << endl;
            return -1;
        }
        string redirect_dir = config.at("redirection_data_dirname");
        if (!file_or_dir_exists(redirect_dir) && (recursion_count == -1)) {
            if (!is_check_only)
                cout << endl;
            cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
            cout << group_name << "redirection_data_dirname目录不存在：" << redirect_dir << endl;
            return -1;
        }
        for (int i = 1; i <= items_num; i++) {
            string item_key = "item_fname_" + to_string(i);
            string item_val;
            string target_group = group_name;
            if (target_group.front() != '[' || target_group.back() != ']') {
                target_group = "[" + target_group + "]";
            }
            int ret = cfg.item_get_raw(target_group, item_key, item_val, false, false);
            if (ret == 0) {
                ret = cfg.item_get_raw(target_group, item_key, item_val, true, true);
            }
            if (ret == 0) {
                auto it = config.find(item_key);
                if (it == config.end() && (recursion_count == -1)) {
                    if (!is_check_only)
                        cout << endl;
                    cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
                    cout << group_name << "cmd_style=redirection时，缺少item_fname_" << i << endl;
                    return -1;
                }
                else if (it != config.end()) {
                    item_val = it->second;
                }
            }
            trim(item_val);
            if (!item_val.empty() && (recursion_count == -1)) {
                string full_file_path = redirect_dir;
                if (full_file_path.back() != '\\' && full_file_path.back() != '/') {
                    full_file_path += "\\";
                }
                full_file_path += item_val;
                if (!file_or_dir_exists(full_file_path)) {
                    if (!is_check_only)
                        cout << endl;
                    cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
                    cout << group_name << "cmd_style=redirection时，item_fname_" << i << "指定的文件不存在：" << full_file_path << endl;
                    return -1;
                }
            }
        }
    }
    else if (cmd_style == "main_with_arguments") {
        for (int i = 1; i <= items_num; i++) {
            string item_key = "item_args_" + to_string(i);
            string item_val;
            string target_group = group_name;
            if (target_group.front() != '[' || target_group.back() != ']') {
                target_group = "[" + target_group + "]";
            }
            int ret = cfg.item_get_raw(target_group, item_key, item_val, false, false);
            if (ret == 0) {
                ret = cfg.item_get_raw(target_group, item_key, item_val, true, true);
            }
            if (ret == 0) {
                auto it = config.find(item_key);
                if (it == config.end() && (recursion_count == -1)) {
                    if (!is_check_only)
                        cout << endl;
                    cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
                    cout << group_name << "cmd_style=main_with_arguments时，缺少item_args_" << i << endl;
                    return -1;
                }
            }
        }
    }

    string demo_exe = config.at("demo_exe_name");
    if (!file_or_dir_exists(demo_exe) && (recursion_count == -1)) {
        if (!is_check_only)
            cout << endl;
        cout << "[--严重错误--] 配置文件存在下列的错误：" << endl;
        cout << group_name << "demo_exe_name文件不存在：" << demo_exe << endl;
        return -1;
    }

    return 0;
}
string get_parent_exe_style(config_file_tools& cfg, const string& child_group) {
    string parent_group = get_parent_group(cfg, child_group);
    if (parent_group.empty()) {
        return "";
    }

    map<string, string> parent_config;
    process_include(cfg, parent_group, parent_group, parent_config);
    auto it = parent_config.find("exe_style");
    if (it != parent_config.end()) {
        string val = it->second;
        trim(val);
        return val;
    }
    return "";
}
string generate_result_filename(const map<string, string>& config) {
    time_t now = time(nullptr);
    tm tm = *localtime(&now);
    char time_buf[32];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d-%H-%M-%S", &tm);

    string exe_style = config.at("exe_style");
    string cmd_style = config.at("cmd_style");
    string name_list_type = config.at("name_list") == "database" ? "database" : "txt";
    string stu_exe_name = config.at("stu_exe_name");

    replace(stu_exe_name.begin(), stu_exe_name.end(), '\\', '-');
    replace(stu_exe_name.begin(), stu_exe_name.end(), '/', '-');

    return "check-result-2353986-" + string(time_buf) + "-" + exe_style + "-" + cmd_style + "-" + name_list_type + "-" + stu_exe_name + ".xls";
}
string get_current_time() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buf[20];
    sprintf(buf, "%04d-%02d-%02d %02d:%02d:%02d",
        1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday,
        ltm->tm_hour, ltm->tm_min, ltm->tm_sec);
    return string(buf);
}
string get_current_time1() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buf[20];
    sprintf(buf, "%04d-%02d-%02d-%02d-%02d-%02d",
        1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday,
        ltm->tm_hour, ltm->tm_min, ltm->tm_sec);
    return string(buf);
}