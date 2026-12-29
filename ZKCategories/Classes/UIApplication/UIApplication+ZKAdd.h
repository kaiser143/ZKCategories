//
//  UIApplication+ZKAdd.h
//  ZKCategories(https://github.com/kaiser143/ZKCategories.git)
//
//  Created by Kaiser on 2018/8/17.
//  Copyright © 2018年 Kaiser. All rights reserved.
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/**
 为 `UIApplication` 提供扩展。
 */
@interface UIApplication (ZKAdd)

/// 应用沙盒中的 "Documents" 目录。
@property (nonatomic, readonly) NSURL *documentsURL;
@property (nonatomic, readonly) NSString *documentsPath;

/// 应用沙盒中的 "Caches" 目录。
@property (nonatomic, readonly) NSURL *cachesURL;
@property (nonatomic, readonly) NSString *cachesPath;

/// 应用沙盒中的 "Library" 目录。
@property (nonatomic, readonly) NSURL *libraryURL;
@property (nonatomic, readonly) NSString *libraryPath;

/// 应用 Bundle 名称（在 SpringBoard 中显示）。
@property (nullable, nonatomic, readonly) NSString *appBundleName;

/// 应用 Bundle ID，如 "com.kaiser.MyApp"
@property (nullable, nonatomic, readonly) NSString *appBundleID;

/// 应用版本号，如 "1.2.0"
@property (nullable, nonatomic, readonly) NSString *appVersion;

/// 应用 Build 号，如 "123"
@property (nullable, nonatomic, readonly) NSString *appBuildVersion;

/// 是否为盗版（非 App Store 安装）。
@property (nonatomic, readonly) BOOL isPirated;

/// 是否正在被调试（已连接调试器）。
@property (nonatomic, readonly) BOOL isBeingDebugged;

/// 当前线程实际占用内存（字节），错误时返回 -1。
@property (nonatomic, readonly) int64_t memoryUsage;

/// 当前线程 CPU 使用率，1.0 表示 100%，错误时返回 -1。
@property (nonatomic, readonly) float cpuUsage;

@property (nonatomic, assign, readonly, getter=isRunningTestFlightBeta) BOOL runningTestFlightBeta;

/// 当前激活 Scene 的 keyWindow，iOS 26 安全版本
/// 主线程调用，找不到返回 nil
@property (nonatomic, readonly, nullable) UIWindow *kai_keyWindow;

/// 所有激活 Scene 的窗口集合，用于找第一响应者等遍历场景
@property (nonatomic, readonly) NSArray<UIWindow *> *kai_allWindows;

/**
 当前激活 Scene / keyWindow 的实际可用尺寸。
 
 优先读取 scene 坐标空间（iOS 26+ 为 `effectiveGeometry.coordinateSpace`，更早为 `UIWindowScene.coordinateSpace`），
 否则回退 `keyWindow.bounds`。适配分屏、Stage Manager、可缩放窗口时应使用本属性，
 而不是 `ZKScreenSize` / `UIScreen.mainScreen.bounds`。
 
 @return 应用当前运行区域大小（点）
 */
@property(class, nonatomic, readonly) CGSize applicationSize;

/**
 将“进行中的网络操作”计数加一（用于延迟休眠）。
 */
- (void)pushActiveNetworkOperation;

/**
 将“进行中的网络操作”计数减一。
 */
- (void)popActiveNetworkOperation;


/// 在 App Extension 中返回 YES。
+ (BOOL)isAppExtension;

/// 与 sharedApplication 相同，但在 App Extension 中返回 nil。
+ (nullable UIApplication *)sharedExtensionApplication;

@end

NS_ASSUME_NONNULL_END
