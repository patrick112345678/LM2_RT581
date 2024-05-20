#include "at32f4xx.h"

void udf_get_time_event(void);
void udf_capture_object(void);
void udf_capture_period(void);
void udf_event_notification(uint8_t *meter_data);

extern uint8_t event_count;
extern int Event_Notification;
extern uint8_t Event_Notification_Buff[40];
