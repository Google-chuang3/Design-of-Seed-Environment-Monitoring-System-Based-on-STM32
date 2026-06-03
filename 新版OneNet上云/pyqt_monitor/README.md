# 种子培育室环境监测上位机

## 安装依赖

```bash
pip install -r requirements.txt
```

## 运行程序

```bash
cd pyqt_monitor
python main.py
```

## 配置说明

编辑 [`config.json`](config.json) 文件修改配置：
- `product_id`: OneNet产品ID
- `device_name`: 设备名称
- `api_key`: OneNet API密钥
- `refresh_interval`: 数据刷新间隔（毫秒）

## 功能特性

- 实时显示温度、土壤湿度、光照强度
- 每5秒自动刷新数据
- 支持手动刷新
- 简洁的三卡片界面设计
