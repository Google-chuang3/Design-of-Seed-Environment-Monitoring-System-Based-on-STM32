# 种子培育室环境监测上位机 - 项目规划

## 📋 项目概述

基于现有OneNet设备，创建一个简洁的PyQt5上位机界面，实时显示三个环境参数：
- **温度** (temp)
- **土壤湿度** (humitidy) 
- **光照强度** (light)

## 🔑 OneNet API 访问信息

### 已确认信息
- **产品ID**: `jHPu8Hj37Y`
- **设备名称**: `SEED`
- **API Key**: `K1mLB6N3z3GB/Zm3s201/a9DpTWpE4dTfY` ✅
- **数据流名称**：
  - 温度：`temp`
  - 土壤湿度：`humitidy`
  - 光照：`light`

## 🌐 OneNet HTTP API 调用方式

### 推荐方式：物模型API
```
POST https://iot-api.heclouds.com/thingmodel/query-device-property
Headers:
  authorization: version=2018-10-31&res=products/jHPu8Hj37Y&et={过期时间}&method=md5&sign={签名}
  Content-Type: application/json
Body:
  {
    "product_id": "jHPu8Hj37Y",
    "device_name": "SEED"
  }
```

### 备用方式：旧版数据流API（如果设备ID可用）
```
GET https://api.heclouds.com/devices/{设备ID}/datapoints
Headers:
  api-key: K1mLB6N3z3GB/Zm3s201/a9DpTWpE4dTfY
```

## 📁 项目结构设计

```
pyqt_monitor/
├── main.py                 # 程序入口
├── config.json            # 配置文件
├── ui/
│   └── main_window.py     # 主窗口界面
├── api/
│   └── onenet_api.py      # OneNet API封装
├── requirements.txt       # 依赖包列表
└── .gitignore            # 忽略配置文件
```

## 🎨 界面设计方案

```
┌─────────────────────────────────────────┐
│  种子培育室环境监测系统                    │
├─────────────────────────────────────────┤
│                                         │
│  ┌───────────┐  ┌───────────┐  ┌──────┐│
│  │  温度 🌡️   │  │ 土壤湿度 💧 │  │ 光照 ☀│
│  │           │  │           │  │      ││
│  │  25.5°C   │  │   65%     │  │ 450lx││
│  │           │  │           │  │      ││
│  └───────────┘  └───────────┘  └──────┘│
│                                         │
│  设备状态: ● 在线                        │
│  最后更新: 2026-03-27 19:37:25          │
│                                         │
│  [刷新数据]  [设置]                      │
└─────────────────────────────────────────┘
```

## 🔧 技术实现要点

### 1. OneNet API认证
- 使用MD5签名方式生成authorization token
- 签名算法：`md5(res + et + method + version + key)`

### 2. 数据刷新机制
- QTimer每5秒自动刷新
- 手动刷新按钮

### 3. 配置管理
- config.json存储API Key等信息
- 首次运行引导配置

### 4. 依赖包
```
PyQt5>=5.15.0
requests>=2.28.0
```

## 🏗️ 系统架构图

```mermaid
graph LR
    A[PyQt主界面] --> B[OneNet API模块]
    B --> C[HTTP请求]
    C --> D[OneNet云平台]
    D --> E[SEED设备]
    A --> F[QTimer定时器]
    F --> B
    A --> G[配置管理]
    G --> H[config.json]
```

## 📊 数据流程图

```mermaid
graph TD
    A[启动程序] --> B[读取配置文件]
    B --> C{配置是否完整?}
    C -->|否| D[弹出配置对话框]
    D --> E[保存配置]
    C -->|是| F[初始化主窗口]
    E --> F
    F --> G[启动定时器]
    G --> H[调用OneNet API]
    H --> I{请求成功?}
    I -->|是| J[解析JSON数据]
    I -->|否| K[显示错误信息]
    J --> L[更新界面显示]
    L --> M[等待下次刷新]
    M --> H
```

## ⚙️ 配置文件示例

```json
{
  "onenet": {
    "product_id": "jHPu8Hj37Y",
    "device_name": "SEED",
    "api_key": "K1mLB6N3z3GB/Zm3s201/a9DpTWpE4dTfY",
    "api_url": "https://iot-api.heclouds.com"
  },
  "ui": {
    "refresh_interval": 5000,
    "window_title": "种子培育室环境监测系统"
  }
}
```

## 📝 关键代码模块说明

### 1. OneNet API模块 (api/onenet_api.py)
- `get_device_data()` - 获取设备最新数据
- `parse_response()` - 解析API响应
- `generate_auth_token()` - 生成MD5认证token

### 2. 主窗口模块 (ui/main_window.py)
- 三个数据显示卡片（QFrame）
- 自动刷新定时器
- 状态栏显示连接状态

### 3. 主程序 (main.py)
- 程序入口
- 配置加载
- 异常处理

## ✅ 实施步骤

1. 创建项目目录结构
2. 实现OneNet API调用模块（含MD5签名）
3. 创建PyQt主窗口界面
4. 实现数据刷新定时器
5. 添加配置文件支持
6. 测试API连接和数据显示

## 🎯 项目特点

- **最小化设计**：只实现核心功能
- **简洁界面**：三个大卡片清晰显示
- **自动刷新**：5秒更新一次数据
- **配置化**：所有参数可配置
- **错误处理**：完善的异常处理机制
