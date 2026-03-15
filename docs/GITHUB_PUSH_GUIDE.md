# 🚀 Toxic-GTK GitHub 推送指南

> **创建时间**: 2026-03-15  
> **目标仓库**: https://github.com/Acdfmwaopuio/Toxic-GTK

---

## 📋 推送步骤总览

1. **配置 Git 用户信息** (首次使用)
2. **添加 GitHub 远程仓库**
3. **推送主仓库**
4. **推送子模块 libtoxic**
5. **推送子模块 toxic**
6. **验证推送结果**

---

## 步骤 1: 配置 Git 用户信息

如果你还没有配置 Git 用户名和邮箱，先执行：

```bash
# 设置用户名（替换为你的名字）
git config --global user.name "Your Name"

# 设置邮箱（替换为你的 GitHub 邮箱）
git config --global user.email "you@example.com"

# 验证配置
git config --user.name
git config --user.email
```

---

## 步骤 2: 添加 GitHub 远程仓库

### 2.1 选择认证方式

你有两种选择：

#### 方式 A: HTTPS + Personal Access Token (推荐)

**优点**: 配置简单，适合大多数用户  
**缺点**: 需要手动管理 Token

```bash
# 添加远程仓库（使用 HTTPS）
git remote add origin https://github.com/Acdfmwaopuio/Toxic-GTK.git

# 验证远程仓库
git remote -v
# 应该显示:
# origin  https://github.com/Acdfmwaopuio/Toxic-GTK.git (fetch)
# origin  https://github.com/Acdfmwaopuio/Toxic-GTK.git (push)
```

**获取 Personal Access Token**:
1. 访问 https://github.com/settings/tokens
2. 点击 "Generate new token (classic)"
3. 勾选权限：`repo` (Full control of private repositories)
4. 生成 Token，**立即复制保存**（只显示一次）
5. 推送时使用 Token 代替密码

#### 方式 B: SSH Key (推荐长期使用)

**优点**: 一次配置，长期使用，更安全  
**缺点**: 初次配置稍复杂

```bash
# 1. 生成 SSH Key（如果已有可跳过）
ssh-keygen -t ed25519 -C "your_email@example.com"
# 一路回车即可

# 2. 查看公钥
cat ~/.ssh/id_ed25519.pub

# 3. 复制公钥内容，添加到 GitHub
# 访问：https://github.com/settings/keys
# 点击 "New SSH key"，粘贴公钥内容

# 4. 测试 SSH 连接
ssh -T git@github.com
# 应该显示：Hi Acdfmwaopuio! You've successfully authenticated...

# 5. 添加远程仓库（使用 SSH）
git remote add origin git@github.com:Acdfmwaopuio/Toxic-GTK.git

# 6. 验证远程仓库
git remote -v
```

---

## 步骤 3: 推送主仓库

```bash
cd /home/user/sync_codes/toxic-gtk

# 1. 确保所有更改已提交
git status
git add .
git commit -m "准备推送到 GitHub"

# 2. 查看当前分支
git branch
# 应该是 master 或 main

# 3. 推送主仓库（不含子模块）
git push -u origin master

# 或者如果分支名是 main
git push -u origin main
```

**首次推送需要认证**:
- **HTTPS**: 输入 GitHub 用户名和 Personal Access Token
- **SSH**: 自动使用 SSH Key，无需额外操作

---

## 步骤 4: 推送子模块 libtoxic

### 4.1 检查 libtoxic 状态

```bash
cd /home/user/sync_codes/toxic-gtk/libtoxic

# 查看当前状态
git status
git remote -v
git log --oneline -5
```

### 4.2 添加 libtoxic 的远程仓库

**注意**: libtoxic 需要推送到单独的仓库，例如：
`https://github.com/Acdfmwaopuio/libtoxic`

```bash
cd /home/user/sync_codes/toxic-gtk/libtoxic

# 1. 添加远程仓库（选择 HTTPS 或 SSH）
# HTTPS:
git remote add origin https://github.com/Acdfmwaopuio/libtoxic.git

# SSH:
git remote add origin git@github.com:Acdfmwaopuio/libtoxic.git

# 2. 验证远程仓库
git remote -v

# 3. 推送 libtoxic
git push -u origin master
```

### 4.3 更新主仓库的子模块引用

推送 libtoxic 后，回到主仓库更新子模块引用：

```bash
cd /home/user/sync_codes/toxic-gtk

# 更新子模块引用
git add libtoxic

# 提交更新
git commit -m "更新 libtoxic 子模块引用"

# 推送到 GitHub
git push origin master
```

---

## 步骤 5: 推送子模块 toxic

### 5.1 检查 toxic 状态

```bash
cd /home/user/sync_codes/toxic-gtk/toxic

# 查看当前状态
git status
git remote -v
git log --oneline -5
```

### 5.2 添加 toxic 的远程仓库

**注意**: toxic 是第三方项目（TokTok/toxic），如果你要推送自己的 fork：

```bash
cd /home/user/sync_codes/toxic-gtk/toxic

# 1. 添加远程仓库（你的 fork）
# HTTPS:
git remote add origin https://github.com/Acdfmwaopuio/toxic.git

# SSH:
git remote add origin git@github.com:Acdfmwaopuio/toxic.git

# 2. 验证远程仓库
git remote -v

# 3. 推送 toxic
git push -u origin master
```

### 5.3 更新主仓库的子模块引用

```bash
cd /home/user/sync_codes/toxic-gtk

# 更新子模块引用
git add toxic

# 提交更新
git commit -m "更新 toxic 子模块引用"

# 推送到 GitHub
git push origin master
```

---

## 步骤 6: 验证推送结果

### 6.1 检查 GitHub 仓库

访问以下页面验证：

1. **主仓库**: https://github.com/Acdfmwaopuio/Toxic-GTK
2. **libtoxic**: https://github.com/Acdfmwaopuio/libtoxic
3. **toxic**: https://github.com/Acdfmwaopuio/toxic

### 6.2 验证子模块链接

```bash
cd /home/user/sync_codes/toxic-gtk

# 查看子模块配置
cat .gitmodules

# 应该显示:
# [submodule "libtoxic"]
#     path = libtoxic
#     url = https://github.com/Acdfmwaopuio/libtoxic.git
# [submodule "toxic"]
#     path = toxic
#     url = https://github.com/Acdfmwaopuio/toxic.git
```

### 6.3 测试克隆（可选）

```bash
# 在临时目录测试克隆
cd /tmp
git clone --recursive https://github.com/Acdfmwaopuio/Toxic-GTK.git
cd Toxic-GTK

# 验证子模块
git submodule status

# 验证构建
cd build-main
make clean && make
```

---

## 🔧 常见问题

### Q1: 推送时提示 "remote: Repository not found"

**原因**: 仓库不存在或权限不足

**解决**:
1. 确认 GitHub 仓库已创建
2. 检查远程仓库 URL 是否正确
3. 验证认证方式（Token 或 SSH Key）

### Q2: 子模块推送 403 错误

**原因**: 子模块是第三方项目，你没有写入权限

**解决**:
1. Fork 第三方项目到你的 GitHub
2. 更新子模块 URL 指向你的 fork
3. 重新推送

### Q3: 推送后子模块显示为链接而非代码

**原因**: 这是正常的！子模块在 GitHub 上显示为 commit 链接

**验证**: 点击子模块文件夹，应该跳转到对应的子仓库

### Q4: 如何更新已推送的子模块？

```bash
# 在子模块中修改并推送
cd libtoxic
# ...修改代码...
git add .
git commit -m "更新功能"
git push origin master

# 在主仓库中更新引用
cd ..
git add libtoxic
git commit -m "更新 libtoxic 子模块"
git push origin master
```

---

## 📝 完整命令清单

```bash
# === 1. 配置 Git (首次) ===
git config --global user.name "Your Name"
git config --global user.email "you@example.com"

# === 2. 添加主仓库远程 ===
cd /home/user/sync_codes/toxic-gtk
git remote add origin git@github.com:Acdfmwaopuio/Toxic-GTK.git
git remote -v

# === 3. 推送主仓库 ===
git push -u origin master

# === 4. 推送 libtoxic ===
cd libtoxic
git remote add origin git@github.com:Acdfmwaopuio/libtoxic.git
git push -u origin master

# === 5. 更新主仓库子模块引用 ===
cd ..
git add libtoxic
git commit -m "更新 libtoxic 引用"
git push origin master

# === 6. 推送 toxic (如果需要) ===
cd toxic
git remote add origin git@github.com:Acdfmwaopuio/toxic.git
git push -u origin master

# === 7. 再次更新主仓库 ===
cd ..
git add toxic
git commit -m "更新 toxic 引用"
git push origin master
```

---

## 🎯 推送后的 GitHub 仓库结构

推送成功后，你的 GitHub 仓库应该是：

```
https://github.com/Acdfmwaopuio/Toxic-GTK
├── src/                    # 源代码
├── include/                # 头文件
├── docs/                   # 文档
├── libtoxic →              # 子模块链接
│   └── https://github.com/Acdfmwaopuio/libtoxic
├── toxic →                 # 子模块链接
│   └── https://github.com/Acdfmwaopuio/toxic
└── README.md
```

---

## ✅ 检查清单

- [ ] Git 用户信息已配置
- [ ] SSH Key 或 Personal Access Token 已配置
- [ ] 主仓库远程已添加
- [ ] 主仓库已推送
- [ ] libtoxic 远程已添加
- [ ] libtoxic 已推送
- [ ] 主仓库 libtoxic 引用已更新
- [ ] toxic 远程已添加（如果需要）
- [ ] toxic 已推送（如果需要）
- [ ] 主仓库 toxic 引用已更新
- [ ] GitHub 仓库页面验证通过

---

*推送指南 v1.0 - 2026-03-15*
