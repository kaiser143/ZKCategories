# 测试、构建与发布规范

## 1. 构建验证

任何代码改动后，在提交前必须通过以下至少一项验证：

```bash
# CocoaPods 语法与公开 API 校验
pod lib lint ZKCategories.podspec --allow-warnings

# Swift Package Manager 构建
swift build
```

涉及公开头文件变更时，建议还用示例工程真机/模拟器编译一次。

## 2. 测试规范

- 示例工程测试位于 `Example/Tests/`，使用 XCTest，不引入第三方测试框架。
- 新增公开 API 时，应在 `Example/Tests/Tests.m`（或新增测试类）中补充至少一个验证用例。
- 测试用例命名遵循 `test<被测功能>`，如 `testSafeObjectAtIndexReturnsNilWhenOutOfRange`。
- 避免测试依赖网络、本地文件或设备特定状态；不可空返回值、集合越界等场景需覆盖。
- 运行命令（示例）：

```bash
xcodebuild -workspace Example/ZKCategories.xcworkspace \
  -scheme ZKCategories-Example -sdk iphonesimulator \
  -destination 'platform=iOS Simulator,name=iPhone 15' test
```

## 3. 版本与发布

版本号遵循语义化版本（SemVer）：`主版本.次版本.修订号`。

发布流程：

1. 更新 `ZKCategories.podspec` 中的 `s.version`。
2. 更新 `README.md` 的「更新日志」与相关功能说明。
3. 执行发布脚本：

```bash
./publish-cocoapods.sh --dry-run    # 预演，不修改任何内容
./publish-cocoapods.sh              # 交互式发布：递增、提交、打标签、推送、发布 CocoaPods
./publish-cocoapods.sh --yes        # 跳过确认
```

发布脚本会：递增 patch 版本、在 `ZKCategories.podspec` 中提交、打 Git 标签、推送到远程、发布到 CocoaPods trunk。

## 4. 禁忌

- 不在发布同一次提交中混入无关格式化或重构改动。
- 不在未通过 `pod lib lint` 的情况下打标签发布。
- 不修改 `.travis.yml`/`publish-cocoapods.sh` 的路径假设，除非仓库结构发生变化。
