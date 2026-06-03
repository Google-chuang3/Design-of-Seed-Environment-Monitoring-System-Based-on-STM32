#include "stm32f10x.h"
#include "esp8266.h"
#include "onenet.h"
#include "mqttkit.h"
#include "usart.h"
#include "delay.h"
#include <string.h>
#include <stdio.h>

#define PROID		"jHPu8Hj37Y"
#define AUTH_INFO	"version=2018-10-31&res=products%2FjHPu8Hj37Y%2Fdevices%2FSEED&et=2810378446&method=md5&sign=XHwYM4O79sqqN7ifM3icPw%3D%3D"
#define DEVID		"SEED"

extern unsigned char esp8266_buf[128];
extern float g_temp;
extern float g_lux;
extern float g_soil;

//==========================================================
//	函数名称：	OneNet_DevLink
//
//	函数功能：	与onenet创建连接
//
//	入口参数：	无
//
//	返回参数：	1-成功	0-失败
//
//	说明：		与onenet平台建立连接
//==========================================================
_Bool OneNet_DevLink(void)
{
	MQTT_PACKET_STRUCTURE mqttPacket = {NULL, 0, 0, 0};
	unsigned char *dataPtr;
	_Bool status = 1;
	
	if(MQTT_PacketConnect(PROID, AUTH_INFO, DEVID, 256, 1, MQTT_QOS_LEVEL0, NULL, NULL, 0, &mqttPacket) == 0)
	{
		ESP8266_SendData(mqttPacket._data, mqttPacket._len);
		dataPtr = ESP8266_GetIPD(250);
		if(dataPtr != NULL)
		{
			if(MQTT_UnPacketRecv(dataPtr) == MQTT_PKT_CONNACK)
			{
				switch(MQTT_UnPacketConnectAck(dataPtr))
				{
					case 0:status = 0;break;
					case 1:break;
					case 2:break;
					case 3:break;
					case 4:break;
					case 5:break;
					default:break;
				}
			}
		}
		MQTT_DeleteBuffer(&mqttPacket);
	}
	return status;
}

unsigned char MqttOnenet_Savedata(char *t_payload, const char *name, float value)
{
	char t_json[200];
	unsigned short json_len;
	
	sprintf(t_json, "{\"id\":\"123\",\"version\":\"1.0\",\"params\":{\"%s\":{\"value\":%.1f}}}", name, value);
	json_len = strlen(t_json);
	memcpy(t_payload, t_json, json_len);
	
	return json_len;
}

//==========================================================
//	函数名称：	OneNet_SendData
//
//	函数功能：	上传数据到平台
//
//	入口参数：	type：发送数据的格式
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void OneNet_SendData(void)
{
	MQTT_PACKET_STRUCTURE mqttPacket;
	char buf[200];
	short body_len = 0, i = 0;
	
	// ----- 发送温度 temp -----
	memset(buf, 0, sizeof(buf));
	body_len = MqttOnenet_Savedata(buf, "temp", g_temp);
	if(body_len)
	{
		mqttPacket._data = NULL; mqttPacket._len = 0; mqttPacket._size = 0; mqttPacket._memFlag = 0;
		if(MQTT_PacketSaveData(DEVID, body_len, NULL, 5, &mqttPacket) == 0)
		{
			for(i = 0; i < body_len; i++)
				mqttPacket._data[mqttPacket._len++] = buf[i];
			ESP8266_SendData(mqttPacket._data, mqttPacket._len);
			MQTT_DeleteBuffer(&mqttPacket);
		}
	}
	delay_ms(200);	// 等待 ESP8266 完成上一条发送
	
	// ----- 发送湿度 humitidy -----
	memset(buf, 0, sizeof(buf));
	body_len = MqttOnenet_Savedata(buf, "humitidy", g_soil);
	if(body_len)
	{
		mqttPacket._data = NULL; mqttPacket._len = 0; mqttPacket._size = 0; mqttPacket._memFlag = 0;
		if(MQTT_PacketSaveData(DEVID, body_len, NULL, 5, &mqttPacket) == 0)
		{
			for(i = 0; i < body_len; i++)
				mqttPacket._data[mqttPacket._len++] = buf[i];
			ESP8266_SendData(mqttPacket._data, mqttPacket._len);
			MQTT_DeleteBuffer(&mqttPacket);
		}
	}
	delay_ms(200);	// 等待 ESP8266 完成上一条发送
	
	// ----- 发送光照 light -----
	memset(buf, 0, sizeof(buf));
	body_len = MqttOnenet_Savedata(buf, "light", g_lux);
	if(body_len)
	{
		mqttPacket._data = NULL; mqttPacket._len = 0; mqttPacket._size = 0; mqttPacket._memFlag = 0;
		if(MQTT_PacketSaveData(DEVID, body_len, NULL, 5, &mqttPacket) == 0)
		{
			for(i = 0; i < body_len; i++)
				mqttPacket._data[mqttPacket._len++] = buf[i];
			ESP8266_SendData(mqttPacket._data, mqttPacket._len);
			MQTT_DeleteBuffer(&mqttPacket);
		}
	}
}

//==========================================================
//	函数名称：	OneNet_ReplyGetData
//
//	函数功能：	响应读请求
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		响应云平台读请求，上报当前传感器数据
//==========================================================
void OneNet_ReplyGetData(const char *msg_id)
{
	MQTT_PACKET_STRUCTURE mqttPacket = {NULL, 0, 0, 0};
	char topic[64];
	char payload[256];
	
	snprintf(topic, sizeof(topic), "$sys/%s/%s/thing/property/get_reply", PROID, DEVID);
	snprintf(payload, sizeof(payload),
		"{\"id\":\"%s\",\"code\":200,\"msg\":\"success\",\"data\":{\"temp\":{\"value\":%.1f},\"humitidy\":{\"value\":%.1f},\"light\":{\"value\":%.1f}}}",
		msg_id, g_temp, g_soil, g_lux);
	
	if(MQTT_PacketPublish(MQTT_PUBLISH_ID, topic, payload, strlen(payload), MQTT_QOS_LEVEL0, 0, 1, &mqttPacket) == 0)
	{
		ESP8266_SendData(mqttPacket._data, mqttPacket._len);
		MQTT_DeleteBuffer(&mqttPacket);
	}
}

//==========================================================
//	函数名称：	OneNet_RevPro
//
//	函数功能：	处理云平台下发消息
//
//	入口参数：	cmd：接收到的数据
//
//	返回参数：	无
//
//	说明：		处理读请求并响应
//==========================================================
void OneNet_RevPro(unsigned char *cmd)
{
	char *req_payload = NULL;
	char *cmdid_topic = NULL;
	unsigned short topic_len = 0;
	unsigned short req_len = 0;
	unsigned char qos = 0;
	static unsigned short pkt_id = 0;
	unsigned char type = 0;
	char msg_id[16] = "123";
	char *id_start, *id_end;
	
	type = MQTT_UnPacketRecv(cmd);
	if(type == MQTT_PKT_PUBLISH)
	{
		if(MQTT_UnPacketPublish(cmd, &cmdid_topic, &topic_len, &req_payload, &req_len, &qos, &pkt_id) == 0)
		{
			if(strstr(cmdid_topic, "property/get") != NULL)
			{
				id_start = strstr(req_payload, "\"id\":\"");
				if(id_start != NULL)
				{
					id_start += 6;
					id_end = strchr(id_start, '\"');
					if(id_end != NULL && (id_end - id_start) < 15)
					{
						memcpy(msg_id, id_start, id_end - id_start);
						msg_id[id_end - id_start] = '\0';
					}
				}
				OneNet_ReplyGetData(msg_id);
			}
			MQTT_FreeBuffer(cmdid_topic);
			MQTT_FreeBuffer(req_payload);
		}
	}
	ESP8266_Clear();
}

//==========================================================
//	函数名称：	OneNET_Subscribe
//
//	函数功能：	订阅读请求主题
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		订阅云平台下发的读请求主题
//==========================================================
void OneNet_Subscribe(void)
{
	MQTT_PACKET_STRUCTURE mqtt_packet = {NULL, 0, 0, 0};
	char topic_buf[64];
	const char *topic = topic_buf;
	
	snprintf(topic_buf, sizeof(topic_buf), "$sys/%s/%s/thing/property/get", PROID, DEVID);
	
	if(MQTT_PacketSubscribe(MQTT_SUBSCRIBE_ID, MQTT_QOS_LEVEL0, &topic, 1, &mqtt_packet) == 0)
	{
		ESP8266_SendData(mqtt_packet._data, mqtt_packet._len);
		MQTT_DeleteBuffer(&mqtt_packet);
	}
}
