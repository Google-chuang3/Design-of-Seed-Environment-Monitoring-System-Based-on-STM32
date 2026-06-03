# OneNET环境监测App功能增强计划

## 项目概述
为现有的OneNET连接App添加自动监测功能，实现对温度(temp)、湿度(humidity)、光照(light)三个参数的定时查询，并支持光照阈值告警。

## 核心需求
1. **硬编码OneNET配置**
   - 产品ID: `jHPu8Hj37Y`
   - 设备名: `SEED`
   - Token: `version=2018-10-31&res=products%2FjHPu8Hj37Y%2Fdevices%2FSEED&et=2810378446&method=md5&sign=XHwYM4O79sqqN7ifM3icPw%3D%3D`

2. **定时监测功能**
   - 每2秒自动查询temp、humidity、light三个数据点
   - 在界面上实时显示这三个数值

3. **光照阈值告警**
   - 用户可设置light的阈值
   - 当light值超过阈值时，界面显示警告文字和颜色变化

## 技术方案

### 1. 语言选择
使用**Java**语言实现（与现有项目保持一致）

### 2. 架构设计

```mermaid
graph TD
    A[MainActivity启动] --> B[初始化UI组件]
    B --> C[硬编码OneNET配置]
    C --> D[启动定时器Handler]
    D --> E[每2秒执行查询]
    E --> F[HTTP GET请求OneNET API]
    F --> G[解析JSON响应]
    G --> H[更新UI显示temp/humidity/light]
    H --> I{light > 阈值?}
    I -->|是| J[显示警告样式]
    I -->|否| K[显示正常样式]
    J --> E
    K --> E
```

### 3. 文件结构

需要创建/修改的文件：

```
app/src/main/
├── java/com/example/seed/
│   └── MainActivity.java          # 主Activity（Java版本）
├── res/
│   └── layout/
│       └── activity_main.xml      # 主界面布局
└── AndroidManifest.xml            # 已存在，需确认配置
```

### 4. UI设计

#### 界面布局组件
1. **配置区域**（只读，显示硬编码的配置）
   - 产品ID显示
   - 设备名显示
   - Token显示（部分隐藏）

2. **监测数据显示区域**
   - 温度(temp)显示卡片
   - 湿度(humidity)显示卡片
   - 光照(light)显示卡片（支持告警样式）

3. **阈值设置区域**
   - Light阈值输入框
   - 设置按钮

4. **控制区域**（保留原有功能）
   - 开灯按钮
   - 关灯按钮
   - 启动/停止监测按钮

5. **日志区域**
   - 滚动日志显示

#### 告警样式设计
- **正常状态**: 白色背景，黑色文字
- **告警状态**: 红色背景，白色文字，显示"⚠️ 光照超标！"

### 5. 核心功能实现

#### 5.1 定时轮询机制
```java
// 使用Handler实现定时任务
private Handler monitorHandler = new Handler();
private Runnable monitorRunnable = new Runnable() {
    @Override
    public void run() {
        queryMultipleData(); // 查询temp、humidity、light
        monitorHandler.postDelayed(this, 2000); // 2秒后再次执行
    }
};
```

#### 5.2 批量数据查询
- API端点: `https://iot-api.heclouds.com/thingmodel/query-device-property`
- 查询参数: `product_id=jHPu8Hj37Y&device_name=SEED`
- 解析返回的data数组，提取temp、humidity、light的value

#### 5.3 阈值检测逻辑
```java
if (lightValue > lightThreshold) {
    // 显示告警样式
    lightCardView.setBackgroundColor(Color.RED);
    lightTextView.setTextColor(Color.WHITE);
    warningTextView.setVisibility(View.VISIBLE);
} else {
    // 显示正常样式
    lightCardView.setBackgroundColor(Color.WHITE);
    lightTextView.setTextColor(Color.BLACK);
    warningTextView.setVisibility(View.GONE);
}
```

### 6. 依赖配置

需要在[`app/build.gradle`](app/build.gradle:1)中添加：

```gradle
dependencies {
    // OkHttp for HTTP requests
    implementation 'com.squareup.okhttp3:okhttp:4.9.3'
    
    // CardView for UI
    implementation 'androidx.cardview:cardview:1.0.0'
    
    // 现有依赖保持不变
    implementation 'androidx.appcompat:appcompat:1.4.1'
    implementation 'com.google.android.material:material:1.5.0'
}
```

### 7. 权限配置

[`AndroidManifest.xml`](app/src/main/AndroidManifest.xml:1)需要包含：
```xml
<uses-permission android:name="android.permission.INTERNET" />
<uses-permission android:name="android.permission.ACCESS_NETWORK_STATE" />
```

## 实现步骤

### 步骤1: 更新Gradle依赖
修改[`app/build.gradle`](app/build.gradle:1)，添加OkHttp和CardView依赖

### 步骤2: 创建布局文件
创建[`app/src/main/res/layout/activity_main.xml`](app/src/main/res/layout/activity_main.xml)，包含：
- 配置信息显示区（只读）
- 三个数据监测卡片（temp、humidity、light）
- 阈值设置输入框
- 控制按钮（开灯、关灯、启动/停止监测）
- 日志滚动区域

### 步骤3: 创建MainActivity.java
创建[`app/src/main/java/com/example/seed/MainActivity.java`](app/src/main/java/com/example/seed/MainActivity.java)，实现：
- 硬编码OneNET配置常量
- UI组件初始化
- Handler定时器
- HTTP查询方法（使用OkHttp）
- JSON解析逻辑
- 阈值检测和UI更新
- 开关灯控制（保留原功能）

### 步骤4: 测试验证
- 启动应用，验证定时查询是否正常
- 设置不同的light阈值，验证告警功能
- 测试开关灯控制功能

## 关键代码片段

### MainActivity核心结构
```java
public class MainActivity extends AppCompatActivity {
    // 硬编码配置
    private static final String PRODUCT_ID = "jHPu8Hj37Y";
    private static final String DEVICE_NAME = "SEED";
    private static final String AUTH_TOKEN = "version=2018-10-31&res=products%2FjHPu8Hj37Y%2Fdevices%2FSEED&et=2810378446&method=md5&sign=XHwYM4O79sqqN7ifM3icPw%3D%3D";
    
    // OkHttp客户端
    private OkHttpClient client;
    
    // UI组件
    private TextView tvTemp, tvHumidity, tvLight;
    private EditText etLightThreshold;
    private CardView cardLight;
    private TextView tvWarning;
    
    // 定时器
    private Handler monitorHandler;
    private boolean isMonitoring = false;
    
    // 阈值
    private float lightThreshold = 1000.0f;
    
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        // 初始化
    }
    
    private void startMonitoring() {
        // 启动定时查询
    }
    
    private void stopMonitoring() {
        // 停止定时查询
    }
    
    private void queryMultipleData() {
        // 查询temp、humidity、light
    }
    
    private void checkLightThreshold(float lightValue) {
        // 检测阈值并更新UI
    }
}
```

## 注意事项

1. **网络请求在主线程问题**: 使用OkHttp的异步方法`enqueue()`避免阻塞主线程
2. **内存泄漏**: 在`onDestroy()`中移除Handler的回调
3. **数据解析**: OneNET返回的data是数组，需要遍历找到对应identifier
4. **阈值输入验证**: 需要验证用户输入的阈值是否为有效数字
5. **Token安全**: 虽然要求硬编码，但生产环境应使用更安全的方式存储

## 预期效果

1. 应用启动后自动开始监测
2. 界面每2秒刷新显示temp、humidity、light的最新值
3. 用户可以随时修改light阈值
4. 当light超过阈值时，对应卡片变红并显示警告文字
5. 保留原有的开关灯控制功能
6. 日志区域记录所有操作和数据变化

## 后续优化建议

1. 添加数据历史记录和图表展示
2. 支持自定义查询间隔
3. 添加temp和humidity的阈值告警
4. 支持多设备切换
5. 添加数据导出功能
