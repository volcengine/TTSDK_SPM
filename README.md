本仓库是 TTSDK 的官方 Swift Package Manager (SPM) 发行版。关于 TTSDK 的功能详情，请参考对应的官网产品页：[视频点播](https://www.volcengine.com/docs/4/100095) ｜ [视频直播](https://www.volcengine.com/docs/6469/81141)  

### 集成方式

1. 在您的 Xcode 工程中，单击 **Package Dependencies** 页签下的 **+** 按钮。  
![img](./images/add_spm.PNG)
1. 在弹出的对话框右上角，输入 `git@github.com:volcengine/TTSDK_SPM.git`，输入要集成的 SDK 版本号，并单击 **Add Package**，添加 TTSDK 依赖。  
![img](./images/add_ttsdk_spm.PNG)	> 	推荐选择 **Exact Version** 作为 **Dependency Rule**。  


1. 按需选择依赖的组件，单击 **Add Package** 将组件添加到您的 Target 中。  
![img](./images/add_target.PNG)	
- `TTSDK_LivePull`：FLV、HLS、RTMP 协议直播拉流
- `TTSDK_LivePull-RTS`：FLV、HLS、RTMP、RTM 协议直播拉流  
- `TTSDK_LivePush`：RTMP 协议直播推流  
- `TTSDK_ScreenCapture`：直播录屏推流  
- `TTSDK_Player`：点播播放器  
- `TTSDK_Player_SR`：点播播放器，包含超分功能  
- `TTSDK_Player_H266`：点播播放器，包含 H.266 解码  

### 相关文档

如需更详细的功能集成说明和 API 文档，请参考官网文档：  
- [视频直播](https://www.volcengine.com/docs/6469/81141)
- [视频点播](https://www.volcengine.com/docs/4/52)


## Security and privacy
This project takes security seriously. 
For vulnerability reporting and supported versions, see [SECURITY.md](SECURITY.md)