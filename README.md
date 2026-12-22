# 斗地主（控制台版）· C++

> 一个用 C++17 从零实现的命令行斗地主游戏，内置牌型识别引擎、回合制状态机和单元测试，能在 Windows 终端里和两个 AI 农民对战。

## ✨ 项目简介

这是我在学习 C++ 时做的一个完整练手项目：从**发牌 → 叫地主 → 出牌 → 胜负结算**的完整对局流程，全部自己实现，没有依赖任何第三方库。核心难点在于**牌型识别**（尤其是「飞机带翅膀」这类复合牌型）和**状态机**的回合流转。

## 🛠️ 技术栈

| 类别 | 具体内容 |
|------|----------|
| 语言 | C++17（STL：`std::vector`、`std::map`、`std::algorithm`） |
| 构建 | CMake ≥ 3.15 + CMake Presets（MSVC / Visual Studio） |
| 测试 | `assert` 驱动的单元测试（独立可执行文件 `test_pattern`） |
| 平台 | Windows 10/11 控制台，UTF-8 中文输出（`SetConsoleOutputCP(CP_UTF8)` + MSVC `/utf-8`） |
| 依赖 | 无第三方库 |

## 👤 我负责的部分

独立完成全部工作：规则梳理与建模、牌型识别引擎、回合状态机、AI 出牌策略、控制台交互、单元测试与 CMake 构建配置。

## 🖥️ 运行画面

![运行截图](screenshot.png)

## 🚀 怎么编译运行

### 环境要求

- Windows 10/11
- Visual Studio 2022（含「使用 C++ 的桌面开发」工作负载，自带 CMake + MSVC）
- CMake ≥ 3.15

### 编译

```bash
# 在项目根目录执行（使用 Visual Studio 的开发者命令提示符，或直接配置 CMake Presets）
cmake --preset x64-debug
cmake --build out/build/x64-debug
```

> 项目已配置好 `CMakePresets.json`，用 VS 打开项目目录即可自动识别，按 F5 直接构建运行。

### 运行

```bash
# 控制台对战（你 vs 两个 AI 农民）
.\out\build\x64-debug\doudizhu_console.exe

# 运行单元测试
.\out\build\x64-debug\test_pattern.exe
```

### 操作说明

| 输入 | 含义 |
|------|------|
| `1` / `0` | 叫地主 / 不叫 |
| `0 3 5` | 打出索引为 0、3、5 的三张牌（空格分隔） |
| `pass` | 过牌 |
| `hint` | 让 AI 给你出牌建议 |

## 🃏 实现了哪些牌型

| 牌型 | 说明 | 示例 |
|------|------|------|
| 单张 | Single | `5` |
| 对子 | Pair | `55` |
| 三张 | Triple | `555` |
| 三带一 | Triple with single | `5553` |
| 三带一对 | Triple with pair | `55533` |
| 顺子 | Straight（≥5 张连续） | `34567` |
| 连对 | Straight pair（≥3 对连续） | `334455` |
| 飞机（裸） | Plane | `333444` |
| 飞机带单 | Plane with singles | `33344456` |
| 飞机带对 | Plane with pairs | `3334445566` |
| 炸弹 | Bomb（四张相同） | `5555` |
| 王炸 | Rocket（大小王） | `SJ BJ` |

**牌型识别引擎的核心难点**是「飞机带翅膀」：它不是简单判断「有几个三张」，而是用**剥离法**——先找出所有 `count ≥ 3` 的点数，枚举其中所有连续的三张序列，再扣掉这些三张后验证剩下的牌是否恰好是 `len` 个单张（带单）或 `len` 个对子（带对）。这套逻辑在 `src/Pattern.cpp` 的 `identifyPattern()` 里，配合 `canBeat()` 完成「能不能压过上家」的判断（同牌型比大小、炸弹/王炸的特殊优先级、顺子/连对/飞机要求长度一致）。

## 🧱 分层设计

```
doudizhu-cpp/
├── src/
│   ├── Card.h/.cpp          # 牌的数据结构（点数 Rank + 花色 Suit）与展示
│   ├── Pattern.h/.cpp       # 牌型识别引擎 + 大小比较（纯逻辑，无 IO）
│   ├── GameController.h/.cpp # 游戏状态机（发牌/叫地主/出牌/结算）
│   └── main.cpp             # 控制台 UI + AI 出牌策略 + 交互循环
├── tests/
│   └── test_pattern.cpp     # 牌型识别的单元测试（assert 驱动）
├── CMakeLists.txt           # 构建脚本（core 库 + 两个可执行文件）
├── CMakePresets.json        # VS/CMake 多配置预设
└── .gitignore
```

分层遵循**「逻辑与 UI 分离」**原则：

1. **`game_core` 静态库**：`Card`、`Pattern`、`GameController` 三个模块构成纯逻辑内核，不包含任何输入输出，方便测试和复用。
2. **`doudizhu_console` 可执行文件**：只负责控制台交互和 AI 策略，通过 `GameController` 的公开接口驱动游戏，不碰底层规则。
3. **`test_pattern` 可执行文件**：独立测试入口，用 `assert` 覆盖所有牌型的正例与反例（合法/非法顺子、飞机带单/带对、炸弹压单张、王炸压炸弹、长度不同的顺子不能比等）。

这种设计的好处是：规则层可以被单元测试直接覆盖，未来想把控制台换成图形界面（Qt / Web），只需要重写 `main.cpp`，内核完全不动。

## 📝 已知限制

- AI 出牌策略较简单（自由出牌时优先出最小单张），不是最优解，但能满足对局完整性。
- 控制台中文显示依赖 `SetConsoleOutputCP(CP_UTF8)`，建议在 Windows Terminal 或代码页 65001 下运行，否则中文可能乱码。
- 当前仅支持单人（你）对战两个 AI，暂未实现 3 人联机或联网对战。

## 📄 许可证

MIT License
