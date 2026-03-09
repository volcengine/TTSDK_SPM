//
//  OKStartUpTask.h
//  OKStartUp
//
//  Created by bob on 2020/1/13.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

#import "OKStartUpFunction.h"

NS_ASSUME_NONNULL_BEGIN

typedef NSInteger OKStartUpTaskPriority NS_TYPED_ENUM;

/// 自定义Task 参考如下,在OKAppAddStartUpTaskFunction中
/// 仅做简单配置，请勿进行耗时操作
///
/**
#import <OneKit/OKStartUpTask.h>
 
 OKAppTaskAddFunction() {
    task = xx
    task.xx = xxx
    [task scheduleTask];
 }
 */

@interface OKStartUpTask : NSObject


@property (nonatomic, copy) NSString *taskIdentifier;   /// default =className
@property (nonatomic) NSSet<Protocol *> *dependencies;
@property (nonatomic) NSSet<Protocol *> *optional;
@property (nonatomic) NSSet<Protocol *> *offering;

@property (nonatomic, assign) BOOL syncTask __deprecated_msg("已过期，为了兼容性保留，所有任务都会是同步的，因此业务方应避免耗时操作");

- (void)startWithLaunchOptions:(nullable NSDictionary<UIApplicationLaunchOptionsKey,id> *)launchOptions;
- (void)scheduleTask NS_REQUIRES_SUPER;

@end

@protocol OKPrivacyGrantNode <NSObject>

@end

NS_ASSUME_NONNULL_END
