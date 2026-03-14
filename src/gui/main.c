#include "state_machine_window.h"
#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    // 初始化GTK
    gtk_init(&argc, &argv);
    
    printf("Toxic UI 状态机演示程序启动...\n");
    printf("基于《Toxic UI状态机分析.md》文档\n");
    printf("创建日期：2026-03-13\n\n");
    
    // 创建状态机窗口
    StateMachineWindow* win = state_machine_window_create();
    if (!win) {
        fprintf(stderr, "错误：无法创建状态机窗口\n");
        return EXIT_FAILURE;
    }
    
    // 显示窗口
    state_machine_window_show(win);
    
    printf("状态机窗口已创建。\n");
    printf("当前状态：\n");
    printf("  - 应用状态：初始化中\n");
    printf("  - 窗口类型：好友列表窗口\n");
    printf("  - 窗口活动：活动\n");
    printf("  - 输入模式：正常输入\n");
    printf("  - 连接状态：无连接\n");
    printf("  - 通话状态：无通话\n");
    printf("  - 文件传输：无传输\n\n");
    printf("点击窗口中的按钮可以触发状态转移。\n");
    
    // 运行GTK主循环
    gtk_main();
    
    // 清理
    state_machine_window_destroy(win);
    
    printf("程序退出。\n");
    return EXIT_SUCCESS;
}