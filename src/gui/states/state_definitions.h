#ifndef STATE_DEFINITIONS_H
#define STATE_DEFINITIONS_H

#include <stdbool.h>

// 应用级状态
typedef enum {
    APP_STATE_INITIALIZING,
    APP_STATE_RUNNING,
    APP_STATE_SHUTTING_DOWN
} AppState;

// 窗口类型 (Window_Type 枚举)
typedef enum {
    WINDOW_TYPE_PROMPT,      // 提示窗口
    WINDOW_TYPE_CHAT,        // 一对一聊天
    WINDOW_TYPE_CONFERENCE,  // 会议（旧式群聊）
    WINDOW_TYPE_GROUPCHAT,   // 群组（新式群聊）
    WINDOW_TYPE_FRIEND_LIST, // 好友列表
    WINDOW_TYPE_GAME         // 游戏窗口（如果有GAMES定义）
} WindowType;

// 窗口活动状态
typedef enum {
    WINDOW_ACTIVE,
    WINDOW_INACTIVE,
    WINDOW_MINIMIZED
} WindowActivity;

// 输入模式状态
typedef enum {
    INPUT_MODE_NORMAL,       // 正常输入
    INPUT_MODE_COMMAND,      // 命令模式
    INPUT_MODE_AUTOCOMPLETE, // 自动补全
    INPUT_MODE_PASTE         // 粘贴模式
} InputMode;

// 连接状态 (Tox_Connection 枚举)
typedef enum {
    CONNECTION_NONE,         // 断开连接
    CONNECTION_TCP,          // TCP 连接
    CONNECTION_UDP           // UDP 连接
} ConnectionState;

// 音频通话状态
typedef enum {
    CALL_STATE_NONE,         // 无通话
    CALL_STATE_ERROR,        // 错误
    CALL_STATE_FINISHED,     // 结束
    CALL_STATE_SENDING_A,    // 发送音频
    CALL_STATE_SENDING_V,    // 发送视频
    CALL_STATE_ACCEPTING_A,  // 接收音频
    CALL_STATE_ACCEPTING_V,  // 接收视频
    CALL_STATE_INVITING,     // 邀请中
    CALL_STATE_RECEIVING_INVITE // 收到邀请
} CallState;

// 文件传输状态
typedef enum {
    FILE_STATE_NONE,         // 无文件传输
    FILE_STATE_REQUESTED,    // 收到请求
    FILE_STATE_TRANSFERRING, // 传输中
    FILE_STATE_COMPLETED,    // 完成
    FILE_STATE_ERROR         // 错误
} FileTransferState;

#endif // STATE_DEFINITIONS_H