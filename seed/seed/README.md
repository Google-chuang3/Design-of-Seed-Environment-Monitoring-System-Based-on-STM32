# OneNET环境监测App - 使用说明

## 🔧 首次运行前的准备

### 1. 同步Gradle依赖
在Android Studio中：
1. 点击顶部工具栏的 **File** → **Sync Project with Gradle Files**
2. 或者点击提示栏中的 **Sync Now** 按钮
3. 等待依赖下载完成（需要网络连接）

### 2. 解决Gradle版本问题（如果遇到）
如果遇到 "Can't use Java 23.0.2 and Gradle 7.4" 错误：
- 方案1：在Android Studio中设置使用JDK 11或17
  - File → Settings → Build, Execution, Deployment → Build Tools → Gradle
  - Gradle JDK 选择 JDK 11 或 17
- 方案2：升级Gradle版本到8.0+（修改gradle/wrapper/gradle-wrapper.properties）

### 3. 构建项目
1. 点击 **Build** → **Make Project** 或按 Ctrl+F9
2. 等待构建完成，确保没有错误

### 4. 运行应用
1. 连接Android设备或启动模拟器
2. 点击运行按钮（绿色三角形）或按 Shift+F10
3. 选择目标设备

## 📱 应用功能说明

### 硬编码配置（已内置）
- **产品ID**: jHPu8Hj37Y
- **设备名**: SEED
- **Token**: version=2018-10-31&res=products%2FjHPu8Hj37Y%2Fdevices%2FSEED&et=2810378446&method=md5&sign=XHwYM4O79sqqN7ifM3icPw%3D%3D

### 主要功能

#### 1. 自动监测
- 点击 **"启动监测"** 按钮开始
- 每2秒自动查询一次 temp、humidity、light 数据
- 实时更新界面显示
- 点击 **"停止监测"** 停止查询

#### 2. 光照阈值告警
- 在输入框中设置光照阈值（默认1000）
- 点击 **"设置"** 按钮应用
- 当 light > 阈值时：
  - 光照卡片背景变为红色
  - 数值文字变为白色
  - 显示 "⚠️ 超标" 警告
- 当 light ≤ 阈值时恢复正常样式

#### 3. 设备控制
- **💡 开灯**：发送 LED=true 指令到OneNET
- **🌑 关灯**：发送 LED=false 指令到OneNET

#### 4. 日志记录
- 底部滚动区域显示所有操作日志
- 包含时间戳、操作类型、结果信息

## 🐛 常见问题

### Q1: 编译错误 "Cannot resolve symbol 'okhttp3'"
**A**: 需要同步Gradle依赖
- 点击 File → Sync Project with Gradle Files
- 等待依赖下载完成

### Q2: 运行时网络请求失败
**A**: 检查以下几点：
- 设备/模拟器是否联网
- AndroidManifest.xml 是否包含 INTERNET 权限（已添加）
- OneNET Token 是否有效

### Q3: 界面显示 "--" 不更新
**A**: 可能原因：
- 未点击"启动监测"按钮
- 网络连接问题
- OneNET设备未上报数据
- 查看日志区域的错误信息

### Q4: 光照阈值不生效
**A**: 
- 确保点击了"设置"按钮
- 输入的阈值必须是有效数字
- 查看日志确认阈值已设置

## 📊 数据格式说明

### OneNET API返回格式
```json
{
  "code": 0,
  "msg": "success",
  "data": [
    {"identifier": "temp", "value": "25.5"},
    {"identifier": "humidity", "value": "60.2"},
    {"identifier": "light", "value": "850"}
  ]
}
```

### 需要的标识符
- `temp` - 温度
- `humidity` - 湿度  
- `light` - 光照

## 🔍 调试技巧

1. **查看日志**：应用底部的日志区域会显示所有操作和错误
2. **Logcat**：在Android Studio的Logcat中可以看到更详细的日志
3. **网络抓包**：可以使用Charles或Fiddler查看HTTP请求详情

## 📝 代码文件说明

- [`MainActivity.java`](app/src/main/java/com/example/seed/MainActivity.java) - 主要业务逻辑
- [`activity_main.xml`](app/src/main/res/layout/activity_main.xml) - UI布局
- [`build.gradle`](app/build.gradle) - 依赖配置
- [`AndroidManifest.xml`](app/src/main/AndroidManifest.xml) - 应用配置

## 🚀 下一步优化建议

1. 添加数据历史记录和图表
2. 支持temp和humidity的阈值告警
3. 添加声音或震动提醒
4. 支持多设备切换
5. 数据本地缓存
6. 网络状态检测和重连机制
