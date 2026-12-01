<div align="center">

  # linux-minesweeper
  <i>在 Linux 上玩 Windows 7 扫雷</i>

  <p>
    使用 Qt6 忠实复刻 Windows 7 扫雷，采用原版游戏素材——方块、地雷、旗帜、计数器和窗口边框均取自 <a href="https://github.com/Lmy0217/Minesweeper">Lmy0217/Minesweeper</a> 提取的精灵图。搭配 <a href="https://github.com/aeroshell-desktop/aerothemeplasma">AeroThemePlasma</a> 使用效果最佳。
  </p>

  <p>
    本项目是基于 <a href="https://github.com/actuallyaridan/linux-minesweeper">actuallyaridan/linux-minesweeper</a> 项目的汉化分支，对照了原版 Windows 7 扫雷的中文字符串并进行了替换
  </p>

  <p>
    <a href="./README_en.md">English</a> | <a href="./README.md">中文</a
  </p>

</div>
<br>

> [!NOTE]
> **面向 CachyOS / Arch Linux 构建。** 仅需 Qt6 Widgets 和 Multimedia（用于声音），因此在任何提供 Qt6 软件包的发行版上应可直接构建。

| | | |
|:-------------------------:|:-------------------------:|:-------------------------:|
| <img src="./screenshots/blue.png" alt="蓝色主题下正在进行中的初级棋盘，展示 Windows 7 边框、数字方块以及计时和地雷计数器。"> | <img src="./screenshots/bosnia.png" alt="波斯尼亚难度：24x30 棋盘，192 颗地雷，背景隐约显示波斯尼亚国旗。"> | <img src="./screenshots/green.png" alt="同一棋盘在绿色主题下的样子，绿色是可选外观之一。"> |

## 安装

### Arch / CachyOS（AUR）

```bash
yay -S linux-minesweeper
```

### 预编译二进制文件

从 [Releases](https://github.com/actuallyaridan/linux-minesweeper/releases/latest) 页面下载适合你架构的最新二进制文件，并放到 `$PATH` 中的某个目录：

```bash
chmod +x MineSweeper-x86_64
sudo mv MineSweeper-x86_64 /usr/local/bin/MineSweeper
```

## 构建

```bash
sudo pacman -S qt6-base qt6-multimedia cmake
cmake -B build
cmake --build build -j
./build/MineSweeper
```

## 功能特性

- Windows 7 外观，取自 Windows 7 精灵图：带有悬停高亮和按下状态的真实方块，凸起方块在已翻开格子上投下的阴影，真实的边框背景，以及带有时钟和地雷按钮的深蓝色计时/地雷计数器
- Windows 7 音效：新开局发牌声、连锁翻开的水波声、插旗点击声，以及失败时的三段爆炸声（可在选项中开关）
- Windows 7 动画：每个新棋盘都会从四角呈波浪状弹出方块完成发牌，连锁翻开向外扩散，失败时触发完整的地雷连锁——命中的地雷先爆炸，其余地雷以它为中心呈环状依次引爆（点击可跳过）
- Windows 7 规则：第一次翻开的格子永远不是地雷，支持旗帜和问号、快速展开已满足条件数字周围的格子（中键或左右键同时按下），胜利后自动插旗
- 初级（9×9，10 颗雷）、中级（16×16，40 颗雷）和高级（16×30，99 颗雷）预设，另支持最多 24×30、668 颗雷的自定义棋盘
- **波斯尼亚**难度（24×30，192 颗雷）：只有真正的扫雷高手才能通关——雷区背景上隐约绘有波斯尼亚国旗。我的父母来自那里，那是世界上地雷污染最严重的国家之一。你能比三十年后仍在开展排雷工作的真实排雷队更快地清空这片雷区吗？
- 按难度记录的终身统计：游玩/获胜局数、胜率、最佳时间和连胜纪录
- 棋盘随窗口缩放，和原版一样
- 胜负对话框带“再来一局”，难度和选项会在多次启动之间保留

## 操作

| 输入 | 操作 |
|-------|--------|
| 左键单击 | 翻开格子 |
| 右键单击 | 旗帜 → 问号 → 清除 |
| 中键单击（或左右键同时按下） | 快速展开已满足条件数字周围的格子 |
| <kbd>F2</kbd> | 新游戏 |
| <kbd>F4</kbd> | 统计 |
| <kbd>F5</kbd> | 选项 |

## WSL（Windows-alike Software for Linux，类 Windows 软件 for Linux）系列的一部分

来自原作者 actuallvaridan 的推荐，要不要也看看？

- [Linux 设备管理器](https://github.com/actuallyaridan/linux-devmgmt)
- [Linux 控制面板](https://github.com/actuallyaridan/linux-control)
- Linux 扫雷
