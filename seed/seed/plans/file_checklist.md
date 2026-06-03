# 需要创建和修改的文件清单

## 📋 文件列表

### 1. 需要创建的文件

#### ✅ [`app/src/main/java/com/example/seed/MainActivity.java`](app/src/main/java/com/example/seed/MainActivity.java)
**作用**: 主Activity，实现所有业务逻辑
**关键功能**:
- 硬编码OneNET配置（产品ID、设备名、Token）
- 使用Handler实现每2秒定时查询
- HTTP请求查询temp、humidity、light数据
- 阈值检测和告警UI更新
- 开关灯控制功能

**核心方法**:
```java
- onCreate(): 初始化UI和配置
- startMonitoring(): 启动定时监测
- stopMonitoring(): 停止定时监测
- queryMultipleData(): 查询三个数据点
- parseAndUpdateUI(String response): 解析JSON并更新UI
- checkLightThreshold(float value): 检测光照阈值
- sendLightCommand(boolean turnOn): 发送开关灯指令
```

---

#### ✅ [`app/src/main/res/layout/activity_main.xml`](app/src/main/res/layout/activity_main.xml)
**作用**: 主界面布局文件
**UI组件结构**:

```
ScrollView
└── LinearLayout (垂直)
    ├── TextView (标题: "环境监测控制端")
    │
    ├── CardView (配置信息区 - 只读显示)
    │   └── LinearLayout
    │       ├── TextView (产品ID: jHPu8Hj37Y)
    │       ├── TextView (设备名: SEED)
    │       └── TextView (Token: 部分显示)
    │
    ├── CardView (监测数据显示区)
    │   └── LinearLayout (水平)
    │       ├── CardView (温度卡片)
    │       │   ├── TextView (标签: "温度")
    │       │   └── TextView (数值: id=tv_temp)
    │       │
    │       ├── CardView (湿度卡片)
    │       │   ├── TextView (标签: "湿度")
    │       │   └── TextView (数值: id=tv_humidity)
    │       │
    │       └── CardView (光照卡片 - 支持告警样式)
    │           ├── TextView (标签: "光照")
    │           ├── TextView (数值: id=tv_light)
    │           └── TextView (警告: id=tv_light_warning)
    │
    ├── CardView (阈值设置区)
    │   └── LinearLayout (水平)
    │       ├── EditText (id=et_light_threshold, hint="光照阈值")
    │       └── Button (id=btn_set_threshold, text="设置阈值")
    │
    ├── CardView (控制区)
    │   └── LinearLayout (水平)
    │       ├── Button (id=btn_light_on, text="💡 开灯")
    │       ├── Button (id=btn_light_off, text="🌑 关灯")
    │       └── Button (id=btn_toggle_monitor, text="启动监测")
    │
    └── CardView (日志区)
        └── NestedScrollView (id=scroll_log)
            └── TextView (id=tv_log)
```

**关键ID**:
- `tv_temp`: 温度显示
- `tv_humidity`: 湿度显示
- `tv_light`: 光照显示
- `card_light`: 光照卡片（用于改变背景色）
- `tv_light_warning`: 光照警告文字
- `et_light_threshold`: 阈值输入框
- `btn_set_threshold`: 设置阈值按钮
- `btn_light_on`: 开灯按钮
- `btn_light_off`: 关灯按钮
- `btn_toggle_monitor`: 启动/停止监测按钮
- `tv_log`: 日志显示

---

### 2. 需要修改的文件

#### 🔧 [`app/build.gradle`](app/build.gradle:1)
**需要添加的依赖**:
```gradle
dependencies {
    // 现有依赖
    implementation 'androidx.appcompat:appcompat:1.4.1'
    implementation 'com.google.android.material:material:1.5.0'
    
    // 新增依赖
    implementation 'com.squareup.okhttp3:okhttp:4.9.3'  // HTTP请求
    implementation 'androidx.cardview:cardview:1.0.0'   // 卡片视图
    implementation 'androidx.core:core:1.7.0'           // NestedScrollView支持
    
    // 测试依赖（保持不变）
    testImplementation 'junit:junit:4.13.2'
    androidTestImplementation 'androidx.test.ext:junit:1.1.3'
    androidTestImplementation 'androidx.test.espresso:espresso-core:3.4.0'
}
```

---

#### ✓ [`app/src/main/AndroidManifest.xml`](app/src/main/AndroidManifest.xml:1)
**需要确认的配置**:
```xml
<!-- 权限声明（已存在，需确认） -->
<uses-permission android:name="android.permission.INTERNET" />
<uses-permission android:name="android.permission.ACCESS_NETWORK_STATE" />

<!-- MainActivity配置（已存在，需确认） -->
<activity
    android:name=".MainActivity"
    android:exported="true">
    <intent-filter>
        <action android:name="android.intent.action.MAIN" />
        <category android:name="android.intent.category.LAUNCHER" />
    </intent-filter>
</activity>
```

---

## 🔄 数据流程图

```mermaid
sequenceDiagram
    participant User
    participant MainActivity
    participant Handler
    participant OkHttp
    participant OneNET

    User->>MainActivity: 启动应用
    MainActivity->>MainActivity: 初始化UI和配置
    User->>MainActivity: 点击"启动监测"
    MainActivity->>Handler: 启动定时任务
    
    loop 每2秒
        Handler->>MainActivity: 触发查询
        MainActivity->>OkHttp: 发起HTTP GET请求
        OkHttp->>OneNET: 查询设备属性
        OneNET-->>OkHttp: 返回JSON数据
        OkHttp-->>MainActivity: 返回响应
        MainActivity->>MainActivity: 解析JSON
        MainActivity->>MainActivity: 更新UI显示temp/humidity/light
        MainActivity->>MainActivity: 检测light阈值
        alt light > threshold
            MainActivity->>MainActivity: 显示告警样式
        else light <= threshold
            MainActivity->>MainActivity: 显示正常样式
        end
    end
    
    User->>MainActivity: 点击"开灯"
    MainActivity->>OkHttp: 发起HTTP POST请求
    OkHttp->>OneNET: 发送控制指令
    OneNET-->>OkHttp: 返回结果
    OkHttp-->>MainActivity: 返回响应
    MainActivity->>MainActivity: 记录日志
```

---

## 📊 OneNET API说明

### 查询设备属性 API
- **方法**: GET
- **URL**: `https://iot-api.heclouds.com/thingmodel/query-device-property`
- **参数**: 
  - `product_id=jHPu8Hj37Y`
  - `device_name=SEED`
- **请求头**: 
  - `Authorization: version=2018-10-31&res=products%2FjHPu8Hj37Y%2Fdevices%2FSEED&et=2810378446&method=md5&sign=XHwYM4O79sqqN7ifM3icPw%3D%3D`

**响应示例**:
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

### 控制设备属性 API
- **方法**: POST
- **URL**: `https://iot-api.heclouds.com/thingmodel/set-device-property`
- **请求头**: 
  - `Authorization: [同上]`
  - `Content-Type: application/json`
- **请求体**:
```json
{
  "product_id": "jHPu8Hj37Y",
  "device_name": "SEED",
  "params": {
    "LED": true
  }
}
```

---

## 🎨 UI样式说明

### 正常状态
- 光照卡片背景: `#FFFFFF` (白色)
- 光照数值颜色: `#FF9500` (橙色)
- 警告文字: 隐藏

### 告警状态
- 光照卡片背景: `#FF3B30` (红色)
- 光照数值颜色: `#FFFFFF` (白色)
- 警告文字: 显示 "⚠️ 光照超标！"，颜色 `#FFFFFF`

---

## ⚙️ 配置常量

在MainActivity中硬编码的常量：
```java
private static final String PRODUCT_ID = "jHPu8Hj37Y";
private static final String DEVICE_NAME = "SEED";
private static final String AUTH_TOKEN = "version=2018-10-31&res=products%2FjHPu8Hj37Y%2Fdevices%2FSEED&et=2810378446&method=md5&sign=XHwYM4O79sqqN7ifM3icPw%3D%3D";
private static final String API_BASE_URL = "https://iot-api.heclouds.com";
private static final int MONITOR_INTERVAL = 2000; // 2秒
```

---

## 🚀 实现优先级

1. **高优先级** (核心功能)
   - [ ] 创建MainActivity.java
   - [ ] 创建activity_main.xml
   - [ ] 更新build.gradle添加依赖
   - [ ] 实现定时查询功能
   - [ ] 实现阈值检测和告警

2. **中优先级** (辅助功能)
   - [ ] 实现开关灯控制
   - [ ] 添加日志记录
   - [ ] 优化UI样式

3. **低优先级** (可选优化)
   - [ ] 添加输入验证
   - [ ] 添加网络状态检测
   - [ ] 优化错误处理

---

## 📝 注意事项

1. **包名一致性**: 确保MainActivity的包名为`com.example.seed`
2. **资源ID命名**: 使用下划线命名法，如`tv_temp`、`btn_light_on`
3. **线程安全**: 所有UI更新必须在主线程执行，使用`runOnUiThread()`
4. **内存管理**: 在`onDestroy()`中清理Handler回调，避免内存泄漏
5. **异常处理**: 网络请求和JSON解析都需要try-catch保护
6. **用户体验**: 添加加载状态提示，避免用户等待时无反馈
