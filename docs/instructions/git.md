# Git 提交与版本控制规范

## 1. 提交信息

- 使用英文短句，聚焦「为什么」，例如 `Add safe indexing helpers to NSArray`。
- 一次提交只解决一个问题，禁止把格式化改动与功能改动混在一起。
- 涉及公开 API 变更时，同步更新 `README.md` 的「使用示例」或「功能模块」章节。

## 2. 提交前

- 逐项确认 [task-workflow.md](task-workflow.md) 的自检清单。
- 至少通过一项构建验证（`pod lib lint` 或 `swift build`）。
- 不提交 `Example/Pods/` 下的第三方代码与构建产物。

## 3. 分支与发布

- 主干分支为 `master`，功能与修复通过分支提交后合并。
- 禁止对已推送的 `master` 执行强推（`--force` / `--force-with-lease`）。
- 发布版本前先更新 `ZKCategories.podspec` 的 `s.version`，再执行 `publish-cocoapods.sh`。
- 版本号遵循语义化版本（SemVer），详见 [testing.md](testing.md)。
- 发布后打 Git 标签并推送远程，标签名与 `s.version` 保持一致（如 `0.4.24`）。

## 4. 禁止事项

- 不修改 Git 全局配置与用户身份。
- 不提交密钥、证书、`.env` 等敏感文件。
- 不在提交信息中夹带无关的格式化说明。
