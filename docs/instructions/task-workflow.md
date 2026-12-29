# 提交前自检清单与工作流

## 任务工作流

面向 AI 助手的任务在完成或推进时，在 [docs/Agent-Rules-Tasks.md](../Agent-Rules-Tasks.md) 记录一条 TODO / DONE 行（日期、任务、分支、结果）。

## 提交前自检清单

在 `git commit` 前，请逐项确认：

### 基础检查

- [ ] 文件头注释已补全（文件名、库链接、创建日期、版权）。
- [ ] 使用 4 空格缩进，无 Tab 字符。
- [ ] 提交仅解决一个问题，未混入无关格式化改动。

### 分类扩展检查

- [ ] 新增 `.h` / `.m` 成对创建，文件名符合 `类名+ZKAdd.h/.m`。
- [ ] 新目录已放在 `ZKCategories/Classes/<类名>/` 下。
- [ ] `@implementation` 内已写 `ZKSYNTH_DUMMY_CLASS(类名_ZKAdd)`。
- [ ] 动态属性使用 `ZKSYNTH_DYNAMIC_PROPERTY_OBJECT` / `ZKSYNTH_DYNAMIC_PROPERTY_CTYPE`，无裸关联对象 key。
- [ ] 私有方法与 swizzle 目标方法使用 `_kai_` 前缀，私有辅助类使用 `_KAI` 前缀，均不在公开头文件中暴露。
- [ ] 无与系统方法签名冲突的分类方法（除非为显式 swizzling）。

### 公开接口检查

- [ ] 公开头文件包裹 `NS_ASSUME_NONNULL_BEGIN/END`。
- [ ] 可空参数/返回值显式标注 `nullable`/`nonnull`。
- [ ] 所有公开方法有中文文档注释，复杂方法附 `@code` 示例。
- [ ] 需要时已添加 `NS_SWIFT_NAME(...)`。
- [ ] 废弃方法使用 `ZK_API_DEPRECATED(...)` 并说明替代方案。

### 构建配置同步检查

- [ ] 新增公开头文件已放入 `ZKCategories/include/`。
- [ ] `ZKCategories/Classes/ZKCategories.h` 的 `__has_include` 分支与 `#else` 分支均已 `#import`。
- [ ] 新增子目录已添加到 `Package.swift` 的 `cSettings.headerSearchPath`。
- [ ] 新增系统框架依赖已同步到 `Package.swift` `linkerSettings` 与 `ZKCategories.podspec`。

### 测试与验证检查

- [ ] `pod lib lint ZKCategories.podspec --allow-warnings` 通过。
- [ ] `swift build` 通过（SPM）。
- [ ] 新增公开 API 已在 `Example/Tests/` 中补充用例。
- [ ] 示例工程可正常编译并运行测试。

### 提交信息检查

- [ ] 使用英文短句，聚焦「为什么」。
- [ ] 涉及公开 API 变更时，`README.md` 已同步更新「使用示例」或「功能模块」。

全部打勾后方可提交。
