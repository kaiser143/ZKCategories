# 文档导航（Documentation）

本页列出 `docs/` 中的全部文档与目录结构。返回根目录 [README](../README.md)。

## 文档

| 文档 | 说明 |
|:---|:---|
| [Agent-Rules-Tasks.md](Agent-Rules-Tasks.md) | AI 助手的任务记录（TODO / DONE） |
| [instructions.md](instructions.md) | docs 目录组织规则与阅读顺序 |
| [instructions/behavioral.md](instructions/behavioral.md) | 行为准则（AI 助手与协作者的通用行为规范） |
| [instructions/code.md](instructions/code.md) | Objective-C 通用编码规范 |
| [instructions/category.md](instructions/category.md) | 分类（Category）扩展规范 |
| [instructions/api.md](instructions/api.md) | 公开接口与 API 样式规范 |
| [instructions/testing.md](instructions/testing.md) | 测试、构建与发布规范 |
| [instructions/git.md](instructions/git.md) | Git 提交与版本控制规范 |
| [instructions/task-workflow.md](instructions/task-workflow.md) | 提交前自检清单与工作流 |
| [instructions/documentation.md](instructions/documentation.md) | 文档编写规范 |

## 目录结构

```text
docs/
├── README.md                     # 文档导航（本页）
├── instructions.md               # docs 目录组织规则
├── Agent-Rules-Tasks.md          # AI 助手任务记录（TODO / DONE）
├── instructions/                 # 具体规则文件
│   ├── behavioral.md             # 行为准则（通用行为规范）
│   ├── code.md                   # Objective-C 通用编码规范
│   ├── category.md               # 分类（Category）扩展规范
│   ├── api.md                    # 公开接口与 API 样式规范
│   ├── testing.md                # 测试、构建与发布规范
│   ├── git.md                    # Git 提交与版本控制规范
│   ├── task-workflow.md          # 提交前自检清单与工作流
│   └── documentation.md          # 文档编写规范
├── assets/                       # 文档配图与附件
└── todo/                         # 按日期组织的待办
```

## 阅读顺序

1. [instructions.md](instructions.md) —— 先了解本目录组织规则
2. [instructions/behavioral.md](instructions/behavioral.md) —— 行为准则（任何改动前必读）
3. [instructions/code.md](instructions/code.md) —— Objective-C 通用编码规范
4. [instructions/category.md](category.md) —— 分类（Category）写法、命名、头文件与构建配置同步
5. [instructions/api.md](api.md) —— 公开接口、空值标注、Swift 兼容与注释规范
6. [instructions/testing.md](testing.md) —— 测试、构建、版本发布流程
7. [instructions/git.md](git.md) —— Git 提交与版本控制规范
8. [instructions/task-workflow.md](task-workflow.md) —— 提交前自检清单
9. [instructions/documentation.md](documentation.md) —— 文档编写规范

## 规范原则

- **一致性优先**：与同一目录下已有代码风格保持一致，不做无意义的重构。
- **兼容性优先**：公开 API 只增不删，变更需保留废弃过渡。
- **最小改动**：一次改动只解决一个问题，避免顺带格式化无关文件。
- **可验证**：任何改动都应能通过 `pod lib lint`、`swift build` 或示例工程测试验证。

## 文档维护

- 规范变更时直接修改对应文档，并在提交信息中说明变更原因。
- 新增、重命名或删除文档时，同步更新本页的文档表格与目录树。
- 新增规范文档需同时在根目录 `AGENTS.md` 的文档索引中登记。
