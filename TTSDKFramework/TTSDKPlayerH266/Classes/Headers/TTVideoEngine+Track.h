//
//  TTVideoEngine+Track.h
//  TTVideoEngine
//

#ifndef TTVideoEngine_Track_h
#define TTVideoEngine_Track_h

#import "TTVideoEngine.h"

/**
 * @locale zh
 * @type keytype
 * @brief 可选择轨道的媒体类型。
 */
/**
 * @locale en
 * @type keytype
 * @brief Media type of a selectable track.
 */
typedef NS_ENUM(NSInteger, TTVideoEngineTrackType) {
    /**
     * @locale zh
     * @brief 视频轨道。
     */
    /**
     * @locale en
     * @brief Video track.
     */
    TTVideoEngineTrackTypeVideo = 0,

    /**
     * @locale zh
     * @brief 音频轨道。
     */
    /**
     * @locale en
     * @brief Audio track.
     */
    TTVideoEngineTrackTypeAudio = 1,

    /**
     * @locale zh
     * @brief 字幕轨道。
     */
    /**
     * @locale en
     * @brief Subtitle track.
     */
    TTVideoEngineTrackTypeSubtitle = 2,
};

/**
 * @locale zh
 * @type keytype
 * @brief 自动选择视频轨道时使用的轨道索引，值为 -1。
 */
/**
 * @locale en
 * @type keytype
 * @brief Track index used to request automatic video track selection. The value is -1.
 */
FOUNDATION_EXPORT NSInteger const TTVideoEngineTrackIndexAuto;

/**
 * @locale zh
 * @type keytype
 * @brief 当前播放源的只读轨道信息。
 */
/**
 * @locale en
 * @type keytype
 * @brief Read-only track information for the current media source.
 */
@interface TTVideoEngineTrack : NSObject <NSCopying>

/**
 * @locale zh
 * @brief 轨道的媒体类型。
 */
/**
 * @locale en
 * @brief Media type of the track.
 */
@property (nonatomic, assign, readonly) TTVideoEngineTrackType type;

/**
 * @locale zh
 * @brief 轨道标识，用于调用 `selectTrackWithIndex:`，不是轨道在数组中的下标。
 */
/**
 * @locale en
 * @brief Track identifier used by `selectTrackWithIndex:`. It is not the track's position in an array.
 */
@property (nonatomic, assign, readonly) NSInteger index;

/**
 * @locale zh
 * @brief 轨道码率，单位为 bit/s。无法获取时为 0。
 */
/**
 * @locale en
 * @brief Track bitrate in bits per second. The value is 0 when unavailable.
 */
@property (nonatomic, assign, readonly) NSInteger bitrate;

/**
 * @locale zh
 * @brief 轨道平均码率，单位为 bit/s。无法获取时为 0。
 */
/**
 * @locale en
 * @brief Average track bitrate in bits per second. The value is 0 when unavailable.
 */
@property (nonatomic, assign, readonly) NSInteger averageBitrate;

/**
 * @locale zh
 * @brief 视频轨道宽度，单位为像素。非视频轨道或无法获取时为 0。
 */
/**
 * @locale en
 * @brief Video track width in pixels. The value is 0 for non-video tracks or when unavailable.
 */
@property (nonatomic, assign, readonly) NSInteger width;

/**
 * @locale zh
 * @brief 视频轨道高度，单位为像素。非视频轨道或无法获取时为 0。
 */
/**
 * @locale en
 * @brief Video track height in pixels. The value is 0 for non-video tracks or when unavailable.
 */
@property (nonatomic, assign, readonly) NSInteger height;

/**
 * @locale zh
 * @brief 轨道的编码格式。无法获取时为 nil。
 */
/**
 * @locale en
 * @brief Codec format of the track. The value is nil when unavailable.
 */
@property (nonatomic, copy, nullable, readonly) NSString *codec;

/**
 * @locale zh
 * @brief 视频轨道的 HDR 类型。非 HDR、非视频轨道或无法获取时为 nil。
 */
/**
 * @locale en
 * @brief HDR type of the video track. The value is nil for non-HDR content, non-video tracks, or when unavailable.
 */
@property (nonatomic, copy, nullable, readonly) NSString *hdrType;

/**
 * @locale zh
 * @brief 音频或字幕轨道的语言。无法获取时为 nil。
 */
/**
 * @locale en
 * @brief Language of the audio or subtitle track. The value is nil when unavailable.
 */
@property (nonatomic, copy, nullable, readonly) NSString *language;

/**
 * @locale zh
 * @brief 轨道名称。无法获取时为 nil。
 */
/**
 * @locale en
 * @brief Track name. The value is nil when unavailable.
 */
@property (nonatomic, copy, nullable, readonly) NSString *name;

/**
 * @locale zh
 * @brief 该轨道当前是否被选中。
 */
/**
 * @locale en
 * @brief Whether the track is currently selected.
 */
@property (nonatomic, assign, readonly, getter=isSelected) BOOL selected;

@end

/**
 * @locale zh
 * @type api
 * @brief TTVideoEngine 轨道信息与轨道选择扩展。
 */
/**
 * @locale en
 * @type api
 * @brief Track information and selection extension for TTVideoEngine.
 */
@interface TTVideoEngine (Track)

/**
 * @locale zh
 * @type api
 * @brief 获取当前播放源的视频、音频和字幕轨道。
 * @return 当前播放源的全部轨道。轨道信息尚未加载完成或没有可用轨道时返回空数组，不返回 nil。
 */
/**
 * @locale en
 * @type api
 * @brief Get the video, audio, and subtitle tracks for the current media source.
 * @return All tracks for the current media source. Returns an empty array rather than nil when track information is not loaded or no tracks are available.
 */
- (NSArray<TTVideoEngineTrack *> * _Nonnull)tracks;

/**
 * @locale zh
 * @type api
 * @brief 设置允许参与自动起播选档和播放中 ABR 的候选轨道。
 * @param autoTrackCandidates 候选轨道。轨道必须来自当前播放源的 `tracks` 方法或 `videoEngine:didLoadTracks:` 回调，并且至少包含一个视频轨道。传入 nil、空数组或无效轨道时忽略本次设置，已有候选集合保持不变。传入当前播放源的全部轨道可恢复为全部轨道参与自动选档。
 */
/**
 * @locale en
 * @type api
 * @brief Set the tracks eligible for automatic startup selection and playback ABR.
 * @param autoTrackCandidates Candidate tracks. Tracks must come from the current source through `tracks` or `videoEngine:didLoadTracks:` and must include at least one video track. Passing nil, an empty array, or invalid tracks is ignored and leaves the existing candidate set unchanged. Pass all tracks of the current source to make all of them eligible.
 */
- (void)setAutoTrackCandidates:
    (NSArray<TTVideoEngineTrack *> * _Nullable)autoTrackCandidates;

/**
 * @locale zh
 * @type api
 * @brief 请求选择指定轨道，或请求自动选择视频轨道。
 * @param index 目标轨道的 `index`。传入 `TTVideoEngineTrackIndexAuto` 表示请求自动选择视频轨道。
 * @notes 自动起播选档和播放中 ABR 分别受 TTSDK 对应的全局开关控制。每次请求的成功或失败都会通过 `videoEngine:didChangeTrack:error:` 回调；自动选择请求返回的轨道索引为 `TTVideoEngineTrackIndexAuto`，后续每次 ABR 视频轨道切换也会通过该回调通知。
 */
/**
 * @locale en
 * @type api
 * @brief Request selection of a specific track or automatic selection of a video track.
 * @param index The target track's `index`. Pass `TTVideoEngineTrackIndexAuto` to request automatic video track selection.
 * @notes Automatic startup selection and playback ABR are controlled by their corresponding TTSDK global switches. Every request reports success or failure through `videoEngine:didChangeTrack:error:`. The track returned for an automatic-selection request has the index `TTVideoEngineTrackIndexAuto`, and every subsequent ABR video track change is also reported through the same callback.
 */
- (void)selectTrackWithIndex:(NSInteger)index;

@end

#endif /* TTVideoEngine_Track_h */
