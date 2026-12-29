//
//  UIScreen+ZKAdd.h
//  ZKCategories(https://github.com/kaiser143/ZKCategories.git)
//
//  Created by Kaiser on 2018/8/17.
//  Copyright © 2018年 Kaiser. All rights reserved.
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/**
 为 `UIScreen` 提供扩展。
 */
@interface UIScreen (ZKAdd)

/**
 当前关联屏幕的 scale（内部走 `ZKScreenScale`）。
 
 @discussion 有 view 上下文时优先使用 `traitCollection.displayScale`。
 @return 屏幕 scale
 */
+ (CGFloat)screenScale;

/**
 返回当前界面方向下的屏幕边界。
 
 @warning 这是物理屏边界，不代表分屏 / Stage Manager / 可缩放 scene 的可用区域。
 布局请使用 `view.bounds`、`UIApplication.applicationSize` 或 scene `effectiveGeometry`。
 
 @return 表示屏幕边界的矩形。
 @see    boundsForOrientation:
 */
- (CGRect)currentBounds NS_EXTENSION_UNAVAILABLE_IOS("");

/**
 返回指定界面方向下的屏幕边界。
 `UIScreen` 的 `bounds` 始终返回竖屏下的边界。
 
 @warning 仅作屏幕几何参考，勿用于可缩放窗口的布局计算。
 @param orientation 用于获取屏幕边界的方向。
 @return 表示屏幕边界的矩形。
 @see  currentBounds
 */
- (CGRect)boundsForOrientation:(UIInterfaceOrientation)orientation;

/**
 屏幕的像素尺寸（宽度恒小于高度）。
 在未知设备或模拟器上可能不够准确。例如 (768,1024)。
 */
@property (nonatomic, readonly) CGSize sizeInPixel;

/**
 屏幕 PPI（每英寸像素）。
 在未知设备或模拟器上可能不够准确，默认 96。
 */
@property (nonatomic, readonly) CGFloat pixelsPerInch;

@end

NS_ASSUME_NONNULL_END
