# 公开接口与 API 样式规范

## 1. 头文件结构

每个公开头文件标准骨架：

```objc
#import <UIKit/UIKit.h>   // 或 <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface NSObject (ZKAdd)

/// 文档注释

- (nullable id)safePerform:(SEL)selector;

@end

NS_ASSUME_NONNULL_END
```

要求：

- 必须包裹 `NS_ASSUME_NONNULL_BEGIN/END`。
- 根对象类型默认 `nonnull`，可空参数/返回值必须显式 `nullable` / `nonnull`。
- `@property` 明确 `nonatomic`，对象类型标注 `strong/weak/copy`，常量值标注 `readonly`（适用）。
- `#pragma mark` 用于分组相关方法，前缀使用 `:. ` 风格，如 `#pragma mark - :. URL`（与库内现有风格一致）。
- 不在头文件内放置实现细节；私有类型声明放在对应 `.m` 的顶部。

## 2. API 文档注释

公开方法必须写文档注释，格式如下：

```objc
/**
 移除所有子视图。

 @warning 切勿在视图的 drawRect: 方法内调用此方法。
 */
- (void)removeAllSubviews;
```

要素：

- 第一行为方法用途的概述，以句号结尾。
- 可选字段：`@param`、`@return`、`@warning`、`@discussion`、`@code`/`@endcode`。
- 复杂算法或版本逻辑的方法，在注释中给出输入输出示例（如 `NSString+ZKAdd` 的版本比较示例）。
- 注释使用中文，术语与库内现有措辞一致。

## 3. 命名与 Swift 兼容

- 方法名小驼峰，使用完整英文单词，避免缩写，参数名说明用途。
- Objective-C 方法名若与 Swift 名称冲突或希望更简洁，使用 `NS_SWIFT_NAME(...)`：

```objc
- (NSString *)stringByURLEncoding NS_SWIFT_NAME(URLEncoding());
```

- 分类方法统一以 `ZKAdd` 分类名结尾；无前缀内部辅助方法仅允许在私有分类内。

## 4. 废弃与替代

不得直接删除公开方法。废弃方法须：

- 用 `ZK_API_DEPRECATED(替代方法名)` 标注；
- 在注释中说明替代方案，并保留旧方法实现至少一个大版本周期。

示例：

```objc
- (NSComparisonResult)versionStringCompare:(NSString *)other ZK_API_DEPRECATED(ZKVersion);
```

## 5. 可空与类型注解

| 场景 | 注解 |
| --- | --- |
| 可能返回 nil 的方法 | `(nullable ...)` |
| 不应传入 nil 的参数 | `(nonnull ...)` |
| 可空，不强制非空调用方 | `(nullable ...)` |
| 未在 `NS_ASSUME_NONNULL` 内的类型 | 显式标注 `nullable`/`nonnull`/`null_unspecified` |
| 集合元素类型可空 | `NSArray<nullable id> *` |
| 错误信息返回 | `(nullable NSError *)error` |

## 6. 不允许的写法

- 头文件内 `#import` 无关头（引入传递依赖）。
- 裸字符串作为关联对象 key。
- 公开 API 使用 `id` 且未文档说明期望类型（除非真正泛型）。
- 直接 `NSLog` 用于调试输出（统一用 `ZKLog`）。
- 新增全局函数/常量不加 `ZK` 前缀。
