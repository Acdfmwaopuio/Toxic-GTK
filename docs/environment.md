# Toxic-GTK 环境配置指南

本文档提供在不同设备上配置Toxic-GTK开发环境的详细指南。

## 目录
1. [系统要求](#系统要求)
2. [快速安装脚本](#快速安装脚本)
3. [手动安装步骤](#手动安装步骤)
4. [跨设备开发配置](#跨设备开发配置)
5. [编辑器配置](#编辑器配置)
6. [调试配置](#调试配置)
7. [常见问题](#常见问题)

## 系统要求

### 最低要求
- **操作系统**：Linux (Debian/Ubuntu/Fedora/Arch)
- **内存**：2GB RAM
- **存储**：1GB可用空间
- **网络**：局域网访问（用于多设备同步）

### 软件要求
- **C编译器**：GCC 9+ 或 Clang 10+
- **构建系统**：CMake 3.10+
- **图形库**：GTK 3.24+
- **开发工具**：Git, pkg-config, make

## 快速安装脚本

### 一键安装脚本（`setup-dev.sh`）
```bash
#!/bin/bash
# Toxic-GTK 开发环境一键安装脚本

set -e  # 遇到错误时退出

echo "=== Toxic-GTK 开发环境安装 ==="

# 检查系统
if [ -f /etc/debian_version ]; then
    echo "检测到 Debian/Ubuntu 系统"
    INSTALL_CMD="sudo apt-get install -y"
elif [ -f /etc/fedora-release ]; then
    echo "检测到 Fedora 系统"
    INSTALL_CMD="sudo dnf install -y"
elif [ -f /etc/arch-release ]; then
    echo "检测到 Arch Linux 系统"
    INSTALL_CMD="sudo pacman -S --noconfirm"
else
    echo "错误：不支持的系统"
    exit 1
fi

# 安装基础开发工具
echo "安装基础开发工具..."
$INSTALL_CMD build-essential cmake pkg-config git

# 安装GTK开发库
echo "安装GTK 3开发库..."
if [ -f /etc/debian_version ]; then
    $INSTALL_CMD libgtk-3-dev
elif [ -f /etc/fedora-release ]; then
    $INSTALL_CMD gtk3-devel
elif [ -f /etc/arch-release ]; then
    $INSTALL_CMD gtk3
fi

# 安装调试工具（可选）
echo "安装调试工具..."
$INSTALL_CMD gdb valgrind

echo "=== 安装完成 ==="
echo "请运行以下命令构建项目："
echo "cd /path/to/toxic-gtk"
echo "mkdir -p build-main && cd build-main"
echo "cmake .. && make"
```

### 使用脚本
```bash
# 下载脚本
curl -O https://raw.githubusercontent.com/yourname/toxic-gtk/main/scripts/setup-dev.sh

# 赋予执行权限
chmod +x setup-dev.sh

# 运行脚本
./setup-dev.sh
```

## 手动安装步骤

### Debian/Ubuntu
```bash
# 更新包列表
sudo apt-get update

# 安装基础工具
sudo apt-get install -y build-essential cmake pkg-config git

# 安装GTK 3开发库
sudo apt-get install -y libgtk-3-dev

# 安装调试工具
sudo apt-get install -y gdb valgrind

# 安装运行时依赖
sudo apt-get install -y libgtk-3-0 fonts-dejavu gnome-icon-theme
```

### Fedora
```bash
# 安装基础工具
sudo dnf install -y gcc cmake pkgconfig git

# 安装GTK 3开发库
sudo dnf install -y gtk3-devel

# 安装调试工具
sudo dnf install -y gdb valgrind
```

### Arch Linux
```bash
# 安装基础工具
sudo pacman -S --noconfirm base-devel cmake pkg-config git

# 安装GTK 3
sudo pacman -S --noconfirm gtk3

# 安装调试工具
sudo pacman -S --noconfirm gdb valgrind
```

## 跨设备开发配置

### 环境变量设置
在 `~/.bashrc` 或 `~/.zshrc` 中添加：

```bash
# Toxic-GTK 开发环境
export TOXIC_GTK_HOME="$HOME/srcs/toxic-gtk"
export PATH="$TOXIC_GTK_HOME/build-main:$PATH"

# 编译器和构建选项
export CC=gcc
export CXX=g++
export CMAKE_BUILD_TYPE=Debug

# Git配置
export GIT_AUTHOR_NAME="Your Name"
export GIT_AUTHOR_EMAIL="your.email@example.com"
```

### 项目初始化脚本（`init-project.sh`）
```bash
#!/bin/bash
# 新设备项目初始化脚本

# 克隆仓库（如果尚未克隆）
if [ ! -d "toxic-gtk" ]; then
    echo "克隆仓库..."
    git clone git@github.com:yourname/toxic-gtk.git
fi

cd toxic-gtk

# 创建构建目录
mkdir -p build-main
cd build-main

# 配置CMake
echo "配置CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Debug

# 构建项目
echo "构建项目..."
make -j$(nproc)

echo "=== 项目初始化完成 ==="
echo "运行程序：./toxic-gtk"
echo "编辑代码：cd ../src/gui/main_window.c"
```

## 编辑器配置

### Visual Studio Code
创建 `.vscode/settings.json`：
```json
{
    "C_Cpp.default.configurationProvider": "ms-vscode.cmake-tools",
    "files.associations": {
        "*.h": "c",
        "*.c": "c",
        "*.md": "markdown"
    },
    "editor.formatOnSave": true,
    "C_Cpp.formatting": "clangFormat",
    "cmake.configureOnOpen": true,
    "cmake.buildDirectory": "${workspaceFolder}/build-main"
}
```

创建 `.vscode/launch.json`（调试配置）：
```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "Debug Toxic-GTK",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceFolder}/build-main/toxic-gtk",
            "args": [],
            "stopAtEntry": false,
            "cwd": "${workspaceFolder}",
            "environment": [],
            "externalConsole": false,
            "MIMode": "gdb",
            "setupCommands": [
                {
                    "description": "为 gdb 启用整齐打印",
                    "text": "-enable-pretty-printing",
                    "ignoreFailures": true
                }
            ],
            "preLaunchTask": "cmake: build"
        }
    ]
}
```

### Vim/Neovim
创建 `.vimrc` 或 `init.vim` 配置：
```vim
" C语言开发配置
autocmd FileType c setlocal tabstop=4 shiftwidth=4 expandtab
autocmd FileType c setlocal cindent
autocmd FileType c setlocal colorcolumn=80

" 插件推荐
" - vim-gtk: GTK语法高亮
" - ale: 异步语法检查
" - vim-cmake: CMake支持

" 构建命令
autocmd FileType c nnoremap <leader>bb :!cd build-main && make<CR>
autocmd FileType c nnoremap <leader>br :!cd build-main && ./toxic-gtk<CR>
```

### Emacs
创建 `.emacs` 配置：
```elisp
;; C语言模式配置
(add-hook 'c-mode-hook
          (lambda ()
            (setq c-basic-offset 4)
            (setq tab-width 4)
            (setq indent-tabs-mode nil)))

;; 编译命令
(defun toxic-build ()
  "构建Toxic-GTK项目"
  (interactive)
  (compile "cd build-main && make"))

(defun toxic-run ()
  "运行Toxic-GTK程序"
  (interactive)
  (async-shell-command "cd build-main && ./toxic-gtk"))

(global-set-key (kbd "C-c b") 'toxic-build)
(global-set-key (kbd "C-c r") 'toxic-run)
```

## 调试配置

### GDB调试脚本（`debug.sh`）
```bash
#!/bin/bash
# Toxic-GTK GDB调试脚本

cd /home/user/srcs/toxic-gtk/build-main

# 启动GDB调试
gdb -q ./toxic-gtk \
    -ex "set pagination off" \
    -ex "break main" \
    -ex "run" \
    -ex "bt" \
    -ex "continue"
```

### Valgrind内存检查
```bash
# 内存泄漏检查
cd /home/user/srcs/toxic-gtk/build-main
valgrind --leak-check=full --show-leak-kinds=all ./toxic-gtk

# 内存错误检查
valgrind --tool=memcheck ./toxic-gtk
```

### 调试宏
在代码中添加调试输出：
```c
// 调试宏定义
#define DEBUG 1

#if DEBUG
#define DEBUG_PRINT(fmt, ...) printf("DEBUG: " fmt, ##__VA_ARGS__)
#else
#define DEBUG_PRINT(fmt, ...)
#endif

// 使用示例
DEBUG_PRINT("切换到欢迎界面\n");
DEBUG_PRINT("容器指针: welcome=%p, chat=%p\n", 
           (void*)win->welcome_container, (void*)win->chat_container);
```

## 常见问题

### 1. GTK头文件找不到
**错误**：`fatal error: gtk/gtk.h: No such file or directory`
**解决**：
```bash
# Debian/Ubuntu
sudo apt-get install libgtk-3-dev

# Fedora
sudo dnf install gtk3-devel

# Arch Linux
sudo pacman -S gtk3
```

### 2. CMake找不到GTK
**错误**：`Could NOT find GTK3 (missing: GTK3_INCLUDE_DIRS)`
**解决**：
```bash
# 安装pkg-config
sudo apt-get install pkg-config

# 重新运行CMake
cd build-main
rm -rf *
cmake ..
```

### 3. 程序启动无界面
**现象**：程序启动但无界面显示
**解决**：
```bash
# 检查GTK主题
export GTK_THEME=Adwaita

# 检查显示设置
export DISPLAY=:0

# 运行程序并查看输出
./toxic-gtk 2>&1 | grep -i error
```

### 4. 界面切换段错误
**现象**：切换界面时程序崩溃
**解决**：
```bash
# 使用GDB调试
gdb ./toxic-gtk
(gdb) run
# 重现崩溃后
(gdb) bt
(gdb) info locals
```

### 5. 多设备同步冲突
**现象**：Git合并冲突
**解决**：
```bash
# 查看冲突文件
git status

# 手动解决冲突
git mergetool

# 或使用文本编辑器手动编辑冲突文件
# 然后标记为已解决
git add <冲突文件>
git commit -m "解决合并冲突"
```

## 联系和支持

- **项目主页**：`/home/user/srcs/toxic-gtk`
- **问题跟踪**：查看`ISSUES.md`文档
- **开发讨论**：项目README中的联系方式

## 更新日志

- **2026-03-14**：创建环境配置文档
- **2026-03-14**：添加跨设备开发配置
- **2026-03-14**：添加编辑器配置示例
- **2026-03-14**：添加调试配置和常见问题

---

**文档版本**：1.0.0  
**最后更新**：2026-03-14  
**维护者**：OpenClaw AI Assistant