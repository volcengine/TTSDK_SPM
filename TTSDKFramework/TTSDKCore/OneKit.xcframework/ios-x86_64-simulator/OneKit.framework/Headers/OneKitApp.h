//
//  OneKitApp.h
//  OneKit
//
//  Created by bob on 2021/1/13.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

FOUNDATION_EXTERN NSString *kOKInfoKeyAppID;

@interface OneKitApp : NSObject


/// 启动OneKit框架。应该在启动时尽早调用。
/// @param launchOptions 应用启动选项。没有特殊需求则直接透传`application: didFinishLaunchingWithOptions:`的LaunchOptions参数。
+ (void)startWithLaunchOptions:(nullable NSDictionary<UIApplicationLaunchOptionsKey, id> *)launchOptions;
/// 启动OneKit框架中涉及用户隐私部分。
+ (void)grantPrivacy;
/// 当前 onekit-config 中是否开启了隐私模式。
/// @return 如果开启了，返回YES
+ (BOOL)requirePrivacy;

@end

NS_ASSUME_NONNULL_END
