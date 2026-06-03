# OneNet API 连接问题排查指南

## 当前状态

PyQt上位机项目已创建完成，但OneNet API认证失败。

错误信息：`code=10403, msg=authentication failed:invalid authorization`

## 已尝试的认证方式

1. ✗ 物模型API (POST /thingmodel/query-device-property) - 404错误
2. ✗ 历史数据点API + api-key header - 认证为空
3. ✗ 历史数据点API + MD5签名（无密钥） - 认证失败
4. ✗ 历史数据点API + HMAC-MD5签名（base64解码密钥） - padding错误
5. ✗ 历史数据点API + HMAC-MD5签名（字符串密钥） - 认证失败

## 需要确认的信息

### 1. Access Key的正确获取位置

请在OneNet控制台确认：
- 登录 https://open.iot.10086.cn
- 进入"产品管理" -> 选择产品"种子发芽环境监测"
- 查看以下位置的Key：
  - [ ] 产品概况 -> Access Key
  - [ ] 安全认证 -> Access Key
  - [ ] 设备详情 -> 设备密钥

### 2. 确认产品接入协议

在产品详情中确认：
- [ ] 接入协议类型：MQTT? HTTP? LwM2M?
- [ ] 数据协议：数据流? 物模型? IPSO?

### 3. 确认API版本

OneNet有多个API版本：
- [ ] 旧版API (api.heclouds.com)
- [ ] 新版API (iot-api.heclouds.com)
- [ ] Studio版本

### 4. 确认数据流名称

在设备详情中查看实际上传的数据流：
- [ ] 温度数据流ID：______
- [ ] 湿度数据流ID：______
- [ ] 光照数据流ID：______

## 推荐的解决方案

### 方案A：使用设备ID直接查询（如果支持）

如果你的产品支持设备ID查询，可以尝试：

```python
# 修改 api/onenet_api.py
url = f"https://api.heclouds.com/devices/{device_id}/datapoints"
headers = {"api-key": "你的API_KEY"}
```

需要提供：
- 设备ID（从截图看是 `OHJ5bXlBWnNTZXpS...`）

### 方案B：使用OneNet Studio API

如果是Studio版本，API地址和认证方式可能不同：

```python
url = "https://studio-api.heclouds.com/..."
```

### 方案C：直接查看OneNet开发文档

1. 登录OneNet控制台
2. 点击右上角"开发文档"
3. 找到你的产品对应的API文档
4. 复制文档中的示例代码

## 临时解决方案：使用模拟数据

如果暂时无法解决API问题，可以先用模拟数据测试界面：

修改 [`api/onenet_api.py`](api/onenet_api.py:1)：

```python
def get_device_data(self):
    # 返回模拟数据用于测试界面
    import random
    return {
        "temp": round(20 + random.random() * 10, 1),
        "humitidy": random.randint(40, 80),
        "light": random.randint(200, 800),
        "status": "模拟数据"
    }
```

## 下一步行动

请提供以下任一信息：

1. **完整的设备ID** - 可以尝试直接设备查询
2. **OneNet控制台截图** - 显示产品的API文档或认证信息
3. **产品接入协议类型** - 确认使用的协议
4. **或者先使用模拟数据** - 测试界面功能

## 联系方式

如需OneNet官方支持：
- 技术论坛：https://open.iot.10086.cn/bbs/
- 客服电话：10086
