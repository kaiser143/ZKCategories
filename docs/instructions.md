# docs 目录说明

本文件说明 `docs/` 目录的组织规则。所有代码规范、流程文档与 AI 助手规则均集中在本目录，开始修改代码前请先阅读对应文档。

## 目录结构

```
docs/
├── README.md                     # 文档导航（索引表格 + 目录树）
├── instructions.md               # 本文件：docs 目录组织规则
├── Agent-Rules-Tasks.md          # AI 助手任务记录（TODO / DONE）
├── instructions/                 # 具体规则文件（按主题拆分）
│   ├── behavioral.md             # 行为准则（通用行为规范，任何改动前必读）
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

## 组织规则

1. **规则文件放 `instructions/`**：具体规范、流程、清单类文档放入 `docs/instructions/`，文件名用小写短横线（kebab-case），如 `task-workflow.md`。
2. **导航页 `README.md`**：列出全部文档与目录树；新增、重命名或删除文档时同步更新。
3. **本文件 `instructions.md`**：说明 `docs/` 目录本身的使用与维护规则，不承载具体编码规范。
4. **任务记录 `Agent-Rules-Tasks.md`**：AI 助手任务进度记录（TODO / DONE），格式见文件内说明。
5. **附件放 `assets/`**：图片、示意图等放在 `docs/assets/`，Markdown 中用最短相对路径引用。
6. **待办放 `todo/`**：按日期目录组织：`docs/todo/YYYYMMDD/<任务名>.md`。
7. **行数限制**：单个规则文件建议不超过 200 行；超长时按主题拆分并互相链接。
8. **单一来源**：同一规则只在一处维护，其他地方引用链接，不复制副本。

## 阅读顺序

1. [instructions/behavioral.md](instructions/behavioral.md) —— 行为准则（任何改动前必读）
2. [instructions/code.md](instructions/code.md) —— Objective-C 通用编码规范
3. [instructions/category.md](instructions/category.md) —— 分类扩展规范
4. [instructions/api.md](instructions/api.md) —— 公开接口与 API 样式规范
5. [instructions/testing.md](instructions/testing.md) —— 测试、构建与发布规范
6. [instructions/git.md](instructions/git.md) —— Git 提交与版本控制规范
7. [instructions/task-workflow.md](instructions/task-workflow.md) —— 提交前自检清单与工作流
8. [instructions/documentation.md](instructions/documentation.md) —— 文档编写规范

## 规范原则

- **一致性优先**：与同一目录下已有代码风格保持一致，不做无意义的重构。
- **兼容性优先**：公开 API 只增不删，变更需保留废弃过渡。
- **最小改动**：一次改动只解决一个问题，避免顺带格式化无关文件。
- **可验证**：任何改动都应能通过 `pod lib lint`、`swift build` 或示例工程测试验证。

## 文档维护

- 规范变更时直接修改本目录对应文档，并在提交信息中说明变更原因。
- 新增规范文档需在 `docs/README.md` 的文档表格与目录树中登记，并在根目录 `AGENTS.md` 的文档索引中补充链接。
