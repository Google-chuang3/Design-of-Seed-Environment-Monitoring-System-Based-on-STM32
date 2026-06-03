# 种子培育室环境监测上位机 - 使用指南

## 📦 安装步骤

### 1. 安装Python依赖

```bash
cd pyqt_monitor
pip install -r requirements.txt
```

### 2. 测试API连接

运行测试脚本验证OneNet API连接：

```bash
python test_api.py
```

如果看到 ✅ 连接成功，说明配置正确。

### 3. 运行上位机程序

```bash
python main.py
```

## 🎨 界面说明

程序启动后会显示三个数据卡片：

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
│  [刷新数据]                              │
└─────────────────────────────────────────┘
```

## ⚙️ 配置说明

编辑 [`config.json`](config.json:1) 文件修改配置：

```json
{
  "onenet": {
    "product_id": "jHPu8Hj37Y",      // OneNet产品ID
    "device_name": "SEED",            // 设备名称
    "api_key": "你的API密钥",         // OneNet API Key
    "api_url": "https://iot-api.heclouds.com"
  },
  "ui": {
    "refresh_interval": 5000,         // 刷新间隔（毫秒）
    "window_title": "种子培育室环境监测系统"
  }
}
```

## 🔧 功能特性

- ✅ 实时显示温度、土壤湿度、光照强度
- ✅ 每5秒自动刷新数据
- ✅ 支持手动刷新按钮
- ✅ 简洁的三卡片界面设计
- ✅ 显示设备在线状态和最后更新时间

## 📁 项目结构

```
pyqt_monitor/
├── main.py                 # 程序入口
├── test_api.py            # API测试脚本
├── config.json            # 配置文件
├── requirements.txt       # 依赖包列表
├── README.md             # 使用说明
├── api/
│   └── onenet_api.py     # OneNet API封装
└── ui/
    └── main_window.py    # 主窗口界面
```

## 🐛 常见问题

### 1. 连接失败

如果测试API时显示连接失败，请检查：
- API Key是否正确
- 设备是否在线（STM32设备需要先运行）
- 网络连接是否正常
- OneNet平台是否正常

### 2. 数据显示为0

- 确认STM32设备已经上传数据到OneNet
- 检查数据流名称是否匹配（temp, humitidy, light）

### 3. 界面无法启动

- 确认已安装PyQt5：`pip install PyQt5`
- 检查Python版本（建议3.7+）

## 📊 数据说明

从OneNet云平台读取的数据：
- **温度** (temp): 单位°C，来自DS18B20传感器
- **土壤湿度** (humitidy): 百分比，来自土壤湿度传感器
- **光照强度** (light): 单位lx，来自GY302光照传感器

## 🔐 安全提示

- 不要将 [`config.json`](config.json:1) 提交到公开仓库
- API Key是敏感信息，请妥善保管
- 已在 [`.gitignore`](.gitignore:1) 中排除配置文件
