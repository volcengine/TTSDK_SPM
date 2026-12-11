//
//  TTSDKManager.h
//  TTSDK
//
//  Created by 陈昭杰 on 2020/2/4.
//  Copyright © 2020 ByteDance. All rights reserved.
//

#import <Foundation/Foundation.h>

FOUNDATION_EXTERN NSString * const TTLicenseNotificationLicenseDidAdd;
FOUNDATION_EXTERN NSString * const TTLicenseNotificationIdKey;
FOUNDATION_EXTERN NSString * const TTLicenseNotificationLicenseResultKey;

NS_ASSUME_NONNULL_BEGIN

typedef void(^TTSDKLogger)(NSString * _Nullable log);

/**
 * @locale zh
 * @type keytype
 * @brief 定义 TTSDK Region
 */
typedef NS_ENUM(NSInteger, TTSDKServiceVendor) {
    /**
     * @locale zh
     * @brief 火山引擎- Default region
     */
    TTSDKServiceVendorCN = 0x010,
    /**
     * @locale zh
     * @brief Byteplus- Default region
     */
    TTSDKServiceVendorSG,
    /**
     * @locale zh
     * @brief 暂未开放
     */
    TTSDKServiceVendorVA,
    /**
     * @locale zh
     * @brief 火山引擎-海外 Region
     */
    TTSDKServiceVendorMYA,
};

/**
 * @locale zh
 * @type keytype
 * @brief 定义 TTSDK 业务模块
 */
typedef NS_ENUM (NSInteger, TTSDKServiceBizType) {
    /**
     * @locale zh
     * @brief 点播业务
     */
    TTSDKServiceBizType_Vod     = 1 << 0,
    /**
     * @locale zh
     * @brief 直播业务
     */
    TTSDKServiceBizType_Live    = 1 << 1,
    /**
     * @locale zh
     * @brief 上传业务
     */
    TTSDKServiceBizType_Upload  = 1 << 2,
    /**
     * @locale zh
     * @brief 图片业务
     */
    TTSDKServiceBizType_Image   = 1 << 3,
    /**
     * @locale zh
     * @brief 图片独立解码业务
     */
    TTSDKServiceBizType_Heif    = 1 << 5,
    
    /**
     * @locale zh
     * @brief All
     */
    TTSDKServiceBizType_All = (TTSDKServiceBizType_Vod |
                              TTSDKServiceBizType_Live |
                              TTSDKServiceBizType_Upload |
                              TTSDKServiceBizType_Image |
                              TTSDKServiceBizType_Heif),

    /**
     * @locale zh
     * @hidden
     * @brief 仅火山引擎内部使用，App 请勿设置。仅在二方库与TTSDK联合交付场景中使用
     */
    TTSDKServiceBizType_SecondParty = 1 << 4,
};

/**
 * @locale zh
 * @type keytype
 * @brief 定义日志输出级别
 */
typedef NS_ENUM(NSUInteger, TTSDKLogLevel) {
    /** {zh}
     * @brief 输出 VERBOSE、DEBUG、INFO、WARNING 和 ERROR 级别的日志
     */
    TTSDKLogLevelVerbose,
    /** {zh}
     * @brief 输出 DEBUG、INFO、WARNING 和 ERROR 级别的日志
     */
    TTSDKLogLevelDebug,
    /** {zh}
     * @brief 输出 INFO、WARNING 和 ERROR 级别的日志
     */
    TTSDKLogLevelInfo,
    /** {zh}
     * @brief 输出 WARNING 和 ERROR 级别的日志
     */
    TTSDKLogLevelWarn,
    /** {zh}
     * @brief 输出 ERROR 级别的日志
     */
    TTSDKLogLevelError,
    /** {zh}
     * @brief 关闭日志打印
     */
    TTSDKLogLevelNone,
};

/**
 * @locale zh
 * @type keytype
 * @brief 点播 ABR 算法配置对象。
 */
@interface TTSDKVodABRAlgoConfiguration : NSObject <NSCopying>

/**
 * @locale zh
 * @brief 单次播放允许的最大切档次数，默认值为 20。
 */
@property (nonatomic, assign) NSInteger limitSwitchCount;

/**
 * @locale zh
 * @brief 单次播放允许的最大上切次数，默认值为 10。
 */
@property (nonatomic, assign) NSInteger limitUpSwitchCount;

/**
 * @locale zh
 * @brief 单次播放允许的最大下切次数，默认值为 10。
 */
@property (nonatomic, assign) NSInteger limitDownSwitchCount;

/**
 * @locale zh
 * @brief 允许切档的最小视频时长，单位为 ms，默认值为 10000。
 */
@property (nonatomic, assign) NSInteger limitEnableVideoDurationMS;

/**
 * @locale zh
 * @brief 允许切档的最小播放位置，单位为 ms，默认值为 0。
 */
@property (nonatomic, assign) NSInteger limitEnableStartPositionMS;

/**
 * @locale zh
 * @brief 距视频结尾禁止切档的时长，单位为 ms，默认值为 10000。
 */
@property (nonatomic, assign) NSInteger limitEnableEndPositionMS;

/**
 * @locale zh
 * @brief Hurry 区使用的保守网速系数，默认值为 0.8。
 */
@property (nonatomic, assign) double bandwidthDangerFactor;

/**
 * @locale zh
 * @brief 其他区间使用的安全网速系数，默认值为 0.9。
 */
@property (nonatomic, assign) double bandwidthSafeFactor;

/**
 * @locale zh
 * @brief Hurry 区的风险窗口，单位为 ms，默认值为 5000。
 */
@property (nonatomic, assign) NSInteger hurryWindowMS;

/**
 * @locale zh
 * @brief Low 区的风险窗口，单位为 ms，默认值为 15000。
 */
@property (nonatomic, assign) NSInteger lowWindowMS;

/**
 * @locale zh
 * @brief High 区的风险窗口，单位为 ms，默认值为 25000。
 */
@property (nonatomic, assign) NSInteger highWindowMS;

/**
 * @locale zh
 * @brief Hurry 区水位下限占最大缓冲水位的比例，默认值为 0.1。
 */
@property (nonatomic, assign) double minHurryFactor;

/**
 * @locale zh
 * @brief Hurry 区水位上限占最大缓冲水位的比例，默认值为 0.3。
 */
@property (nonatomic, assign) double maxHurryFactor;

/**
 * @locale zh
 * @brief Low 区水位下限占最大缓冲水位的比例，默认值为 0.3。
 */
@property (nonatomic, assign) double minLowFactor;

/**
 * @locale zh
 * @brief Low 区水位上限占最大缓冲水位的比例，默认值为 0.6。
 */
@property (nonatomic, assign) double maxLowFactor;

/**
 * @locale zh
 * @brief High 区水位下限占最大缓冲水位的比例，默认值为 0.8。
 */
@property (nonatomic, assign) double minHighFactor;

/**
 * @locale zh
 * @brief High 区水位距最大缓冲水位的最小差值，单位为 ms，默认值为 500。
 */
@property (nonatomic, assign) NSInteger maxHighBufferDiffMS;

/**
 * @locale zh
 * @brief Hurry 区允许下切的最小缓冲增长速率，默认值为 0.5。
 */
@property (nonatomic, assign) double hurryMinBufferIncreaseRate;

/**
 * @locale zh
 * @brief 是否在 Hurry 区强制下切，默认值为 NO。
 */
@property (nonatomic, assign) BOOL hurryForceDowngrade;

/**
 * @locale zh
 * @type api
 * @brief 创建使用默认参数的点播 ABR 算法配置对象。
 * @return 点播 ABR 算法配置对象。
 */
+ (instancetype)defaultConfiguration;

@end

/**
 * @locale zh
 * @type keytype
 * @brief 点播业务配置对象
 */
@interface TTSDKVodConfiguration : NSObject

/**
 * @locale zh
 * @type keytype
 * @brief 设置点播缓存目录，默认 "NSCachesDirectory/com.video.cache"
 */
@property (nonatomic, copy, nullable) NSString *cachePath;

/**
 * @locale zh
 * @type keytype
 * @brief 设置点播缓存大小，默认 100M ( 100 * 1024 * 1024 )
 * @notes 建议设置 300M 以上
 */
@property (nonatomic, assign) NSInteger cacheMaxSize;

/**
 * @locale zh
 * @brief 是否开启点播 ABR 全局能力，默认值为 NO。
 */
@property (nonatomic, assign) BOOL enableABR;

/**
 * @locale zh
 * @brief 是否开启点播起播选档全局能力，默认值为 NO。
 */
@property (nonatomic, assign) BOOL enableStartupSelection;

/**
 * @locale zh
 * @brief 设置点播 ABR 算法配置。设为 nil 时使用 SDK 默认参数。
 */
@property (nonatomic, copy, nullable)
        TTSDKVodABRAlgoConfiguration *abrAlgoConfiguration;

@end

/**
 * @locale zh
 * @type keytype
 * @brief 日志回捞相关配置对象
 */
@interface TTSDKLogConfiguration : NSObject

/**
 * @locale zh
 * @brief 是否开启日志回捞功能，默认为NO。
 */
@property (nonatomic, assign) BOOL enable;

/**
 * @locale zh
 * @brief 设备ID，没有自定义的需求时，设置为nil即可。
 */
@property (nonatomic, copy) NSString *deviceID;

/**
 * @locale zh
 * @brief logPath, 日志写入路径. 如果为空，会使用默认的路径，默认路径为/Library/Volclog目录
 */
@property (nonatomic, copy) NSString *logPath;

/**
 * @locale zh
 * @brief maxLogSizeM, 日志文件最大值，单位M，默认值为100M
 */
@property (nonatomic, assign) NSUInteger maxLogSizeM;

/**
 * @locale zh
 * @brief singleLogSizeM, 单个日志文件大小（单位M），默认值为2M
 */
@property (nonatomic, assign) NSUInteger singleLogSizeM;

/**
 * @locale zh
 * @brief logExpireTime, 日志文件的过期时间（过期后下次创建文件时会删除之前的文件)，单位 s，默认值为7天
 */
@property (nonatomic, assign) NSUInteger logExpireTimeS;

/**
 * @locale zh
 * @brief 允许写入的日志等级，默认为 TTSDKLogLevelInfo
 */
@property (nonatomic, assign) TTSDKLogLevel logLevel;

/**
 * @locale zh
 * @type api
 * @brief 通过指定 是否开启日志回捞 获取默认日志配置
 * @param enabled 是否开启日志回捞
 */
+ (instancetype)defaultLogConfigurationWithEnabled:(BOOL)enabled;
@end

/**
 * @locale zh
 * @type keytype
 * @brief 埋点上报配置对象
 */
@interface TTSDKReportConfiguration : NSObject

/**
 * @locale zh
 * @brief 是否使用内置 IPv6 埋点上报 URL，默认为 NO
 */
@property (nonatomic, assign) BOOL builtInIPv6ReportURLEnabled;

/**
 * @locale zh
 * @brief 自定义埋点上报 URL，默认为 nil。必须包含 http:// 或 https:// scheme，例如 https://example.com
 */
@property (nonatomic, copy, nullable) NSString *customReportURL;

/**
 * @locale zh
 * @type api
 * @brief 通过指定是否启用内置 IPv6 埋点上报 URL 获取默认上报配置
 * @param enabled 是否启用内置 IPv6 埋点上报 URL
 */
+ (instancetype)defaultReportConfigurationWithBuiltInIPv6ReportURLEnabled:(BOOL)enabled;

/**
 * @locale zh
 * @type api
 * @brief 通过指定是否启用内置 IPv6 埋点上报 URL 和自定义埋点上报 URL 获取默认上报配置
 * @param enabled 是否启用内置 IPv6 埋点上报 URL
 * @param customReportURL 自定义埋点上报 URL，必须包含 http:// 或 https:// scheme
 */
+ (instancetype)defaultReportConfigurationWithBuiltInIPv6ReportURLEnabled:(BOOL)enabled
                                                          customReportURL:(nullable NSString *)customReportURL;

/**
 * @locale zh
 * @type api
 * @brief 通过指定自定义埋点上报 URL 获取默认上报配置
 * @param customReportURL 自定义埋点上报 URL，必须包含 http:// 或 https:// scheme
 */
+ (instancetype)defaultReportConfigurationWithCustomReportURL:(nullable NSString *)customReportURL;

@end

/**
 * @locale zh
 * @type keytype
 * @brief 图片业务配置对象
 */
@interface TTSDKImagexConfiguration : NSObject
/**
 * @locale zh
 * @brief 是否需要在 TTSDK 中进行 httpdns 功能的初始化，默认是YES
 * @notes 须先接入 `TTNet`
 */
@property (nonatomic, assign) BOOL shouldInitHttpDns;
/**
 * @locale zh
 * @brief 是否允许通过请求头中的 prefer_ip 指定 TTNet 建连 IP，默认是NO
 * @notes 须先接入 `TTNet`
 */
@property (nonatomic, assign) BOOL enableHttpDnsPreferIP;

/**
 * @locale zh
 * @brief 是否需要在 TTSDK 中进行 quic 功能的初始化，默认是NO
 * @notes 须先接入 `TTNet`
 */
@property (nonatomic, assign) BOOL shouldInitQuic;

/**
 * @locale zh
 * @brief 唯一token
 */
@property (nonatomic, copy) NSString *token;

/**
 * @locale zh
 * @brief 本地授权码
 */
@property (nonatomic, copy) NSArray<NSString *> *authCodes;

/**
 * @locale zh
 * @brief 默认图片配置
 */
+ (instancetype)defaultImagexConfig;

@end

/**
 * @locale zh
 * @type keytype
 * @brief TTNet业务配置对象
 */
@interface TTSDKTTNetConfiguration : NSObject

/**
 * @locale zh
 * @brief 是否需要开启 `TTNet` SDK 的Quic能力，默认是 NO
 * @notes 须先接入 `TTNet` 并开启 shouldInitTTNet
 */
@property (nonatomic, assign) BOOL shouldEnableQuic;

/**
 * @locale zh
 * @brief 设置Quic Hints，默认为空
 * @notes 须先接入 `TTNet` 并开启 shouldEnableQuic
 * 请将域名作为Key，端口号作为Value，例如 hints[@"www.example.com"] = @(443)
 */
@property (nonatomic, assign) NSDictionary* quicHints;

@end

/**
 * @locale zh
 * @type keytype
 * @brief TTSDK配置对象
 */
@interface TTSDKConfiguration : NSObject

/**
 * @locale zh
 * @brief AppID，非空，必须设置
 */
@property (nonatomic, copy, nonnull, readonly) NSString *appID;

/**
 * @locale zh
 * @brief app 名称
 */
@property (nonatomic, copy) NSString *appName;

/**
 * @locale zh
 * @brief app 渠道名称, 默认 "App Store"
 */
@property (nonatomic, copy) NSString *channel;

/**
 * @locale zh
 * @brief 新版本已弃用，业务如果使用了该字段建议尽早处理下，直接删除赋值即可
 */
@property (nonatomic, assign) TTSDKServiceVendor serviceVendor DEPRECATED_MSG_ATTRIBUTE("deprecated");

/**
 * @locale zh
 * @brief 请勿擅自选择，需要与申请服务地区一致或者联系客服确认,  默认 TTSDKServiceVendorCN
 */
@property (nonatomic, assign) TTSDKServiceVendor appRegion;

/**
 * @locale zh
 * @brief 默认 TTSDKServiceBizType_All 支持所有模块，业务可以指定使用单独模块
 */
@property (nonatomic, assign) TTSDKServiceBizType bizType;

/**
 * @locale zh
 * @brief license文件路径
 */
@property (nonatomic, copy) NSString *licenseFilePath;

/**
 * @locale zh
 * @brief app version
 */
@property (nonatomic, copy) NSString *appVersion;

/**
 * @locale zh
 * @brief bundle identifier
 */
@property (nonatomic, copy) NSString *bundleID;

/**
 * @locale zh
 * @brief 是否需要初始化 `Rangers App Log` SDK，默认是YES
 * @notes 须先接入 `RangersAppLog`
 */
@property (nonatomic, assign) BOOL shouldInitAppLog;

/**
 * @locale zh
 * @brief 是否需要初始化 `TTNet` SDK，默认是YES
 * @notes 须先接入 `TTNet`
 */
@property (nonatomic, assign) BOOL shouldInitTTNet;

/**
 * @locale zh
 * @brief 用于TTNet初始化配置
 */
@property (nonatomic, strong) TTSDKTTNetConfiguration *ttnetConfiguration;

/**
 * @locale zh
 * @brief 是否需要拉取上传云控配置，默认是NO
 */
@property (nonatomic, assign) BOOL shouldUseCloudControl;

/**
 * @locale zh
 * @brief 用于视频点播初始化配置
 */
@property (nonatomic, strong) TTSDKVodConfiguration *vodConfiguration;

/**
 * @locale zh
 * @brief 用于Imagex初始化配置
 */
@property (nonatomic, strong) TTSDKImagexConfiguration *imagexConfiguration;

/**
 * @locale zh
 * @brief 初始化日志配置，不设置会使用默认值
 */
@property (nonatomic, strong) TTSDKLogConfiguration *logConfiguration;

/**
 * @locale zh
 * @brief 初始化上报配置，不设置时不修改 RangersAppLog 上报 URL
 */
@property (nonatomic, strong, nullable) TTSDKReportConfiguration *reportConfiguration;

/**
 * @locale zh
 * @brief 是否使用新的license检验，默认为 NO
 */
@property (nonatomic, assign) BOOL newLicenseCheckVersion;

/**
 * @locale zh
 * @brief 跳过SDK初始化验证，默认为 NO。
 * @notes 初始化检查只会在 Debug 模式下进行，如果验证失败会通过 NSAssert 阻断并给出错误提示。
 */
@property (nonatomic, assign) BOOL skipSDKInitValidation;

/**
 * @locale zh
 * @type api
 * @brief 用指定appID获取默认配置
 * @param appID appID
 */
+ (instancetype)defaultConfigurationWithAppID:(NSString *)appID;

/**
 * @locale zh
 * @type api
 * @brief 用指定appID&licensePath获取默认配置
 * @param appID appID
 * @param licensePath license file path
 */
+ (instancetype)defaultConfigurationWithAppID:(NSString *)appID licensePath:(NSString *)licensePath;

/**
 * @locale zh
 * @type api
 * @brief 用指定appID&licenseName获取默认配置 (mainBundle下查找)
 * @param appID appID
 * @param licenseName license name from volc ( E.g demo.lic from mainBundle)
 */
+ (instancetype)defaultConfigurationWithAppID:(NSString *)appID licenseName:(NSString *)licenseName;

@end

/**
 * @locale zh
 * @type api
 * @brief TTSDK管理对象
 */
@interface TTSDKManager : NSObject

/**
 * @locale zh
 * @brief TTSDK版本号
 */
@property (class, nonatomic, copy, nonnull, readonly) NSString *SDKVersionString;

/**
 * @locale zh
 * @type api
 * @brief 使用给定的配置启动TTSDK相关任务，启动app时调用
 * @param configuration TTSDK相关配置信息
 */
+ (void)startWithConfiguration:(TTSDKConfiguration *)configuration;

/**
 * @locale zh
 * @type api
 * @brief 设置当前UserUniqueID，UserUniqueID发生变化时使用
 * @param uniqueID 用户id，如无特殊需求，请勿传 空字符串 或者 全是空格的字符串
 */
+ (void)setCurrentUserUniqueID:(nullable NSString *)uniqueID;

/**
 * @locale zh
 * @type api
 * @brief 获取业务设置的 UserUniqueID
 * @return 返回 UserUniqueID
 */
+ (nullable NSString *)getCurrentUserUniqueID;

/**
 * @locale zh
 * @type api
 * @brief 获取业务设置的 UserUniqueID
 */
+ (void)clearUserUniqueID;

/**
 * @locale zh
 * @type api
 * @brief 获取ID对应的证书信息
 * @param licenseId 证书id
 * @return 证书信息
 */
+ (NSDictionary *)getCurrentLicenseInfo:(NSString *)licenseId;

/**
 * @locale zh
 * @type api
 * @brief 默认业务只有一个License调用 startWithConfiguration 会自动更新License，不需要调用该方法，当业务集成多个License，通过该方法更新License
 * @param configuration TTSDK相关配置信息
 */
+ (void)updateLicenseWithConfiguration:(TTSDKConfiguration *)configuration;

/**
 * @locale zh
 * @hidden
 * @type api
 * @brief TTSDK日志是否上报到RangersAppLog
 */
+ (void)setShouldReportToAppLog:(BOOL)shouldReport DEPRECATED_MSG_ATTRIBUTE("use [VeLiveCommon enableReportApplog:]");

/**
 * @locale zh
 * @hidden
 */
+ (void)setAppLogCustomData:(nullable NSDictionary *)data DEPRECATED_MSG_ATTRIBUTE("use [VeLiveCommon setAppLogCustomData:]");


/**
 * @locale zh
 * @api
 * @brief 获取device id
 * @notes 须先接入 `RangersAppLog`
 * @return 返回 device id
 */
+ (NSString *)getRangersDeviceID;

/**
 * @locale zh
 * @api
 * @brief 获取deviceid
 * @notes 须先接入 `RangersAppLog`
 * @return 返回 deviceid
 */
+ (NSString *)getRangersDeivceID DEPRECATED_MSG_ATTRIBUTE("use [TTSDKManager getRangersDeviceID]");

/**
 * @locale zh
 * @api
 * @brief 仅当SDK初始化未配置启用AppLog（startWithConfiguration中，shouldInitAppLog为NO）时，该方法提供在启动后启用AppLog的能力
 * @param configuration TTSDK相关配置信息
 */
+ (void)startRangersAppLogWithConfiguration:(TTSDKConfiguration *)configuration;

/**
 * @locale zh
 * @type api
 * @brief 跳过 TTSDK 初始化检查
 */
+ (void)skipTTSDKInitValidation;
@end

NS_ASSUME_NONNULL_END
