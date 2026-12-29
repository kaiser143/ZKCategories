# 分类（Category）扩展规范

ZKCategories 的每个扩展都以分类形式提供，本章规定新增、修改分类的固定步骤与构造要求。

## 1. 目录与文件布局

- 每个被扩展的系统类对应 `ZKCategories/Classes/<类名>/` 目录。
- 目录内放置 `类名+ZKAdd.h` 与 `类名+ZKAdd.m`。
- 若类有内部私有类型/辅助类，放在同一个 `.m` 内，私有类以 `_KAI` 前缀命名、私有方法与静态函数以 `_kai_` 前缀命名，不暴露到公开头。

示例：

```
ZKCategories/Classes/UIView/UIView+ZKAdd.h
ZKCategories/Classes/UIView/UIView+ZKAdd.m
```

## 2. 必须同步的四处位置

新增或调整分类时，以下位置需同时更新，缺一不可：

1. `ZKCategories/Classes/<类名>/类名+ZKAdd.h/.m`
2. `ZKCategories/include/类名+ZKAdd.h`（公开头镜像）
3. `ZKCategories/Classes/ZKCategories.h` 中 `__has_include(<ZKCategories/ZKCategories.h>)` 与 `#else` 两个分支均补 `#import`
4. `Package.swift` 的 `cSettings.headerSearchPath` 补新子目录路径（仅新增目录时需要）

若漏掉第 2、3 步，CocoaPods 引入方会找不到头文件；漏掉第 4 步，SPM 构建失败。

## 3. 实现模板

```objc
//
//  UIView+ZKAdd.h
//  ZKCategories(https://github.com/kaiser143/ZKCategories.git)
//
//  Created by Kaiser on 2016/10/12.
//  Copyright © 2016年 Kaiser. All rights reserved.
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface UIView (ZKAdd)

/// 移除所有子视图。
- (void)removeAllSubviews;

@end

NS_ASSUME_NONNULL_END
```

```objc
//
//  UIView+ZKAdd.m
//  ZKCategories(https://github.com/kaiser143/ZKCategories.git)
//
//  Created by Kaiser on 2016/10/12.
//  Copyright © 2016年 Kaiser. All rights reserved.
//

#import "UIView+ZKAdd.h"
#import "ZKCategoriesMacro.h"

@implementation UIView (ZKAdd)

ZKSYNTH_DUMMY_CLASS(UIView_ZKAdd)

- (void)removeAllSubviews {
    [self.subviews makeObjectsPerformSelector:@selector(removeFromSuperview)];
}

@end
```

## 4. 避免分类被裁剪：`ZKSYNTH_DUMMY_CLASS`

仅包含分类的静态库在链接时可能丢失分类中的方法。**每个实现分类的 `.m`，在 `@implementation` 后必须声明一次 `ZKSYNTH_DUMMY_CLASS(类名_ZKAdd)`**，例如：

```objc
@implementation NSString (ZKAdd)

ZKSYNTH_DUMMY_CLASS(NSString_ZKAdd)
```

## 5. 动态属性（关联对象）

分类无法添加实例变量，需要属性时优先使用本库提供的宏：

```objc
@property (nonatomic, strong) NSString *stringProperty;
@property (nonatomic, strong) UIColor *highlightColor;

@implementation NSObject (ZKAdd)

ZKSYNTH_DYNAMIC_PROPERTY_OBJECT(highlightColor, setHighlightColor, RETAIN_NONATOMIC, UIColor *)

@end
```

C 类型属性使用 `ZKSYNTH_DYNAMIC_PROPERTY_CTYPE`：

```objc
ZKSYNTH_DYNAMIC_PROPERTY_CTYPE(myPoint, setMyPoint, CGPoint)
```

要求：

- 宏调用需在 `#import <objc/runtime.h>` 之后。
- 属性 key 由宏内部以 `_cmd` 生成，禁止自行使用裸字符串 key。
- 需要 KVO 支持时宏内已包含 `willChangeValueForKey` / `didChangeValueForKey`。

## 6. 方法冲突与私有方法

- 分类方法名不得覆盖系统同签名方法，除非明确用于 swizzling 且以专用分类（如 `ZKRuntime`）隔离。
- swizzling 需保证幂等（防止重复交换）并考虑线程安全。
- 私有方法与 swizzle 原实现方法统一以 `_kai_` 前缀命名（小写，如 `_kai_description`、`_kai_layoutSubviews`、`_kai_addObserver:forKeyPath:options:context:`），私有辅助类以 `_KAI` 前缀命名（大驼峰，如 `_KAIKVOProxy`），避免污染全局选择器。
- 历史代码中的 `__kai_`（双下划线）写法视为遗留，新增或修改时统一使用 `_kai_`。
- swizzle 原实现方法内部需调用自身以触发原逻辑，参考 `ZKUnicode.m` 的写法：

```objc
+ (void)load {
    [self swizzleMethod:@selector(description) withMethod:@selector(_kai_description)];
}

- (NSString *)_kai_description {
    return [[self _kai_description] stringByReplaceUnicode];
}
```

## 7. 兼容子模块与编译开关

- `ZKKVOSAFE` 子模块通过宏 `KVOSAFE=1` 控制 KVO 防闪退逻辑，相关代码用 `#ifdef KVOSAFE` 包裹，并保证未开启时功能正常。
- 新增编译开关需在 `ZKCategories.podspec` 中说明所需 `GCC_PREPROCESSOR_DEFINITIONS`。

## 8. 跨平台与可用性

- 使用 iOS 新 API 时需加 `API_AVAILABLE` / `@available` 判断，保持低版本系统可编译运行。
- 涉及 App Extension 的 API 使用 `NS_EXTENSION_UNAVAILABLE_IOS` 或条件导入（`UIApplication` 相关代码需注意）。
