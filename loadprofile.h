#include "at32f4xx.h"

void Loadprofile_SMIP(void);
void A_value(void);
void Loadprofile_Taip(char *pt, uint16_t packet_len);
void Loadprofile_Taip_Continue(void);
void Not_for_loadprofile(void);
void Not_for_loadprofile2(char index);
void loadprofile_capture_objects(void);
void loadprofile_buffer(void);
void loadprofile_capture_period(void);
void loadprofile_with_period(void);
void number_of_loadprofile(void);
void change_for_OWOC(char *original,char *Data_ouput);

extern uint8_t David_riva_mark;
extern uint8_t getload_flag;
