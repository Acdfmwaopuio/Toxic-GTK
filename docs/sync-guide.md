# Toxic-GTK 局域网Git同步指南

本文档提供在局域网内多台设备间同步Toxic-GTK代码的详细方法。

## 目录
1. [同步方案对比](#同步方案对比)
2. [方案一：Git内置SSH服务器](#方案一git内置ssh服务器)
3. [方案二：Git守护进程](#方案二git守护进程)
4. [方案三：SSH+Git钩子自动同步](#方案三sshgit钩子自动同步)
5. [方案四：Syncthing实时同步](#方案四syncthing实时同步)
6. [方案五：Git裸仓库+钩子](#方案五git裸仓库钩子)
7. [最佳实践](#最佳实践)
8. [故障排除](#故障排除)

## 同步方案对比

| 方案 | 复杂度 | 实时性 | 安全性 | 适用场景 |
|------|--------|--------|--------|----------|
| Git SSH服务器 | 中 | 手动 | 高 | 开发团队，需要权限控制 |
| Git守护进程 | 低 | 手动 | 低 | 快速共享，只读访问 |
| SSH+Git钩子 | 高 | 自动 | 高 | 自动同步，CI/CD集成 |
| Syncthing | 中 | 实时 | 中 | 多设备实时同步 |
| Git裸仓库 | 中 | 手动 | 高 | 中央代码仓库 |

## 方案一：Git内置SSH服务器

### 设置步骤

#### 1. 在主机（开发机）上配置
```bash
# 进入项目目录
cd /home/user/srcs/toxic-gtk

# 确保Git仓库已初始化
git init
git add .
git commit -m "初始提交"

# 设置SSH服务器（如果尚未设置）
sudo apt-get install openssh-server
sudo systemctl enable ssh
sudo systemctl start ssh

# 检查SSH服务状态
sudo systemctl status ssh

# 获取主机IP地址
ip addr show | grep inet
```

#### 2. 在客户端（其他设备）上配置
```bash
# 生成SSH密钥（如果尚未生成）
ssh-keygen -t ed25519 -C "your-email@example.com"

# 查看公钥
cat ~/.ssh/id_ed25519.pub

# 将公钥复制到主机的authorized_keys
# 方法1：手动复制
# 方法2：使用ssh-copy-id
ssh-copy-id user@host-ip
```

#### 3. 从客户端克隆仓库
```bash
# 克隆仓库
git clone user@host-ip:/home/user/srcs/toxic-gtk.git toxic-gtk-client

# 或如果使用不同路径
git clone user@host-ip:/path/to/toxic-gtk toxic-gtk-client
```

#### 4. 日常同步操作
```bash
# 在客户端拉取更新
cd toxic-gtk-client
git pull origin master

# 在客户端推送更改
git add .
git commit -m "更新说明"
git push origin master

# 在主机上拉取客户端的更改
cd /home/user/srcs/toxic-gtk
git pull client-branch
```

### 配置SSH免密登录
```bash
# 创建SSH配置文件
vim ~/.ssh/config

# 添加以下内容
Host toxic-gtk-host
    HostName 192.168.1.100  # 主机IP地址
    User user
    IdentityFile ~/.ssh/id_ed25519
    Port 22

# 测试连接
ssh toxic-gtk-host

# 简化Git命令
git remote set-url origin toxic-gtk-host:/home/user/srcs/toxic-gtk
```

## 方案二：Git守护进程

### 设置步骤

#### 1. 在主机上启动Git守护进程
```bash
# 进入项目目录
cd /home/user/srcs/toxic-gtk

# 启动Git守护进程（允许匿名只读访问）
git daemon --verbose --export-all --base-path=/home/user/srcs --reuseaddr --port=9418

# 或作为后台服务运行
git daemon --verbose --export-all --base-path=/home/user/srcs --reuseaddr --port=9418 --detach

# 检查进程
ps aux | grep git-daemon
```

#### 2. 配置系统服务（可选）
创建 `/etc/systemd/system/git-daemon.service`：
```ini
[Unit]
Description=Git Daemon
After=network.target

[Service]
User=user
ExecStart=/usr/bin/git daemon --verbose --export-all --base-path=/home/user/srcs --reuseaddr --port=9418
Restart=always
RestartSec=10

[Install]
WantedBy=multi-user.target
```

启用服务：
```bash
sudo systemctl daemon-reload
sudo systemctl enable git-daemon
sudo systemctl start git-daemon
sudo systemctl status git-daemon
```

#### 3. 在客户端上克隆
```bash
# 克隆仓库（只读）
git clone git://host-ip:9418/toxic-gtk toxic-gtk-client

# 如果使用默认端口
git clone git://host-ip/toxic-gtk toxic-gtk-client
```

#### 4. 防火墙配置
```bash
# 开放9418端口
sudo ufw allow 9418/tcp
sudo ufw reload

# 或使用iptables
sudo iptables -A INPUT -p tcp --dport 9418 -j ACCEPT
```

## 方案三：SSH+Git钩子自动同步

### 设置步骤

#### 1. 配置双向SSH免密登录
```bash
# 在设备A上
ssh-keygen -t ed25519
ssh-copy-id user@device-b-ip

# 在设备B上
ssh-keygen -t ed25519
ssh-copy-id user@device-a-ip

# 测试双向连接
ssh user@device-b-ip "echo '来自设备A的测试'"
ssh user@device-a-ip "echo '来自设备B的测试'"
```

#### 2. 创建同步脚本
创建 `sync-scripts/sync-to-device-b.sh`：
```bash
#!/bin/bash
# 同步到设备B

set -e

echo "=== 开始同步到设备B ==="
echo "时间: $(date)"

# 项目路径
PROJECT_PATH="/home/user/srcs/toxic-gtk"
DEVICE_B="user@device-b-ip"
DEVICE_B_PATH="/home/user/srcs/toxic-gtk"

# 1. 推送更改到设备B
echo "推送更改到设备B..."
cd "$PROJECT_PATH"
git push device-b master

# 2. 在设备B上拉取并构建
echo "在设备B上拉取并构建..."
ssh "$DEVICE_B" "
    cd '$DEVICE_B_PATH' && \
    echo '拉取更新...' && \
    git pull && \
    echo '构建项目...' && \
    cd build-main && \
    make clean && make && \
    echo '构建完成' && \
    echo '设备B同步完成: \$(date)'
"

echo "=== 同步完成 ==="
echo "完成时间: $(date)"
```

创建 `sync-scripts/sync-from-device-b.sh`：
```bash
#!/bin/bash
# 从设备B同步

set -e

echo "=== 从设备B同步 ==="

# 项目路径
PROJECT_PATH="/home/user/srcs/toxic-gtk"
DEVICE_B="user@device-b-ip"
DEVICE_B_PATH="/home/user/srcs/toxic-gtk"

# 从设备B拉取
echo "从设备B拉取更新..."
ssh "$DEVICE_B" "
    cd '$DEVICE_B_PATH' && \
    git bundle create /tmp/toxic-gtk.bundle master
"

scp "$DEVICE_B:/tmp/toxic-gtk.bundle" /tmp/

cd "$PROJECT_PATH"
git pull /tmp/toxic-gtk.bundle master

echo "=== 同步完成 ==="
```

#### 3. 设置Git钩子自动同步
```bash
# 进入项目目录
cd /home/user/srcs/toxic-gtk

# 创建post-commit钩子
cat > .git/hooks/post-commit << 'EOF'
#!/bin/bash
# 提交后自动同步到其他设备

echo "提交完成，开始同步..."

# 运行同步脚本
/path/to/sync-scripts/sync-to-device-b.sh

# 也可以同步到多个设备
# /path/to/sync-scripts/sync-to-device-c.sh

echo "同步完成"
EOF

# 赋予执行权限
chmod +x .git/hooks/post-commit

# 创建post-merge钩子（拉取后自动构建）
cat > .git/hooks/post-merge << 'EOF'
#!/bin/bash
# 合并后自动构建

echo "代码已更新，开始构建..."

cd /home/user/srcs/toxic-gtk/build-main
make clean && make

echo "构建完成"
EOF

chmod +x .git/hooks/post-merge
```

#### 4. 定时自动同步（cron）
```bash
# 编辑cron任务
crontab -e

# 添加以下行（每30分钟同步一次）
*/30 * * * * /path/to/sync-scripts/sync-to-device-b.sh >> /tmp/toxic-sync.log 2>&1

# 查看日志
tail -f /tmp/toxic-sync.log
```

## 方案四：Syncthing实时同步

### 设置步骤

#### 1. 安装Syncthing
```bash
# Debian/Ubuntu
sudo apt-get install syncthing

# Fedora
sudo dnf install syncthing

# Arch Linux
sudo pacman -S syncthing

# 启动Syncthing
syncthing
```

#### 2. 访问Web界面
- 打开浏览器访问：`http://localhost:8384`
- 或远程访问：`http://host-ip:8384`

#### 3. 配置Toxic-GTK文件夹同步
1. 点击"添加文件夹"
2. 文件夹标签：`Toxic-GTK`
3. 文件夹路径：`/home/user/srcs/toxic-gtk`
4. 文件夹类型：标准文件夹
5. 共享设置：选择要同步的设备

#### 4. 设备发现和连接
1. 在设备A上获取设备ID
2. 在设备B上添加设备，输入设备A的ID
3. 接受连接请求
4. 共享Toxic-GTK文件夹

#### 5. 高级配置
创建Syncthing配置文件 `~/.config/syncthing/config.xml` 的备份：
```bash
# 备份配置
cp ~/.config/syncthing/config.xml ~/.config/syncthing/config.xml.backup

# 编辑配置（可选）
vim ~/.config/syncthing/config.xml
```

#### 6. 系统服务配置
创建系统服务 `/etc/systemd/system/syncthing@.service`：
```ini
[Unit]
Description=Syncthing - Open Source Continuous File Synchronization for %I
Documentation=man:syncthing(1)
After=network.target

[Service]
User=%I
ExecStart=/usr/bin/syncthing serve --no-browser --no-restart --logflags=0
Restart=on-failure
SuccessExitStatus=3 4
RestartForceExitStatus=3 4

[Install]
WantedBy=multi-user.target
```

启用服务：
```bash
sudo systemctl daemon-reload
sudo systemctl enable syncthing@user
sudo systemctl start syncthing@user
```

## 方案五：Git裸仓库+钩子

### 设置步骤

#### 1. 创建中央裸仓库
```bash
# 在服务器或某台设备上创建裸仓库
mkdir -p /srv/git/toxic-gtk.git
cd /srv/git/toxic-gtk.git
git init --bare

# 设置权限
sudo chown -R user:user /srv/git/toxic-gtk.git
```

#### 2. 从现有仓库推送
```bash
# 在开发机上
cd /home/user/srcs/toxic-gtk

# 添加远程仓库
git remote add central user@server-ip:/srv/git/toxic-gtk.git

# 推送代码
git push central master
```

#### 3. 在其他设备上克隆
```bash
# 克隆中央仓库
git clone user@server-ip:/srv/git/toxic-gtk.git toxic-gtk

# 添加其他远程仓库
git remote add device-a user@device-a-ip:/home/user/srcs/toxic-gtk
git remote add device-b user@device-b-ip:/home/user/srcs/toxic-gtk
```

#### 4. 设置推送钩子自动同步
在中央仓库创建 `hooks/post-receive`：
```bash
#!/bin/bash
# 中央仓库接收推送后，自动同步到所有设备

echo "中央仓库收到推送，开始同步到所有设备..."

# 设备列表
DEVICES=(
    "user@device-a-ip:/home/user/srcs/toxic-gtk"
    "user@device-b-ip:/home/user/srcs/toxic-gtk"
    "user@device-c-ip:/home/user/srcs/toxic-gtk"
)

# 同步到每个设备
for DEVICE in "${DEVICES[@]}"; do
    echo "同步到: $DEVICE"
    ssh "${DEVICE%:*}" "cd '${DEVICE#*:}' && git pull central master"
done

echo "同步完成"
```

赋予执行权限：
```bash
chmod +x /srv/git/toxic-gtk.git/hooks/post-receive
```

## 最佳实践

### 1. 分支策略
```bash
# 每台设备使用独立功能分支
git checkout -b feature/device-a-interface-fix

# 定期合并到开发分支
git checkout develop
git merge feature/device-a-interface-fix

# 定期同步主分支
git checkout master
git pull origin master
```

### 2. 冲突解决流程
```bash
# 拉取更新时处理冲突
git pull origin master

# 如果有冲突
git status  # 查看冲突文件
git diff    # 查看差异

# 解决冲突（手动编辑文件）
# 然后标记为已解决
git add <冲突文件>
git commit -m "解决合并冲突"

# 或使用合并工具
git mergetool
```

### 3. 备份策略
```bash
# 本地备份
git bundle create toxic-gtk-$(date +%Y%m%d).bundle --all

# 推送到远程仓库（GitHub/GitLab）
git remote add backup https://github.com/yourname/toxic-gtk-backup.git
git push backup master

# 定期备份脚本
cat > backup.sh << 'EOF'
#!/bin/bash
DATE=$(date +%Y%m%d)
cd /home/user/srcs/toxic-gtk
git bundle create /backup/toxic-gtk-$DATE.bundle --all
echo "备份完成: toxic-gtk-$DATE.bundle"
EOF
```

### 4. 代码审查流程
```bash
# 创建拉取请求分支
git checkout -b pr/interface-improvements

# 提交更改
git add .
git commit -m "改进界面切换逻辑"

# 推送到远程
git push origin pr/interface-improvements

# 在其他设备上审查
git fetch origin
git checkout pr/interface-improvements
git log --oneline -10
```

## 故障排除

### 1. SSH连接失败
```bash
# 检查SSH服务
sudo systemctl status ssh

# 检查防火墙
sudo ufw status
sudo ufw allow ssh

# 检查SSH密钥权限
chmod 600 ~/.ssh/id_ed25519
chmod 644 ~/.ssh/id_ed25519.pub
chmod 700 ~/.ssh

# 调试SSH连接
ssh -v user@host-ip
```

### 2. Git同步冲突
```bash
# 查看冲突状态
git status

# 中止合并
git merge --abort

# 重置到合并前状态
git reset --hard HEAD

# 使用ours/theirs策略
git checkout --ours <文件>  # 使用本地版本
git checkout --theirs <文件> # 使用远程版本
```

### 3. Syncthing同步问题
```bash
# 查看Syncthing日志
journalctl -u syncthing@user -f

# 重新扫描文件夹
在Web界面点击"重新扫描"

# 检查文件夹权限
ls -la /home/user/srcs/toxic-gtk
chmod -R 755 /home/user/srcs/toxic-gtk

# 重启Syncthing
sudo systemctl restart syncthing@user
```

### 4. 网络问题
```bash
# 测试网络连接
ping host-ip

# 测试端口
nc -zv host-ip 22    # SSH
nc -zv host-ip 9418  # Git守护进程
nc -zv host-ip 8384  # Syncthing

# 检查路由
traceroute host-ip

# 检查DNS
nslookup host-ip
```

### 5. 性能优化
```bash
# Git大文件处理
git gc --aggressive --prune=now

# 清理未跟踪文件
git clean -fd

# 使用浅克隆
git clone --depth 1 user@host-ip:/path/to/repo

# 配置Git缓存
git config --global core.preloadindex true
git config --global core.fscache true
git config --global gc.auto 256
```

## 总结

选择适合你工作流程的同步方案：
- **个人开发**：方案一（Git SSH）或方案四（Syncthing）
- **团队开发**：方案五（Git裸仓库+钩子）
- **快速共享**：方案二（Git守护进程）
- **自动化流程**：方案三（SSH+Git钩子）

建议结合使用多种方案，