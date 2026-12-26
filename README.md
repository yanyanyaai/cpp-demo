仓库存放了高级语言程序设计C++的综合项目，全部在Visual Studio 2022下开发，严格遵守C++的强制编码约束，全部项目达成 `0 errors, 0 warnings`。整套工程采用指定的`BigHW`大型解决方案架构，把通用公共代码抽离至`common`、`include`目录，业务项目独立拆分子项目；第三方工具库仅用于参考对比，最终版本全部移除lib库，完全使用手写源码编译运行。

BigHW

├─ common/                     # 公共源码实现，多个项目共享

│   ├─ cmd_console_tools.cpp   # 控制台伪图形工具

│   ├─ class_aat.cpp           # 自研命令行参数解析类实现

│   ├─ class_cft.cpp           # 自研INI配置文件解析类实现

│   └─ cmd_hdc_tools.cpp       # 自研2D光栅绘图工具集实现

├─ include/                    # 公共头文件

│   ├─ cmd_console_tools.h

│   ├─ class_aat.h

│   ├─ class_cft.h

│   └─ cmd_hdc_tools.h   

├─ 90‑b1                       # 项目1：汉诺塔综合

├─ 90‑b2                       # 项目2：彩球消除游戏 Color linez

├─ 90‑02‑b1                    # 项目3：2D光栅图形工具集

├─ my_ping                     # 项目4：class_aat 测试项目：复刻简化ping

├─ test_args_analyse_tools     # class_aat 单元测试项目

├─ test_readcfg                # 项目5：INI配置文件解析库单元测试

├─ txt_compare                 # 项目6：文本差异比对工具 txt_compare

└─ hw_check                    # 项目7：批量检查工具
