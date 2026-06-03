"""测试OneNet API连接"""
import sys
import os
sys.path.insert(0, os.path.dirname(__file__))

from api.onenet_api import OneNetAPI
import json

def test_api():
    with open("config.json", "r", encoding="utf-8") as f:
        config = json.load(f)
    
    api = OneNetAPI(
        product_id=config["onenet"]["product_id"],
        device_name=config["onenet"]["device_name"],
        api_key=config["onenet"]["api_key"],
        api_url=config["onenet"]["api_url"]
    )
    
    print("正在测试OneNet API连接...")
    print(f"产品ID: {config['onenet']['product_id']}")
    print(f"设备名称: {config['onenet']['device_name']}")
    print("-" * 50)
    
    data = api.get_device_data()
    
    if "error" in data:
        print(f"[X] 连接失败: {data['error']}")
        print("\n可能的原因:")
        print("1. API Key不正确")
        print("2. 设备未上线")
        print("3. 网络连接问题")
        print("4. 数据流名称不匹配")
    else:
        print("[OK] 连接成功!")
        print(f"温度: {data['temp']} C")
        print(f"土壤湿度: {data['humitidy']}%")
        print(f"光照: {data['light']}lx")
        print(f"设备状态: {data['status']}")

if __name__ == "__main__":
    test_api()
