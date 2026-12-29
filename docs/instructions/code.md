# Objective-C 通用编码规范

## 1. 文件头注释

所有 `.h` / `.m` 文件顶部保留统一文件头，年份与作者沿用模板：

```objc
//
//  NSString+ZKAdd.h
//  ZKCategories(https://github.com/kaiser143/ZKCategories.git)
//
//  Created by Kaiser on 2016/11/21.
//  Copyright © 2016年 Kaiser. All rights reserved.
//
```

## 2. 缩进与排版

- 使用 4 个空格缩进，不使用 Tab。
- 单个方法或函数不超过约 80 行，过长时拆分为私有辅助方法或函数。
- 连续赋值、属性声明等使用对齐或按逻辑分组，保持与同文件一致。
- 大括号不单独成行：`if (...) {`、`- (void)foo {`。

## 3. 命名约定

| 类别 | 约定 | 示例 |
| --- | --- | --- |
| 分类文件 | `类名+ZKAdd.h/.m` | `UIView+ZKAdd.h` |
| 分类名 | `ZKAdd`，同一类可另起私有分类名（如 `ZKRuntime`） | `@interface NSObject (ZKRuntime)` |
| 私有实现类 | `_KAI` 前缀 + 大驼峰，仅在 `.m` 内声明 | `_KAIBlockExecutor`、`_KAIBarButtonItemBlockTarget` |
| 私有方法 / swizzle 目标方法 | `_kai_` 前缀 + 小驼峰，仅在 `.m` 内实现 | `_kai_description`、`_kai_layoutSubviews`、`_kai_addObserver:forKeyPath:options:context:` |
| 私有静态函数 | `_kai_` 前缀 + 小驼峰，仅在 `.m` 内使用；`ZK` 前缀为历史代码，新增统一使用 `_kai_` | `_kai_CGImageSourceGetGIFFrameDelayAtIndex` |
| 公共宏 | 全大写 `ZK` 前缀 | `ZKLog`、`ZK_CLAMP`、`ZKSYNTH_DUMMY_CLASS` |
| 属性 | 小驼峰，布尔属性用 `is/has/should` 开头 | `visibleAlpha`、`isValidURL` |
| 关联对象 key | 使用 `@selector(...)` 或静态变量，禁止裸字符串 | 见 `ZKSYNTH_DYNAMIC_PROPERTY_OBJECT` |

私有类与方法使用两组不同前缀，注意大小写区别：

- **私有方法 / swizzle 目标方法 / 私有静态函数**：`_kai_`（小写，带分隔下划线），如 `_kai_description`、`_kai_initWithStyle:reuseIdentifier:`。
- **私有辅助类**：`_KAI`（大写，大驼峰），如 `_KAIKVOProxy`、`_KAIBlockExecutor`。
- 历史代码中的 `__kai_` 等双下划线写法视为遗留，新增或修改私有方法时统一改用 `_kai_`。

## 4. 内存与线程

- 全部文件启用 ARC，不手动 `retain/release/autorelease`。
- block 强引用 `self` 导致循环引用风险时，使用本库宏 `weakify(self)` / `strongify(self)`。
- 涉及 UI 的公开方法默认在主线程调用；跨线程回调需显式切回主线程（使用 `dispatch_async_on_main_queue`）。
- 单例、缓存、共享可变状态访问需加锁或用串行队列保护。
- `@property` 优先使用 `nonatomic`；对象类型明确 `strong/weak/copy`，禁止使用 `retain`。

## 5. 空值与容错

- 公开方法对 `nil` 入参应保持安全（不崩溃），对可空返回值显式标注 `nullable`。
- 集合类扩展提供安全访问（越界返回 `nil`），不得直接抛异常。
- 避免对 `NSMutableArray/NSMutableDictionary/NSMutableSet` 直接插入 `nil`，需先判断。
- 网络、JSON、运行时相关逻辑需考虑异常输入。

## 6. 日志与断言

- 调试日志统一使用 `ZKLog`，禁止直接 `NSLog`。
- 参数前置条件使用 `ZKAssertNotNil` / `ZKAssertMainThread` 等宏，避免裸 `NSAssert`。
- 生产逻辑禁止依赖断言副作用。

## 7. 依赖与导入

- 头文件导入顺序：系统框架 → 本库公共头 → 本库私有头 → 第三方头（本库当前不引入第三方）。
- `.m` 内优先导入自己的 `.h`，再导入依赖的分类头。
- 不在头文件中 `#import` 无关的 `.m` 或实现细节。
- 禁止新增第三方依赖；需要系统框架时同步更新 `Package.swift` 的 `linkerSettings` 与 `ZKCategories.podspec` 的 `s.frameworks` / `s.libraries`。
