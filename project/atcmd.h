#ifndef _APP_IOT_ATCMD_H_
#define _APP_IOT_ATCMD_H_
extern void sys_atcmd_init(void);
extern sysevt_hdl_res sys_atcmd_event_hdl(uint32 event_id, uint32 data, uint32 priv);
extern int32 sys_atcmd_proc_wifi_event(uint8 ifidx, uint16 evt, uint32 param1, uint32 param2);
#endif
