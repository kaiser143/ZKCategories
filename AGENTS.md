# AGENTS.md

本文件面向 AI 编程助手与协作者，是 **ZKCategories** 仓库的根入口说明。
所有代码规范集中在 [`docs/instructions/`](docs/instructions/) 下，改动前请先阅读对应文档；文档目录本身的使用规则见 [`docs/instructions.md`](docs/instructions.md)。

## 项目简介

ZKCategories 是一个 Objective-C 分类库，为 Foundation / UIKit 等系统类提供便捷扩展。
每个分类统一以 `+ZKAdd` 结尾，公开头文件同时存在于 `ZKCategories/Classes` 与 `ZKCategories/include`。

- 语言：Objective-C（ARC）
- 支持平台：iOS 9+（SPM 声明）/ iOS 15+（podspec 声明）
- 分发方式：CocoaPods（`Core` 默认子模块 + `ZKKVOSAFE` 子模块）、Swift Package Manager

## 目录结构

```text
ZKCategories/
├── Classes/          # 分类实现（.h/.m），按「被扩展类」分子目录
│   ├── NSString/NSString+ZKAdd.h/.m
│   ├── UIView/UIView+ZKAdd.h/.m
│   ├── ZKCategories.h        # 汇总导入头
│   ├── ZKCategoriesMacro.h   # 公共宏
│   ├── ZKCGUtilities.h/.m    # CG 工具
│   ├── ZKHelper.h/.m         # 运行时辅助
│   ├── ZKUIConstants.h       # UI 常量
│   └── ZKUnicode.h/.m        # Unicode 辅助
├── include/          # 公开头文件镜像（SPM publicHeadersPath）
└── Assets/           # 资源

Example/              # 示例工程与测试（XCTest）
docs/                 # 代码规范与流程文档（见下）
Package.swift         # SPM 配置
ZKCategories.podspec  # CocoaPods 配置
publish-cocoapods.sh  # 版本递增、打标签、发布脚本
```

## 文档索引

| 文档 | 说明 |
| --- | --- |
| [docs/README.md](docs/README.md) | 文档导航（索引 + 目录树） |
| [docs/instructions.md](docs/instructions.md) | docs 目录组织规则与阅读顺序 |
| [docs/instructions/behavioral.md](docs/instructions/behavioral.md) | 行为准则（任何改动前必读） |
| [docs/instructions/code.md](docs/instructions/code.md) | Objective-C 通用编码规范 |
| [docs/instructions/category.md](docs/instructions/category.md) | 分类（Category）扩展规范 |
| [docs/instructions/api.md](docs/instructions/api.md) | 公开接口与 API 样式规范 |
| [docs/instructions/testing.md](docs/instructions/testing.md) | 测试、构建与发布规范 |
| [docs/instructions/git.md](docs/instructions/git.md) | Git 提交与版本控制规范 |
| [docs/instructions/task-workflow.md](docs/instructions/task-workflow.md) | 提交前自检清单与工作流 |
| [docs/instructions/documentation.md](docs/instructions/documentation.md) | 文档编写规范 |
| [docs/Agent-Rules-Tasks.md](docs/Agent-Rules-Tasks.md) | AI 助手任务记录（TODO / DONE） |

## 硬性约束（必须遵守）

1. **新增分类必须成对创建 `.h` / `.m`**，文件名格式为 `类名+ZKAdd.h/.m`，放在 `Classes/<类名>/` 下。
2. **公开头文件需同步到 `ZKCategories/include/`**，并在 `ZKCategories.h` 的 `__has_include` 与 `else` 两个分支都加入 `#import`。
3. **新增子目录需同步到 `Package.swift` 的 `cSettings.headerSearchPath`**，否则 SPM 构建失败。
4. **每个 `.m` 的 `@implementation` 前必须写 `ZKSYNTH_DUMMY_CLASS(类名_ZKAdd)`**，避免静态库分类被链接器裁剪。
5. **公开头文件必须包裹 `NS_ASSUME_NONNULL_BEGIN/END`**，可空返回值显式标注 `nullable`。
6. **分类方法名不得与系统方法冲突**；私有方法与 swizzle 目标方法使用 `_kai_` 前缀，私有辅助类使用 `_KAI` 前缀，均仅在 `.m` 内声明。
7. **禁止新增第三方依赖**；仅允许依赖系统框架，且新依赖需同步到 `Package.swift` 与 `ZKCategories.podspec`。
8. **修改公开 API 时不得破坏既有签名**，废弃方法使用 `ZK_API_DEPRECATED` 标注替代实现。

详细规则见 [docs/instructions/](docs/instructions/) 下对应文件。

## 常用命令

```bash
# CocoaPods 本地校验
pod lib lint ZKCategories.podspec --allow-warnings

# Swift Package Manager 构建
swift build

# 运行示例工程测试（需已安装 Xcode 模拟器）
xcodebuild -workspace Example/ZKCategories.xcworkspace \
  -scheme ZKCategories-Example -sdk iphonesimulator \
  -destination 'platform=iOS Simulator,name=iPhone 15' test

# 发布新版本（递增 podspec 版本、提交、打标签、推送并发布）
./publish-cocoapods.sh --dry-run
```

## 提交规范

- 提交信息使用英文短句，聚焦「为什么」，例如 `Add safe indexing helpers to NSArray`。
- 一次提交只解决一个问题，禁止把格式化改动与功能改动混在一起。
- 涉及公开 API 变更时，同步更新 `README.md` 的「使用示例」或「功能模块」章节。
- 发布版本前先更新 `ZKCategories.podspec` 的 `s.version`，再执行发布脚本。
- 完整规则见 [docs/instructions/git.md](docs/instructions/git.md)。

## 给 AI 助手的操作提示

- 任何改动前先完整阅读 [docs/instructions/behavioral.md](docs/instructions/behavioral.md)（行为准则），再按需阅读具体规范。
- 改动前先读对应 `Classes/<类名>/` 目录下的现有实现，保持同文件风格一致。
- 新增方法优先复用已有宏（`weakify/strongify`、`ZKSYNTH_DYNAMIC_PROPERTY_OBJECT`、`ZK_API_DEPRECATED` 等）。
- 注释使用中文，方法用途与关键参数按 [docs/instructions/api.md](docs/instructions/api.md) 的格式书写。
- 不要改动 `Example/Pods/` 下的第三方代码；示例工程改动仅限 `Example/ZKCategories/`。
- 任务推进记录写入 [docs/Agent-Rules-Tasks.md](docs/Agent-Rules-Tasks.md)。
- 完成后按 [docs/instructions/task-workflow.md](docs/instructions/task-workflow.md) 逐项自检。
