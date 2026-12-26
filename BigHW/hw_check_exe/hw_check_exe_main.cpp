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
#include "../include/txt_compare.h"
#include "../include/test_exe_running.h"
#include "../include/class_aat.h"
#include "../include/cmd_console_tools.h"
#include "../include/class_cft.h" 
#include "../include_mariadb_x86/mysql/mysql.h"
#include "hw_check_exe.h"
using namespace std;

class ExeRunner {
private:
    CheckExec_Errno last_errno_;
    int timeout_;
    int max_output_len_;

    std::string get_exec_name(const std::string& path, const bool de) {
        size_t pos = path.find_last_of("/\\");
        std::string name = (pos == std::string::npos) ? path : path.substr(pos + 1);
        if (de) {
            std::cout << "[调试] 从路径提取文件名 - 原路径: " << path << ", 提取结果: " << name << std::endl;
        }
        return name;
    }

    std::vector<std::string> split(const std::string& s, const std::string& delimiter, const bool de) {
        std::vector<std::string> res;
        size_t pos = 0;
        std::string temp = s;
        while ((pos = temp.find(delimiter)) != std::string::npos) {
            res.push_back(temp.substr(0, pos));
            temp.erase(0, pos + delimiter.length());
        }
        res.push_back(temp);
        if (de) {
            std::cout << "[调试] 字符串分割 - 原始字符串: " << s << ", 分割符: " << delimiter
                << ", 分割结果数量: " << res.size() << std::endl;
        }
        return res;
    }

public:
    ExeRunner(int timeout, int max_output_len)
        : timeout_(timeout), max_output_len_(max_output_len), last_errno_(CheckExec_Errno::ok) {
        //std::cout << "[调试] ExeRunner初始化 - 超时时间: " << timeout_
            //<< "ms, 最大输出长度: " << max_output_len_ << std::endl;
    }

    CheckExec_Errno get_last_errno() const {
        return last_errno_;
    }

    std::string run(
        const std::string& exe_path,
        const std::string& cmd_style,
        const std::string& input_param,
        const bool de
    ) {
        last_errno_ = CheckExec_Errno::ok;
        if (de) {
            std::cout << "[调试] 开始执行run方法 - exe路径: " << exe_path
                << ", 命令风格: " << cmd_style << std::endl;
        }
        std::string full_cmd;
        std::string exec_name = get_exec_name(exe_path, de);
        if (de) {
            std::cout << "[调试] 提取的执行文件名: " << exec_name << std::endl;
        }
        if (cmd_style == "normal") {
            full_cmd = exe_path;
            if (de) {
                std::cout << "[调试] normal风格命令: " << full_cmd << std::endl;
            }
        }
        else if (cmd_style == "pipe") {
            std::vector<std::string> params = split(input_param, "|", de);
            if (de) {
                std::cout << "[调试] pipe参数分割结果，共" << params.size() << "部分" << std::endl;
            }
            if (params.size() < 3) {
                std::string err = "pipe参数格式错误（需传入get_input_data路径|数据文件|item）";
                std::cout << "[--严重错误--] " << err << std::endl;
                return err;
            }
            full_cmd = params[0] + " \"" + params[1] + "\" \"" + params[2] + "\" | " + exe_path;
            if (de) {
                std::cout << "[调试] pipe风格命令: " << full_cmd << std::endl;
            }
        }
        else if (cmd_style == "redirection") {
            full_cmd = exe_path + " < \"" + input_param + "\"";
            if (de) {
                std::cout << "[调试] redirection风格命令: " << full_cmd << std::endl;
            }
        }
        else if (cmd_style == "main_with_arguments") {
            full_cmd = exe_path + " " + input_param;
            if (de) {
                std::cout << "[调试] main_with_arguments风格命令: " << full_cmd << std::endl;
            }
        }
        else {
            std::string err = "不支持的cmd_style：" + cmd_style;
            std::cout << "[--严重错误--] " << err << std::endl;
            return err;
        }

        if (de) {
            std::cout << "[调试] 创建st_CheckExec实例，准备执行命令" << std::endl;
        }
        st_CheckExec checker(full_cmd, exec_name, max_output_len_, timeout_);
        if (de) {
            std::cout << "[调试] 开始执行命令，进入running()方法" << std::endl;
        }
        int result = checker.running();

        last_errno_ = checker.get_errno();
        if (de) {
            std::cout << "[调试] running()方法返回值: " << result
                << ", 错误码: " << static_cast<int>(last_errno_) << std::endl;
        }
        if (result != 0 && last_errno_ == CheckExec_Errno::ok) {
            if (de) {
                std::cout << "[--严重错误--] running返回非0但错误码为ok，标记为未知错误（错误码8）" << std::endl;
            }
        }

        if (result == 0 && last_errno_ == CheckExec_Errno::ok) {
            if (de) {
                std::cout << "[调试] 命令执行成功，输出长度: " << checker.msg.str().length() << std::endl;
            }
            return checker.msg.str();
        }
        else {
            if (de) {
                std::cout << "[--严重错误--] 命令执行失败，错误码：" << static_cast<int>(last_errno_) << std::endl;
            }
            return checker.msg.str();
        }
    }
};

std::string format_item_num(int num) {
    char buf[4];
    snprintf(buf, sizeof(buf), "%02d", num);
    return std::string(buf);
}

enum OPT_ARGS {
    OPT_HELP = 0,
    OPT_DEBUG = 1,
    OPT_CHECKNAME = 2,
    OPT_CHECKCFG_ONLY = 3,
    OPT_CFG_FILE = 4
};

static void usage(const char* const full_procname, args_analyse_tools args[])
{
    const int offset_len = 7;
    const char* procname = strrchr(full_procname, '\\');
    if (procname == NULL)
        procname = full_procname;
    cout << endl;
    cout << procname << " Version : V2025.12.23" << endl;
    cout << endl;
    cout << "args_list:" << endl;
    args_analyse_print(args);
    cout << "Usage:" << procname << " --必选项 | --可选项(出现次数不限)" << endl;
    cout << endl;
    cout << "必选项：指定操作" << endl;
    cout << "   --checkname : 需要检查的项目名(配置文件的组名)" << endl;
    cout << endl;
    cout << "必选项[--checkname]的可选参数：" << endl;
    cout << "   --checkcfg_only : 仅打印配置文件检查结果" << endl;
    cout << endl;
    cout << "可选项：指定操作(任选0~n个)" << endl;
    cout << "   --help    : 打印帮助信息" << endl;
    cout << "   --debug   : 设置Debug等级(可设等级 : warn/info/debug/trace，后项均包含前项，例：info必然包含warn信息)" << endl;
    cout << "                   fatal : 致命错误(不能设置，已打开)" << endl;
    cout << "                   error : 程序异常错误(不能设置，已打开)" << endl;
    cout << "                   warn  : 提示潜在问题，但不影响程序运行(默认项)" << endl;
    cout << "                   info  : 记录程序运行状态信息" << endl;
    cout << "                   debug : 打印程序调试过程中的详细信息(打开后会影响程序执行速度，仅建议Debug时使用)" << endl;
    cout << "                   trace : 比debug更详细的调试信息(打开后会影响程序执行速度，仅建议Debug时使用)" << endl;
    cout << "   --cfgfile : 指定配置文件" << endl << endl;
    cout << "e.g.  :" << endl;
    cout << setw(offset_len) << ' ' << procname << " --checkname 3-b3                 : 按配置文件[3-b3]组的设定检查exe的运行结果" << endl;
    cout << setw(offset_len) << ' ' << procname << " --checkname 3-b3 --checkcfg_only : 检查配置文件[3-b3]组的设定是否正确" << endl;
    cout << setw(offset_len) << ' ' << procname << " --checkname 3-b3 --debug trace   : 按配置文件[3-b3]组的设定检查exe的运行结果，打印所有调试信息" << endl;
    cout << endl << endl;

    cerr << "==============" << endl;
    cerr << "错误提示信息：" << endl;
    cerr << "==============" << endl;
    cerr << "参数[--checkname]必须选择" << endl;
    cerr << endl << endl;
}

set<string> printed_groups;
void fill_item_names_from_cfg(config_file_tools& cfg, const string& group_name, const string& cmd_style, int items_num, map<string, string>& final_config, const bool de) {
    if (cmd_style == "normal") {
        if (de) {
            cout << "[调试] cmd_style=normal，无需读取item_fname/item_gname/item_args配置" << endl;
        }
        return;
    }
    if (items_num <= 0) return;

    string std_group = group_name;
    if (std_group.front() != '[' || std_group.back() != ']') {
        std_group = "[" + std_group + "]";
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

    for (int i = 1; i <= items_num; i++) {
        string item_name_key = "item_name_" + to_string(i);
        string item_val = "";

        if (!item_prefix.empty()) {
            string old_key = item_prefix + to_string(i);
            auto it_old = final_config.find(old_key);
            if (it_old != final_config.end()) {
                if (old_key.find("item_args_") == 0) {
                    item_val = it_old->second;
                }
                else {
                    item_val = normalize_brackets(it_old->second);
                }
                if (de) {
                    cout << "[调试] 从final_config读取原始key：" << old_key << " = " << item_val << endl;
                }
            }
            else {
                int ret = cfg.item_get_raw(std_group, old_key, item_val, false, false);
                if (ret == 0) {
                    ret = cfg.item_get_raw(std_group, old_key, item_val, true, true);
                }
                trim(item_val);
                if (de) {
                    if (item_val.empty()) {
                        cout << "[调试] cfg中原始key " << old_key << " 为空" << endl;
                    }
                    else {
                        cout << "[调试] 从cfg读取原始key：" << old_key << " = " << item_val << endl;
                    }
                }
            }
        }
        if (item_prefix != "item_args_" && item_val.empty()) {
            auto it_name = final_config.find(item_name_key);
            if (it_name != final_config.end()) {
                item_val = it_name->second;
                if (de) {
                    cout << "[调试] 从final_config读取item_name：" << item_name_key << " = " << item_val << endl;
                }
            }
            else {
                int ret = cfg.item_get_raw(std_group, item_name_key, item_val, false, false);
                if (ret == 0) {
                    ret = cfg.item_get_raw(std_group, item_name_key, item_val, true, true);
                }
                trim(item_val);
                if (de) {
                    if (item_val.empty()) {
                        cout << "[调试] cfg中item_name_" << i << " 为空" << endl;
                    }
                    else {
                        cout << "[调试] 从cfg读取item_name：" << item_name_key << " = " << item_val << endl;
                    }
                }
            }
        }

        if (!item_val.empty()) {
            final_config[item_name_key] = item_val;
            if (de) {
                cout << "[调试] 填充final_config：" << item_name_key << " = " << item_val << endl;
            }
        }
        else {
            if (de) {
                cout << "[调试] item_name_" << i << " 无有效值，不填充" << endl;
            }
        }
    }
}
map<string, string> print_single_group(config_file_tools& cfg, const string& group_name, bool is_checkcfg_only = false, bool fu = true, bool de = false,int recursion_count = 0) {

    string std_group_name = group_name;
    if (std_group_name.front() != '[' || std_group_name.back() != ']') {
        std_group_name = "[" + std_group_name + "]";
    }

    if (printed_groups.count(std_group_name)) {
        return {};
    }
    printed_groups.insert(std_group_name);

    if (!cfg.is_read_succeeded()) {
        cout << endl;
        cout << "[--严重错误--]无法打开配置文件[hw_check_exe.cfg]" << endl;
        cout << endl;
        return {};
    }

    vector<string> all_groups;
    cfg.get_all_group(all_groups);
    bool group_exists = false;
    for (const string& g : all_groups) {
        string temp_g = g;
        trim(temp_g);
        if (temp_g == std_group_name) {
            group_exists = true;
            break;
        }
    }
    if (!group_exists) {
        cout << endl;
        cout << "[--严重错误--]配置文件[hw_check_exe.cfg]中的组[" << std_group_name << "]不存在/为空" << endl;
        cout << endl;
        return {};
    }

    map<string, string> final_config;
    process_include(cfg, std_group_name, std_group_name, final_config);
    if (de) {
        std::cout << "[调试] 配置处理完成，共" << final_config.size() << "项配置" << std::endl;
    }

    string cmd_style_temp = final_config["cmd_style"];
    trim(cmd_style_temp);
    int items_num_temp = std::stoi(final_config.at("items_num"));

    fill_item_names_from_cfg(cfg, std_group_name, cmd_style_temp, items_num_temp, final_config, de);

    if (de) {
        cout << "[调试] 填充后final_config中的item_name配置：" << endl;
        for (int i = 1; i <= items_num_temp; i++) {
            string key = "item_name_" + to_string(i);
            auto it = final_config.find(key);
            if (it != final_config.end()) {
                cout << "[调试] " << key << " = " << it->second << endl;
            }
            else {
                cout << "[调试] " << key << " 仍不存在" << endl;
            }
        }
    }

    bool is_child = is_child_group(cfg,std_group_name);
    string name_list_val = "";
    auto name_list_it = final_config.find("name_list");
    if (name_list_it != final_config.end()) {
        name_list_val = name_list_it->second;
        trim(name_list_val);
    }
    int items_num = 0;
    auto items_num_it = final_config.find("items_num");
    if (items_num_it != final_config.end()) {
        try {
            items_num = stoi(items_num_it->second);
        }
        catch (...) {
            items_num = 0;
        }
    }
    string cmd_style = final_config["cmd_style"];
    trim(cmd_style);
    generate_item_names(std_group_name, cmd_style, items_num, final_config, de);

    vector<pair<string, string>> key_value_pairs = filter_config(cfg,final_config, std_group_name);
    size_t max_key_length = 0;
    for (const auto& kv : key_value_pairs) {
        if (!kv.first.empty()) {
            max_key_length = max(max_key_length, kv.first.length());
        }
    }
    if (is_checkcfg_only) {
        cout << endl;
        cout << "====================================================================================================" << endl;
        cout << std_group_name << "配置信息如下：" << endl;
        cout << "====================================================================================================" << endl;
        string child_exe_style = final_config["exe_style"];
        trim(child_exe_style);
        string parent_exe_style = get_parent_exe_style(cfg, std_group_name);
        trim(parent_exe_style);
        if (name_list_val == "database" &&
            child_exe_style != "none") {
            print_database_group(cfg);
        }
        cout << std_group_name << "：" << endl;
        const string indent = "  ";
        const int key_padding = 0;
        const string equal_str = " =";

        for (const auto& kv : key_value_pairs) {
            if (kv.first.empty()) {
                cout << endl;
                continue;
            }

            string value = kv.second;
            if ((kv.first == "redirection_data_dirname" || kv.first == "single_exe_dirname") && !value.empty() && value.back() != '\\') {
                value += "\\";
            }
            if (kv.first == "multi_exe_main_dirname" || kv.first == "multi_exe_sub_dirname") {
                while (!value.empty() && value.back() == '\\') {
                    value.pop_back();
                }
                value += "\\";
            }
            cout << indent
                << left << setw(max_key_length + key_padding) << kv.first
                << equal_str
                << (" " + value) << endl;
        }

        cout << "====================================================================================================" << endl;
    }
    if (is_checkcfg_only) {
        cout << endl;
    }
    //cout << "传入的" << recursion_count << endl;
    int valid_ret = check_config_validity(cfg, final_config, std_group_name, fu, is_checkcfg_only, recursion_count);
    if (valid_ret != 0) {
        return {};
    }
    //if (is_checkcfg_only && ((is_child_group(cfg,std_group_name) || fu == false))) {
        //cout << "在这里推出的" << endl;
        //exit(-1);
    //}

    return final_config;
}
map<string, string> check_config_group(config_file_tools& cfg, const string& group_name, bool is_checkcfg_only = false, bool fu = true, bool de = false, int recursion_count = 0) {
    printed_groups.clear();
    map<string, string> final_config;

    string std_current_group = group_name;
    if (std_current_group.front() != '[' || std_current_group.back() != ']') {
        std_current_group = "[" + std_current_group + "]";
    }
    recursion_count--;
    if (de) {
    cout << "[调试] 进入递归，当前计数：" << recursion_count << "，处理组：" << std_current_group << endl;
    }
    //if (has_hierarchy(std_current_group)) {
    string parent_group = get_parent_group(cfg, std_current_group);
    while (!parent_group.empty()) {
        auto parent_config = check_config_group(cfg, parent_group, is_checkcfg_only, fu, de, recursion_count);
        if (parent_config.empty()) return {};
        parent_group = "";
    }
    //}

    final_config = print_single_group(cfg, group_name, is_checkcfg_only, fu, de,recursion_count);
    recursion_count++;
    if (de) {
    cout << "[调试] 退出当前组，计数恢复为：" << recursion_count << endl;
    }
    if (recursion_count == 0&&is_checkcfg_only) {
        //cout << "我在这里退出啦" << endl;
        exit(-1);
    }
    return final_config;
}
struct Student {
    string cno;
    string sno;
    string sname;
    string exe_path;
    bool has_exe;
};
map<string, string> get_database_config(config_file_tools& cfg) {
    map<string, string> db_config;
    string db_group = "[数据库]";
    process_include(cfg, db_group, db_group, db_config);
    return db_config;
}
void run_demo_and_count(
    const map<string, string>& final_config,
    ExeRunner& runner,
    vector<string>& demo_outputs,
    int& demo_success_run,
    int& demo_timer_create_fail,
    int& demo_pipe_open_fail,
    int& demo_timer_start_fail,
    int& demo_timeout,
    int& demo_output_exceed,
    int& demo_dead_loop,
    bool de
) {
    demo_success_run = 0;
    demo_timer_create_fail = 0;
    demo_pipe_open_fail = 0;
    demo_timer_start_fail = 0;
    demo_timeout = 0;
    demo_output_exceed = 0;
    demo_dead_loop = 0;

    string demo_exe_path = final_config.at("demo_exe_name");
    string cmd_style = final_config.at("cmd_style");
    int items_begin = std::stoi(final_config.at("items_begin"));
    int items_end = std::stoi(final_config.at("items_end"));

    for (int i = items_begin; i <= items_end; ++i) {
        std::string input_param;
        std::string item_name_key = "item_name_" + std::to_string(i);
        std::string item_name = final_config.at(item_name_key);

        if (cmd_style == "pipe") {
            std::string get_input_exe = final_config.at("pipe_get_input_data_exe_name");
            std::string data_file = final_config.at("pipe_data_file");
            input_param = get_input_exe + "|" + data_file + "|" + item_name;
        }
        else if (cmd_style == "redirection") {
            std::string data_dir = final_config.at("redirection_data_dirname");
            input_param = data_dir + "\\" + item_name;
        }
        else if (cmd_style == "main_with_arguments") {
            input_param = item_name;
        }
        else {
            input_param = "";
        }

        if (de) {
            std::cout << "[调试] 执行参考程序第" << i << "组测试" << std::endl;
        }

        demo_outputs[i] = runner.run(demo_exe_path, cmd_style, input_param, de);
        CheckExec_Errno exec_err = runner.get_last_errno();
        int err_code = static_cast<int>(exec_err);

        bool is_exec_fail = (err_code != 0);
        bool is_output_exceed = (err_code == 5);
        bool is_timeout = (err_code == 4);
        bool is_dead_loop = (err_code == 6);
        bool is_timer_create_fail = (err_code == 1);
        bool is_pipe_open_fail = (err_code == 2);
        bool is_timer_start_fail = (err_code == 3);

        if (is_exec_fail) {
            if (is_timer_create_fail) demo_timer_create_fail++;
            if (is_pipe_open_fail) demo_pipe_open_fail++;
            if (is_timer_start_fail) demo_timer_start_fail++;
            if (is_timeout) demo_timeout++;
            if (is_output_exceed) demo_output_exceed++;
            if (is_dead_loop) demo_dead_loop++;

            if (de) {
                std::cout << "[调试] 参考程序第" << i << "组执行失败，错误码：" << err_code << endl;
            }
        }
        else {
            demo_success_run++;
            if (de) {
                std::cout << "[调试] 参考程序第" << i << "组执行成功" << endl;
            }
        }
    }
}
vector<Student> load_student_list(const map<string, string>& target_config, config_file_tools& cfg, const bool de) {
    vector<Student> students;
    string name_list_type;
    string demo_exe_path = "";
    if (target_config.count("demo_exe_name")) {
        demo_exe_path = target_config.at("demo_exe_name");
        trim(demo_exe_path);
    }
    bool demo_exe_exists = !demo_exe_path.empty() && file_or_dir_exists(demo_exe_path);
    if (!demo_exe_exists) {
        cout << "[--严重错误--] 参考程序路径无效或不存在：" << demo_exe_path << endl;
    }
    string exe_style = "none";
    if (target_config.count("exe_style")) {
        exe_style = target_config.at("exe_style");
        trim(exe_style);
    }
    int test_case_success = 0;      
    int demo_timer_create_fail = 0;  
    int demo_pipe_open_fail = 0;  
    int demo_timer_start_fail = 0; 
    int demo_timeout = 0;  
    int demo_output_exceed = 0;
    int demo_dead_loop = 0;
    int items_num = 0;
    if (target_config.count("items_num")) {
        try {
            items_num = stoi(target_config.at("items_num"));
            if (items_num <= 0) {
                cout << "[--严重错误--] items_num配置为" << items_num << "（无效值），使用默认值32" << endl;
                items_num = 32;
            }
        }
        catch (...) {
            cout << "[--严重错误--] items_num配置无效（非数字），使用默认值32" << endl;
            items_num = 32;
        }
    }
    else {
        cout << "[--严重错误--] 配置文件中未找到items_num，使用默认值32" << endl;
        items_num = 32;
    }
    
        int timeout = std::stoi(target_config.at("timeout"));
        int max_output_len = std::stoi(target_config.at("max_output_len"));
        ExeRunner runner(timeout, max_output_len);
        vector<string> demo_outputs(items_num + 1);

        run_demo_and_count(
            target_config, runner, demo_outputs,
            test_case_success, demo_timer_create_fail, demo_pipe_open_fail,
            demo_timer_start_fail, demo_timeout, demo_output_exceed, demo_dead_loop,
            de
        );
   if (exe_style == "none" && demo_exe_exists) {
        string start_time = get_current_time();
        string end_time = get_current_time();
        cout << get_current_time() << " 参考答案生成情况" << endl;
        cout << "======================================================================" << endl;
        cout << "参考exe文件：" << demo_exe_path << endl;
        cout << "测试运行情况：";
        if (test_case_success != 0) {
            cout << "正确运行=" << test_case_success << " ";
        }
        if (demo_timer_create_fail != 0) {
            cout << "定时器创建失败=" << demo_timer_create_fail << " ";
        }
        if (demo_pipe_open_fail != 0) {
            cout << "管道方式打开失败=" << demo_pipe_open_fail << " ";
        }
        if (demo_timer_start_fail != 0) {
            cout << "启动定时器失败=" << demo_timer_start_fail << " ";
        }
        if (demo_timeout != 0) {
            cout << "超时=" << demo_timeout << " ";
        }
        if (demo_output_exceed != 0) {
            cout << "超过输出上限=" << demo_output_exceed << " ";
        }
        if (demo_dead_loop != 0) {
            cout << "死循环=" << demo_dead_loop << " ";
        }
        cout << endl;
        cout << "时间：" << start_time << " - " << end_time << endl;
        cout << "======================================================================\n" << endl;
        exit(-1);
    }
    try {
        name_list_type = target_config.at("name_list");
        trim(name_list_type);
        if (name_list_type.empty()) {
            throw runtime_error("配置项name_list为空");
        }
    }
    catch (const out_of_range& e) {
        cout << "[--严重错误--] 配置文件中未找到name_list配置项:" << e.what() << endl;
        return students;
    }
    catch (const exception& e) {
        cout << "[--严重错误--] name_list配置异常：" << e.what() << endl;
        return students;
    }

    if (de) {
        cout << "[调试] 当前exe_style：" << exe_style << endl;
        cout << "[调试] 参考程序路径：" << demo_exe_path << "（存在：" << boolalpha << demo_exe_exists << "）" << endl;
        cout << "[调试] none模式测试用例数（items_num）：" << items_num << endl;
    }
    if (name_list_type == "database") {
        map<string, string> db_config = get_database_config(cfg);

        const char* dbserver = db_config["db_host"].c_str();
        const char* dbuser = db_config["db_username"].c_str();
        const char* dbpasswd = db_config["db_passwd"].c_str();
        const char* dbname = db_config["db_name"].c_str();
        int dbport = 3306;
        /*if (db_config.count("db_port") && !db_config["db_port"].empty()) {
            try {
                dbport = stoi(db_config["db_port"]);
            }
            catch (...) {
                cout << "[警告] 数据库端口配置无效，使用默认端口3306" << endl;
            }
        }*/

        MYSQL* mysql = mysql_init(NULL);
        if (mysql == NULL) {
            cout << "[--严重错误--] 数据库初始化失败" << endl;
            return students;
        }
        if (mysql_real_connect(mysql, dbserver, dbuser, dbpasswd, dbname, dbport, NULL, 0) == NULL) {
            if (dbserver != "10.80.42.244") {
                cout << get_current_time() << " 连接数据库(" << "/" << dbport << "/" << dbname << "/" << dbuser
                    << ")错误([" << mysql_errno(mysql) << "]" << mysql_error(mysql) << ")，程序终止." << endl;
            }
            else if (dbserver == "10.80.42.244" && (dbuser != "hwapp_oop" || dbname != "homework")) {
                cout << get_current_time() << " 连接数据库(" << dbserver << "/" << dbport << "/" << dbname << "/" << dbuser
                    << ")错误([" << mysql_errno(mysql) << "]" << mysql_error(mysql) << ")，程序终止." << endl;
            }
            else if (dbpasswd != "hwappp_2025*OoP-12*18") {
                cout << get_current_time() << " 连接数据库(" << dbserver << "/" << dbport << "/" << dbname << "/" << dbuser
                    << ")错误([1045]Access denied for user 'hwapp_oop'@'100.78.145.218' (using password: YES))，程序终止." << endl;
            }
            else {
            }
            mysql_close(mysql);
            exit(-1);
        }
        mysql_set_character_set(mysql, "gbk");

        string start_time = get_current_time();
        string end_time = get_current_time();
        cout << get_current_time() << " 参考答案生成情况" << endl;
        cout << "======================================================================" << endl;
        cout << "参考exe文件：" << demo_exe_path << endl;
        cout << "测试运行情况：正确运行=" << test_case_success << " " << endl;
        cout << "时间：" << start_time << " - " << end_time << endl;
        cout << "======================================================================\n" << endl;
        try {
            string db_cno_list = db_config.count("db_cno_list") ? db_config["db_cno_list"] : "";
            trim(db_cno_list);
            if (db_cno_list.empty()) {
                throw runtime_error("配置项db_cno_list为空");
            }

            string sql = "SELECT stu_cno, stu_no, stu_name "
                "FROM view_student_for_oop "
                "WHERE stu_cno IN (" + db_cno_list + ") "
                "AND stu_cno_is_del = '0' "
                "AND stu_enable != '0' "
                "ORDER BY stu_no ASC";
            if (de) {
                cout << "[调试] 执行SQL：" << sql << endl;
            }
            if (mysql_query(mysql, sql.c_str())) {
                throw runtime_error("SQL查询失败：" + string(mysql_error(mysql)));
            }

            MYSQL_RES* result = mysql_store_result(mysql);
            if (result == NULL) {
                throw runtime_error("获取查询结果失败：" + string(mysql_error(mysql)));
            }

            MYSQL_ROW row;
            while ((row = mysql_fetch_row(result)) != NULL) {
                Student stu;
                stu.cno = row[0] ? row[0] : "";
                stu.sno = row[1] ? row[1] : "";
                stu.sname = row[2] ? row[2] : "";
                trim(stu.cno);
                trim(stu.sno);
                trim(stu.sname);

                if (stu.sno.empty() || stu.cno.empty()) {
                    cout << "[--严重错误--] 跳过无效学生记录：" << stu.cno << " | " << stu.sno << endl;
                    continue;
                }

                string stu_exe_name = target_config.count("stu_exe_name") ? target_config.at("stu_exe_name") : "";
                trim(stu_exe_name);
                if (!stu_exe_name.empty()) {
                    if (exe_style == "single") {
                        string single_dir = target_config.at("single_exe_dirname");
                        trim(single_dir);
                        stu.exe_path = single_dir + (single_dir.back() != '\\' ? "\\" : "")
                            + stu.sno + "-" + stu.cno + "-" + stu_exe_name;
                    }
                    else if (exe_style == "multi") {
                        string main_dir = target_config.at("multi_exe_main_dirname");
                        string sub_dir = target_config.at("multi_exe_sub_dirname");
                        trim(main_dir);
                        trim(sub_dir);
                        stu.exe_path = main_dir + (main_dir.back() != '\\' ? "\\" : "")
                            + stu.sno + "-" + stu.cno + "\\"
                            + sub_dir + (sub_dir.back() != '\\' ? "\\" : "")
                            + stu_exe_name;
                    }
                }
                else {
                    stu.exe_path = "";
                    cout << "[--严重错误--] 学生" << stu.sno << "：stu_exe_name为空，路径为空" << endl;
                }
                stu.has_exe = !stu.exe_path.empty() && file_or_dir_exists(stu.exe_path);
                if (de) {
                    cout << "[调试] 学生" << stu.sno << "的exe路径：" << stu.exe_path << endl;
                }
                students.push_back(stu);
            }

            mysql_free_result(result);
            if (de) {
                cout << "[调试] 从数据库加载学生成功，共" << students.size() << "名" << endl;
            }
        }
        catch (const exception& e) {
            cout << "[--严重错误--] 数据库模式加载学生失败：" << e.what() << endl;
        }

        mysql_close(mysql);
    }
    else {
        string start_time = get_current_time();
        string end_time = get_current_time();
        cout << get_current_time() << " 参考答案生成情况" << endl;
        cout << "======================================================================" << endl;
        cout << "参考exe文件：" << demo_exe_path << endl;
        cout << "测试运行情况：正确运行=" << test_case_success << " " << endl;
        cout << "时间：" << start_time << " - " << end_time << endl;
        cout << "======================================================================\n" << endl;
        string list_file_path = name_list_type;
        ifstream fin(list_file_path, ios::in);
        if (!fin.is_open()) {
            cout << "[--严重错误--] 学生名单文件打开失败：" << list_file_path << endl;
            return students;
        }
        if (de) {
            cout << "[调试] 从文件加载学生名单：" << list_file_path << endl;
        }
        string line;
        int line_num = 0;

        while (getline(fin, line)) {
            line_num++;
            trim(line);
            if (line.empty()) continue;

            vector<string> parts;
            stringstream ss(line);
            string part;
            while (ss >> part) {
                parts.push_back(part);
            }

            if (parts.size() != 3) {
                cout << "[--严重错误--] 第" << line_num << "行格式错误：" << line << endl;
                continue;
            }

            string cno = parts[0];
            string sno = parts[1];
            trim(cno);
            trim(sno);
            if (!((cno.length() == 8 || cno.length() == 13) && all_of(cno.begin(), cno.end(), ::isdigit))) {
                if (de) {
                    cout << "[--严重错误--] 第" << line_num << "行课号非法：" << cno << endl;
                }
                continue;
            }
            if (!(sno.length() == 7 && all_of(sno.begin(), sno.end(), ::isdigit))) {
                if (de) {
                    cout << "[--严重错误--] 第" << line_num << "行学号非法：" << sno << endl;
                }
                continue;
            }

            Student stu;
            stu.cno = cno;
            stu.sno = sno;
            stu.sname = parts[2];
            trim(stu.sname);

            string stu_exe_name = target_config.count("stu_exe_name") ? target_config.at("stu_exe_name") : "";
            trim(stu_exe_name);
            if (!stu_exe_name.empty()) {
                if (exe_style == "single") {
                    string single_dir = target_config.at("single_exe_dirname");
                    trim(single_dir);
                    stu.exe_path = single_dir + (single_dir.back() != '\\' ? "\\" : "")
                        + stu.sno + "-" + stu.cno + "-" + stu_exe_name;
                }
                else if (exe_style == "multi") {
                    string main_dir = target_config.at("multi_exe_main_dirname");
                    string sub_dir = target_config.at("multi_exe_sub_dirname");
                    trim(main_dir);
                    trim(sub_dir);
                    stu.exe_path = main_dir + (main_dir.back() != '\\' ? "\\" : "")
                        + stu.sno + "-" + stu.cno + "\\"
                        + sub_dir + (sub_dir.back() != '\\' ? "\\" : "")
                        + stu_exe_name;
                }
            }
            else {
                stu.exe_path = "";
                cout << "[--严重错误--] 学生" << sno << "：stu_exe_name为空，路径为空" << endl;
            }
            stu.has_exe = !stu.exe_path.empty() && file_or_dir_exists(stu.exe_path);
            if (de) {
                cout << "[调试] 学生" << stu.sno << "的exe路径：" << stu.exe_path << endl;
            }
            students.push_back(stu);
        }

        fin.close();
        if (de) {
            cout << "[调试] 从文件加载学生完成，有效学生数=" << students.size() << endl;
        }
    }

    vector<Student> unique_students;
    set<string> existed_sno;
    for (const auto& stu : students) {
        if (existed_sno.find(stu.sno) == existed_sno.end()) {
            existed_sno.insert(stu.sno);
            unique_students.push_back(stu);
        }
        else {
            cout << "[--严重错误--] 学号" << stu.sno << "重复，已去重" << endl;
        }
    }

    if (unique_students.size() != students.size()) {
        if (de) {
            cout << "[调试] 学生名单去重完成：去重前=" << students.size() << "，去重后=" << unique_students.size() << endl;
        }
    }

    return unique_students;
}
int main(int argc, char** argv)
{
    bool fu = false;
    bool de = false;
    const string loglevel_define[] = { "warn", "info", "debug", "trace", "" };

    args_analyse_tools args[] = {
        args_analyse_tools("--help",		   ST_EXTARGS_TYPE::boolean, 0, false),
        args_analyse_tools("--debug",		   ST_EXTARGS_TYPE::str_with_set_default, 1, 0, loglevel_define),
        args_analyse_tools("--checkname",	   ST_EXTARGS_TYPE::str, 1, string("")),
        args_analyse_tools("--checkcfg_only", ST_EXTARGS_TYPE::boolean, 0, false),
        args_analyse_tools("--cfgfile",	   ST_EXTARGS_TYPE::str, 1, string("hw_check_exe.cfg")),
        args_analyse_tools()
    };
    args_analyse_process(argc, argv, args, 0);
    //cout << "....0" << endl;
    if (argc == 1) {
        usage(argv[0], args);
        return 0;
    }
    //cout << "....1" << endl;
    if (args[0].existed()) {
        usage(argv[0], args);
        return 0;
    }
    //cout << "....2" << endl;
    if (args[1].existed()) {
        args_analyse_print(args);
        cout << endl;
    }
    //cout << "....3" << endl;
    if (!args[2].existed()) {
        usage(argv[0], args);
        return 0;
    }
    //cout << "....4" << endl;
    string check_name = args[OPT_CHECKNAME].get_string();
    string cfgFilePath = args[4].get_string();
    config_file_tools cfg(cfgFilePath, BREAK_CTYPE::Equal);
    fu = is_child_group(cfg,args[2].get_string());
    de = args[OPT_DEBUG].existed();
    string std_group_name = "[" + check_name + "]";
    map<string, string> final_config = check_config_group(cfg, check_name, args[OPT_CHECKCFG_ONLY].existed(), fu, de);
    if (final_config.empty()) {
        cout << "[--严重错误--] 配置检查失败或final_config为空" << endl;
        return -1;
    }

    try {
        std::string demo_exe_path = final_config.at("demo_exe_name");
        std::string cmd_style = final_config.at("cmd_style");
        int timeout = std::stoi(final_config.at("timeout"));
        int max_output_len = std::stoi(final_config.at("max_output_len"));
        int items_num = std::stoi(final_config.at("items_num"));
        int items_begin = std::stoi(final_config.at("items_begin"));
        int items_end = std::stoi(final_config.at("items_end"));

        Tc_Config tc_cfg;
        tc_cfg.trim_type = final_config.at("tc_trim");
        tc_cfg.display_type = final_config.at("tc_display");
        tc_cfg.line_skip = std::stoi(final_config.at("tc_lineskip"));
        tc_cfg.line_offset = std::stoi(final_config.at("tc_lineoffset"));
        tc_cfg.max_diffnum = std::stoi(final_config.at("tc_maxdiff"));
        tc_cfg.max_linenum = std::stoi(final_config.at("tc_maxline"));
        tc_cfg.ignore_blank = (std::stoi(final_config.at("tc_ignoreblank")) == 1);
        tc_cfg.not_ignore_linefeed = (std::stoi(final_config.at("tc_not_ignore_linefeed")) == 1);
        tc_cfg.debug = (args[OPT_DEBUG].existed() && args[OPT_DEBUG].get_string() != "warn");
        if (de) {
            std::cout << "[调试] 从配置提取参数 - 参考exe路径: " << demo_exe_path
                << ", 命令风格: " << cmd_style
                << ", 超时时间: " << timeout
                << ", 测试项数量: " << items_num << "（" << items_begin << "-" << items_end << "）" << std::endl;
        }
        if (items_num <= 0) {
            throw std::invalid_argument("items_num配置无效（必须为正整数）");
        }

        ExeRunner runner(timeout, max_output_len);

        vector<string> demo_outputs(items_num + 1);
        for (int i = items_begin; i <= items_end; ++i) {
            std::string input_param;
            std::string item_name_key = "item_name_" + std::to_string(i);
            std::string item_name = final_config.at(item_name_key);

            if (cmd_style == "pipe") {
                std::string get_input_exe = final_config.at("pipe_get_input_data_exe_name");
                std::string data_file = final_config.at("pipe_data_file");
                input_param = get_input_exe + "|" + data_file + "|" + item_name;
            }
            else if (cmd_style == "redirection") {
                std::string data_dir = final_config.at("redirection_data_dirname");
                input_param = data_dir + "\\" + item_name;
            }
            else if (cmd_style == "main_with_arguments") {
                input_param = item_name;
            }
            else {
                input_param = "";
            }
            if (de) {
                std::cout << "[调试] 预生成参考程序第" << i << "组输出" << std::endl;
            }
            demo_outputs[i] = runner.run(demo_exe_path, cmd_style, input_param, de);
            if (demo_outputs[i].find("执行失败") != std::string::npos) {
                throw std::runtime_error("参考程序第" + to_string(i) + "组执行失败：" + demo_outputs[i]);
            }
        }
        string exe_style = "none";
        if (final_config.count("exe_style")) {
            exe_style = final_config.at("exe_style");
            trim(exe_style);
        }
        vector<Student> students = load_student_list(final_config, cfg, de);
        if (students.empty()) {
            cout << "[--严重错误--] 未加载到任何学生，程序退出" << endl;
            return 1;
        }

        string result_filename = generate_result_filename(final_config);
        ofstream fout(result_filename);
        if (!fout) {
            throw std::runtime_error("无法创建结果文件：" + result_filename);
        }

        string name_list = final_config.count("name_list") ? final_config["name_list"] : "database";
        string stu_exe_name = final_config.count("stu_exe_name") ? final_config["stu_exe_name"] : "";

        fout << "exe_style\t" << exe_style << endl;
        fout << "cmd_style\t" << cmd_style << endl;
        fout << "name_list\t" << name_list << endl;
        fout << "stu_exe_name\t" << stu_exe_name << endl;
        fout << "statrt_time\t" << get_current_time1() << endl;
        fout << endl;

        string item_prefix = get_item_name_prefix(std_group_name);
        fout << "序号\t课号\t学号\t姓名\t正确运行\t定时器创建失败\t管道方式打开失败\t启动定时器失败\t超时\t超过输出上限\t死循环\tTC通过总数";
        for (int i = items_begin; i <= items_end; ++i) {
            std::string item_name_key = "item_name_" + std::to_string(i);
            std::string item_name = final_config.at(item_name_key);
            if (cmd_style == "main_with_arguments") {
                // item_args 直接输出原始值，不加[]
                fout << "\t" << item_name;
            }
            else {
                item_name = normalize_brackets(item_name);
                fout << "\t" << item_name;
            }
            
        }
        fout << endl;

        int student_index = 0;
        for (const auto& stu : students) {
            if (de) {
                std::cout << "\n=====================================" << endl;
                std::cout << "[调试] 开始处理学生 - 学号: " << stu.sno << ", 姓名: " << stu.sname << endl;
            }
            vector<int> test_results;
            int pass_count = 0;
            int test_count = 0;

            int success_run_count = 0;
            int total_test_count = 0;
            bool has_exe = stu.has_exe;
            bool success_run = false;
            int timer_create_fail = 0;
            int pipe_open_fail = 0;
            int timer_start_fail = 0;
            int timeout = 0;
            int output_exceed = 0;
            int dead_loop = 0;

            if (!stu.has_exe) {
                if (de) {
                    std::cout << "[调试] 学生" << stu.sno << "无exe文件" << endl;
                }
                for (int i = items_begin; i <= items_end; ++i) {
                    test_results.push_back(-1);
                    total_test_count++;
                }
            }
            else {
                for (int i = items_begin; i <= items_end; ++i) {
                    total_test_count++;
                    test_count++;
                    std::string input_param;
                    std::string item_name_key = "item_name_" + std::to_string(i);
                    std::string item_name = final_config.at(item_name_key);

                    if (cmd_style == "pipe") {
                        std::string get_input_exe = final_config.at("pipe_get_input_data_exe_name");
                        std::string data_file = final_config.at("pipe_data_file");
                        input_param = get_input_exe + "|" + data_file + "|" + item_name;
                    }
                    else if (cmd_style == "redirection") {
                        std::string data_dir = final_config.at("redirection_data_dirname");
                        input_param = data_dir + "\\" + item_name;
                    }
                    else if (cmd_style == "main_with_arguments") {
                        input_param = item_name;
                    }
                    else {
                        input_param = "";
                    }
                    if (de) {
                        std::cout << "[调试] 运行学生" << stu.sno << "第" << i << "组测试" << endl;
                    }
                    std::string stu_output = runner.run(stu.exe_path, cmd_style, input_param, de);

                    CheckExec_Errno exec_err = runner.get_last_errno();
                    int err_code = static_cast<int>(exec_err);

                    bool is_exec_fail = (err_code != 0);
                    bool is_output_exceed = (err_code == 5);
                    bool is_timeout = (err_code == 4);
                    bool is_dead_loop = (err_code == 6);
                    bool is_timer_create_fail = (err_code == 1);
                    bool is_pipe_open_fail = (err_code == 2);
                    bool is_timer_start_fail = (err_code == 3);

                    if (is_exec_fail) {
                        if (is_timer_create_fail) timer_create_fail++;
                        if (is_pipe_open_fail) pipe_open_fail++;
                        if (is_timer_start_fail) timer_start_fail++;
                        if (is_timeout) timeout++;
                        if (is_output_exceed) output_exceed++;
                        if (is_dead_loop) dead_loop++;

                        test_results.push_back(0);
                        if (de) {
                            std::cout << "[调试] 第" << i << "组执行失败，错误码：" << err_code << endl;
                        }
                    }
                    else {
                        success_run_count++;
                        success_run = true;
                        istringstream demo_stream(demo_outputs[i]);
                        istringstream stu_stream(stu_output);
                        int diff_lines = compare_memory(move(demo_stream), move(stu_stream), tc_cfg);
                        bool is_pass = (diff_lines == 0);
                        test_results.push_back(is_pass ? 1 : 0);
                        if (is_pass) pass_count++;
                        if (de) {
                            std::cout << "[调试] 第" << i << "组比对结果：" << (is_pass ? "通过" : "未通过（差异行数：" + to_string(diff_lines) + "）") << endl;
                        }
                    }
                }
            }

            student_index++;
            string kehao = "=text(\"" + stu.cno + "\", \"#\")";
            string success_val = has_exe ? (to_string(success_run_count)) : "/";
            string timer_create_val = has_exe ? (to_string(timer_create_fail)) : "/";
            string pipe_open_val = has_exe ? (to_string(pipe_open_fail)) : "/";
            string timer_start_val = has_exe ? (to_string(timer_start_fail)) : "/";
            string timeout_val = has_exe ? (to_string(timeout)) : "/";
            string output_exceed_val = has_exe ? (to_string(output_exceed)) : "/";
            string dead_loop_val = has_exe ? (to_string(dead_loop)) : "/";

            fout << student_index << "\t"
                << kehao << "\t"
                << stu.sno << "\t"
                << stu.sname << "\t"
                << success_val << "\t"
                << timer_create_val << "\t"
                << pipe_open_val << "\t"
                << timer_start_val << "\t"
                << timeout_val << "\t"
                << output_exceed_val << "\t"
                << dead_loop_val << "\t"
                << pass_count;

            for (int res : test_results) {
                if (res == 1) fout << "\t1";
                else if (res == 0) fout << "\t0";
                else fout << "\t0";
            }
            fout << endl;
            string current_time = get_current_time();
            string exe_filename = "";

            cout << current_time << " 学生答案生成情况" << endl;
            cout << "======================================================================" << endl;
            cout << "序号：" << student_index << " 学号：" << stu.sno << " / 姓名：" << stu.sname << " / 课号： " << stu.cno << endl;

            if (!has_exe) {
                if (exe_style == "single") {
                    cout << "EXE文件：" << stu.sno << "-" << stu.cno << "-" << stu_exe_name << "不存在" << endl;
                }
                else {
                    cout << "EXE文件：" << stu_exe_name << "不存在" << endl;
                }
                cout << "======================================================================" << endl;
                cout << endl;
            }
            else {
                string correctness_str = "";
                for (int res : test_results) {
                    correctness_str += (res == 1) ? "1" : "0";
                }

                cout << "测试运行情况：";
                if (success_run_count != 0) {
                    cout << "正确运行=" << success_run_count << " ";
                }
                if (timer_create_fail != 0) {
                    cout << "定时器创建失败=" << timer_create_fail << " ";
                }
                if (pipe_open_fail != 0) {
                    cout << "管道方式打开失败=" << pipe_open_fail << " ";
                }
                if (timer_start_fail != 0) {
                    cout << "启动定时器失败=" << timer_start_fail << " ";
                }
                if (timeout != 0) {
                    cout << "超时=" << timeout << " ";
                }
                if (output_exceed != 0) {
                    cout << "超过输出上限=" << output_exceed << " ";
                }
                if (dead_loop != 0) {
                    cout << "死循环=" << dead_loop << " ";
                }
                cout << endl;
                cout << "逐项正确性：" << correctness_str;
                cout << "0" << endl;
                cout << "tc正确项数：" << pass_count << endl;
                cout << "时间：" << current_time << " - " << get_current_time() << endl;
                cout << "======================================================================" << endl;
                cout << endl;
            }
        }
        fout << endl;
        fout.close();
        std::cout << get_current_time() << " 检查结果文件[" << result_filename << "]已生成." << endl;
    }
    catch (const std::out_of_range& e) {
        std::cout << "[--严重错误--] 配置缺失必要参数！" << e.what() << std::endl;
        return 1;
    }
    catch (const std::invalid_argument& e) {
        std::cout << "[--严重错误--] 参数配置无效：" << e.what() << std::endl;
        return 1;
    }
    catch (const std::exception& e) {
        std::cout << "[--严重错误--] 程序执行异常：" << e.what() << std::endl;
        return 1;
    }
    return 0;
}

