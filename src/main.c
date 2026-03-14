/**
 * Toxic-GTK 主程序入口
 * 
 * 这个文件是Toxic-GTK应用程序的主入口点。
 * 负责初始化GTK，创建主窗口，并启动主事件循环。
 */

#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>

#include "gui/main_window.h"

/**
 * 应用程序初始化函数
 * 
 * 初始化GTK并创建主窗口。
 * 
 * @param argc 命令行参数数量
 * @param argv 命令行参数数组
 * @return 应用程序退出状态码
 */
int main(int argc, char** argv) {
    // 初始化GTK
    gtk_init(&argc, &argv);
    
    printf("Toxic-GTK 启动...\n");
    printf("版本: 0.1.0 (开发版)\n");
    printf("基于 libtoxcore 和 GTK 3\n\n");
    
    // 解析命令行参数
    // TODO: 添加命令行参数解析
    if (argc > 1) {
        printf("命令行参数:\n");
        for (int i = 1; i < argc; i++) {
            printf("  %s\n", argv[i]);
        }
        printf("\n");
    }
    
    // 创建主窗口
    MainWindow* main_win = main_window_create();
    if (!main_win) {
        fprintf(stderr, "错误: 无法创建主窗口\n");
        return EXIT_FAILURE;
    }
    
    // 显示主窗口
    main_window_show(main_win);
    
    printf("主窗口已创建。\n");
    printf("等待用户操作...\n");
    
    // 运行GTK主事件循环
    gtk_main();
    
    // 清理资源
    main_window_destroy(main_win);
    
    printf("程序正常退出。\n");
    return EXIT_SUCCESS;
}