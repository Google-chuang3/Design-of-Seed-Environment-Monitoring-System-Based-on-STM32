#ifndef _ONENET_H_
#define _ONENET_H_
#include "sys.h"

extern uint8_t g_recv_flag;
extern uint8_t g_get_flag;
extern uint8_t g_reply_flag;

_Bool OneNet_DevLink(void);
void OneNet_Subscribe(void);
void OneNet_SendData(void);
void OneNet_RevPro(unsigned char *cmd);
void OneNet_ReplyGetData(const char *msg_id);
unsigned char MqttOnenet_Savedata(char *t_payload, const char *name, float value);

#endif
