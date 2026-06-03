import requests
import hashlib
import hmac
import base64
import time


class OneNetAPI:
    def __init__(self, product_id, device_name, api_key, api_url):
        self.product_id = product_id
        self.device_name = device_name
        self.api_key = api_key
        self.api_url = api_url

    def _generate_token(self):
        et = str(int(time.time()) + 3600)
        res = f"products/{self.product_id}"
        method = "md5"
        version = "2018-10-31"
        sign_str = et + '\n' + method + '\n' + res + '\n' + version
        sign = hmac.new(self.api_key.encode(), sign_str.encode(), hashlib.md5).hexdigest()
        return f"version={version}&res={res}&et={et}&method={method}&sign={sign}"

    def get_device_data(self):
        try:
            url = f"{self.api_url}/datapoint/history-datapoints"
            params = {
                "product_id": self.product_id,
                "device_name": self.device_name,
                "datastream_id": "temp,humitidy,light",
                "limit": 1
            }
            headers = {"authorization": self._generate_token()}
            
            response = requests.get(url, params=params, headers=headers, timeout=10)
            
            if response.status_code == 200:
                data = response.json()
                if data.get("code") == 0:
                    result = {"temp": 0, "humitidy": 0, "light": 0, "status": "在线"}
                    datastreams = data.get("data", {}).get("datastreams", [])
                    for ds in datastreams:
                        ds_id = ds.get("id")
                        datapoints = ds.get("datapoints", [])
                        if datapoints:
                            result[ds_id] = datapoints[0].get("value", 0)
                    return result
                else:
                    return {"error": f"code={data.get('code')}, msg={data.get('msg')}"}
            return {"error": f"HTTP {response.status_code}"}
        except Exception as e:
            return {"error": str(e)}
