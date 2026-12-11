
/**
 Copyright (c) 2023 The VeLivePlayer project authors. All Rights Reserved.
 @brief VeLivePlayer
*/

#import "VeLivePlayer.h"
#import <AVKit/AVKit.h>

/**
 * @locale zh
 * @type api
 * @brief 直播播放器的画中画能力。
 */
/**
 * @locale en
 * @type api
 * @brief Picture-in-Picture (PiP) capability for the live player.
 */
@interface TVLManager (PictureInPicture)

/**
 * @locale zh
 * @type api
 * @brief 是否开启画中画功能，默认值为 `NO`。
 *        - `YES`：开启画中画功能，之后可调用画中画相关方法或设置画中画相关属性。
 *        - `NO`：禁用画中画功能。
 * @note 将该属性设为 `YES` 前，请先满足以下条件：
 *       - 当前系统为 iOS 15.0 及以上版本。
 *       - App 的 **Background Modes** 中已开启 **Audio, AirPlay, and Picture in Picture**。
 */
/**
 * @locale en
 * @type api
 * @brief Whether to enable the PiP feature. The default value is `NO`.
 *        - `YES`: Enables the PiP feature. Then, you can call PiP-related methods or set PiP-related properties.
 *        - `NO`: Disables the PiP feature.
 * @note Before setting this property to `YES`, make sure the following conditions are met:
 *       - The system is running iOS 15.0 or later.
 *       - The app has enabled **Audio, AirPlay, and Picture in Picture** in **Background Modes**.
 */
@property (nonatomic, assign) BOOL enablePictureInPicture;

/**
 * @locale zh
 * @type api
 * @brief 是否在首次拉流成功前（即首个实际视频帧到达前），启用占位帧作为画中画窗口的外部帧源。默认值为 `NO`。取值如下：
 *        - `YES`：在首次拉流成功前，SDK 以约 15 fps 的固定帧率向画中画窗口投递占位帧。优先使用 pictureInPicturePlaceHolderImage{@link #TVLManager#pictureInPicturePlaceHolderImage} 设置的直播封面图生成占位帧，否则使用内置黑色帧，使画中画窗口能够正常启动并持续显示。
 *        - `NO`：不投递占位帧。此时若画中画窗口尚未收到实际视频帧，可能无法成功启动或显示为黑屏。
 * @note
 * - 该属性仅在同时满足以下条件时生效：
 *   - 当前系统为 iOS 15.0 及以上版本。
 *   - 已将 enablePictureInPicture{@link #TVLManager#enablePictureInPicture} 设为 `YES`。
 * - 首次拉流成功后，即使后续拉流失败，该属性也不会再次生效。重新设置流地址后，该属性可在新流首次拉流成功前再次生效。
 * - 为获得最佳视觉效果，建议将 pictureInPicturePlaceHolderImage{@link #TVLManager#pictureInPicturePlaceHolderImage} 设置为与业务场景匹配的直播封面图。
 */
/**
 * @locale en
 * @type api
 * @brief Whether to feed placeholder frames to the PiP window as an external frame source before the stream is first pulled successfully (before the first actual video frame arrives). The default value is `NO`. Valid values:
 *        - `YES`: Before the stream is first pulled successfully, the SDK delivers placeholder frames to the PiP window at a fixed frame rate of around 15 fps. It uses the live cover image set by pictureInPicturePlaceHolderImage{@link #TVLManager#pictureInPicturePlaceHolderImage} to generate placeholder frames. Otherwise, it uses a built-in black frame, ensuring that PiP can be started and remains visible.
 *        - `NO`: Placeholder frames are not delivered. In this case, PiP may fail to start or appear as a black screen if the window has not received an actual video frame yet.
 * @note
 * - This property takes effect only when the following conditions are met at the same time:
 *   - The system is running iOS 15.0 or later.
 *   - enablePictureInPicture{@link #TVLManager#enablePictureInPicture} is set to `YES`.
 * - After the stream is first pulled successfully, this property does not take effect again even if stream pulling fails later. After a new stream address is set, this property can take effect again before the new stream is first pulled successfully.
 * - For the best visual experience, we recommend setting pictureInPicturePlaceHolderImage{@link #TVLManager#pictureInPicturePlaceHolderImage} to a live cover image that matches your business scenario.
 */
@property (nonatomic, assign) BOOL enablePictureInPictureExternalFrame;

/**
 * @locale zh
 * @type api
 * @brief 用于生成画中画占位帧的直播封面图。默认值为 `nil`。
 *        - 当 enablePictureInPictureExternalFrame{@link #TVLManager#enablePictureInPictureExternalFrame} 为 `YES` 时，SDK 在首次拉流成功前持续向画中画窗口投递由该图生成的占位帧。
 *        - `nil`：使用 SDK 内置的黑色占位帧。
 * @note
 * - 该属性仅在同时满足以下条件时生效：
 *   - 当前系统为 iOS 15.0 及以上版本。
 *   - 已将 enablePictureInPicture{@link #TVLManager#enablePictureInPicture} 设为 `YES`。
 *   - 已将 enablePictureInPictureExternalFrame{@link #TVLManager#enablePictureInPictureExternalFrame} 设为 `YES`。
 * - 直播封面图的分辨率决定了首个实际视频帧到达前的画中画视频尺寸，建议使用与实际视频宽高比接近的图像，以避免画中画窗口比例突变。
 */
/**
 * @locale en
 * @type api
 * @brief The live cover image used to generate PiP placeholder frames. The default value is `nil`.
 *        - When enablePictureInPictureExternalFrame{@link #TVLManager#enablePictureInPictureExternalFrame} is `YES`, the SDK continuously delivers placeholder frames generated from this image to the PiP window before the stream is first pulled successfully.
 *        - `nil`: The SDK uses a built-in black placeholder frame.
 * @note
 * - This property takes effect only when the following conditions are met at the same time:
 *   - The system is running iOS 15.0 or later.
 *   - enablePictureInPicture{@link #TVLManager#enablePictureInPicture} is set to `YES`.
 *   - enablePictureInPictureExternalFrame{@link #TVLManager#enablePictureInPictureExternalFrame} is set to `YES`.
 * - The resolution of the live cover image determines the PiP video size before the first actual video frame arrives. Use an image whose aspect ratio is close to the actual video to avoid an abrupt PiP window aspect-ratio change.
 */
@property (nonatomic, strong, nullable) UIImage *pictureInPicturePlaceHolderImage;

/**
 * @locale zh
 * @type api
 * @brief 是否在画中画播放期间，当播放器未产生新视频帧时，自动以固定频率重复投递最后一帧，保持画中画窗口持续活跃。默认值为 `NO`。取值如下：
 *        - `YES`：收到首个实际视频帧后，SDK 缓存最后一帧。若连续约 0.5 秒没有新帧到达，则以约 15 fps 重复投递该帧，避免画中画因长时间没有新帧而被系统判定为暂停、显示黑屏或被系统关闭。
 *        - `NO`：不重复投递最后一帧。当播放器长时间未产生新视频帧时，画中画可能暂停或显示黑屏。
 * @note
 * - 该属性仅在同时满足以下条件时生效：
 *   - 当前系统为 iOS 15.0 及以上版本。
 *   - 已将 enablePictureInPicture{@link #TVLManager#enablePictureInPicture} 设为 `YES`。
 * - 该属性只重复投递最后一帧，不生成插值帧或平滑帧。若需要使用占位帧覆盖未成功拉流阶段，请使用 enablePictureInPictureExternalFrame{@link #TVLManager#enablePictureInPictureExternalFrame}。
 */
/**
 * @locale en
 * @type api
 * @brief Whether to automatically repeat the last video frame at a fixed frame rate while PiP is active and the player is not producing new frames, keeping the PiP window alive. The default value is `NO`. Valid values:
 *        - `YES`: After the first actual video frame arrives, the SDK caches the last frame. If no new frame arrives for a continuous period of approximately 0.5 seconds, the SDK redelivers the cached frame at around 15 fps, preventing the absence of new frames from causing PiP to be treated as paused, display a black screen, or be closed by the system.
 *        - `NO`: The last frame is not redelivered. When the player does not produce new video frames for a long time, PiP may pause or display a black screen.
 * @note
 * - This property takes effect only when the following conditions are met at the same time:
 *   - The system is running iOS 15.0 or later.
 *   - enablePictureInPicture{@link #TVLManager#enablePictureInPicture} is set to `YES`.
 * - This property only redelivers the last frame and does not generate interpolated or smoothed frames. To use placeholder frames before the stream is pulled successfully, use enablePictureInPictureExternalFrame{@link #TVLManager#enablePictureInPictureExternalFrame}.
 */
@property (nonatomic, assign) BOOL enablePictureInPictureLastFrameRepeat;

/**
 * @locale zh
 * @type api
 * @brief 画中画窗口是否隐藏快进、快退按钮，默认值为 `YES`。取值如下：
 *        - `YES`：不显示快进、快退按钮。
 *        - `NO`：显示快进、快退按钮。
 */
/**
 * @locale en
 * @type api
 * @brief Whether fast-forward and rewind buttons are hidden in the PiP window. The default value is `YES`. Valid values:
 *        - `YES`: Fast-forward and rewind buttons are hidden.
 *        - `NO`: Fast-forward and rewind buttons are shown.
 */
@property (nonatomic, assign) BOOL pictureInPictureRequiresLinearPlayback;

/**
 * @locale zh
 * @type api
 * @brief 是否允许在 App 切到后台时自动启动画中画。默认值为 `YES`。取值如下：
 *        - `YES`：App 切到后台时，系统会尝试自动启动画中画。
 *        - `NO`：App 切到后台时，系统不会自动启动画中画。
 */
/**
 * @locale en
 * @type api
 * @brief Whether PiP can start automatically when the app moves to the background. The default value is `YES`. Valid values:
 *        - `YES`: Allows the system to attempt to start PiP automatically when the app moves to the background.
 *        - `NO`: Prevents the system from starting PiP automatically when the app moves to the background.
 */
@property (nonatomic, assign) BOOL canStartPictureInPictureAutomaticallyFromInline;

/**
 * @locale zh
 * @type api
 * @brief 当前播放器关联的 [AVPictureInPictureController](https://developer.apple.com/documentation/AVKit/AVPictureInPictureController) 实例，可用于读取系统级画中画状态等信息。
 */
/**
 * @locale en
 * @type api
 * @brief The [AVPictureInPictureController](https://developer.apple.com/documentation/AVKit/AVPictureInPictureController) instance associated with the current player, which can be used to read system-level PiP state and related information.
 */
@property (nonatomic, strong, readonly, nullable) AVPictureInPictureController *avPictureInPictureController;

/**
 * @locale zh
 * @type api
 * @brief 实现 [AVPictureInPictureControllerDelegate](https://developer.apple.com/documentation/avkit/avpictureinpicturecontrollerdelegate) 的代理对象，用于接收画中画开始、结束、失败等生命周期回调。
 * @note SDK 已提供基础画中画能力。如需自定义相关代理回调的处理逻辑，可通过该属性设置代理对象。该属性仅在同时满足以下条件时生效：
 *       - 当前系统为 iOS 15.0 及以上版本。
 *       - 已将 enablePictureInPicture{@link #TVLManager(PictureInPicture)#enablePictureInPicture} 属性设为 `YES`。
 */
/**
 * @locale en
 * @type api
 * @brief The delegate object that implements [AVPictureInPictureControllerDelegate](https://developer.apple.com/documentation/avkit/avpictureinpicturecontrollerdelegate), which is used to receive PiP lifecycle callbacks, such as start, stop, and failure events.
 * @note The SDK provides basic PiP features. To customize the handling of related delegate callbacks, set this property to your delegate object. This property takes effect only when the following conditions are met at the same time:
 *       - The system is running iOS 15.0 or later.
 *       - The enablePictureInPicture{@link #TVLManager(PictureInPicture)#enablePictureInPicture} property is set to `YES`.
 */
@property (nonatomic, weak, nullable) id<AVPictureInPictureControllerDelegate> pictureInPictureDelegate API_AVAILABLE(ios(15.0));

/**
 * @locale zh
 * @type api
 * @brief 实现 [AVPictureInPictureSampleBufferPlaybackDelegate](https://developer.apple.com/documentation/avkit/avpictureinpicturesamplebufferplaybackdelegate) 的代理对象，用于处理画中画中的播放/暂停请求、指定画中画窗口中的播放控件显示为播放还是暂停，以及提供可播放时间范围。
 * @note SDK 已提供基础画中画能力。如需自定义相关代理回调的处理逻辑，可通过该属性设置代理对象。该属性仅在同时满足以下条件时生效：
 *       - 当前系统为 iOS 15.0 及以上版本。
 *       - 已将 enablePictureInPicture{@link #TVLManager(PictureInPicture)#enablePictureInPicture} 属性设为 `YES`。
 */
/**
 * @locale en
 * @type api
 * @brief The delegate object that implements [AVPictureInPictureSampleBufferPlaybackDelegate](https://developer.apple.com/documentation/avkit/avpictureinpicturesamplebufferplaybackdelegate), which is used to handle play and pause requests in PiP, determine whether the playback controls in the PiP window should display Play or Pause, and provide the playable time range.
 * @note The SDK provides basic PiP features. To customize the handling of related delegate callbacks, set this property to your delegate object. This property takes effect only when the following conditions are met at the same time:
 *       - The system is running iOS 15.0 or later.
 *       - The enablePictureInPicture{@link #TVLManager(PictureInPicture)#enablePictureInPicture} property is set to `YES`.
 */
@property (nonatomic, weak, nullable) id<AVPictureInPictureSampleBufferPlaybackDelegate> pictureInPicturePlaybackDelegate API_AVAILABLE(ios(15.0));

/**
 * @locale zh
 * @type api
 * @brief 当前设备是否支持画中画。
 * @return  
 *         - `YES`：支持。
 *         - `NO`：不支持。
 */
/**
 * @locale en
 * @type api
 * @brief Whether PiP is supported on the current device.
 * @return  
 *         - `YES`: Supported.
 *         - `NO`: Not supported.
 */
+ (BOOL) isPictureInPictureSupported;

/**
 * @locale zh
 * @type api
 * @brief 是否已成功启动画中画。
 * @return  
 *         - `YES`：已成功启动画中画。
 *         - `NO`：未启动画中画。
 */
/**
 * @locale en
 * @type api
 * @brief Whether PiP has started successfully.
 * @return  
 *         - `YES`: PiP has started successfully.
 *         - `NO`: PiP has not started.
 */
+ (BOOL) isPictureInPictureStarted;

/**
 * @locale zh
 * @type api
 * @brief 手动启动画中画。
 */
/**
 * @locale en
 * @type api
 * @brief Manually start PiP.
 */
- (void) startPictureInPicture;

/**
 * @locale zh
 * @type api
 * @brief 手动停止画中画，关闭画中画窗口。
 */
/**
 * @locale en
 * @type api
 * @brief Manually stop PiP and close the PiP window.
 */
- (void) stopPictureInPicture;

/**
 * @locale zh
 * @type api
 * @brief 手动更新画中画的播放按钮状态和进度显示。
 */
/**
 * @locale en
 * @type api
 * @brief Manually update the play/pause button state and progress display in the PiP window.
 */
- (void) invalidatePictureInPicturePlaybackState;
@end
