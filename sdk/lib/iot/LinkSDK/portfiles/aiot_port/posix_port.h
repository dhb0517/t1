#ifndef __POSIX_PORT_H
#define __POSIX_PORT_H
#include "typesdef.h"

#include "osal/semaphore.h"
#include "osal/mutex.h"
#include "osal/irq.h"
#include "osal/task.h"
#include "osal/sleep.h"
#include "osal/timer.h"
#include "csi_kernel.h"





#define LINKSDK_DEBUG()	//rt_kprintf("%s:%d\n",__FUNCTION__,__LINE__)

k_status_t aiot_thread_create(k_task_handle_t      *rt_thread,const char *name,
                             void (*entry)(void *parameter),
                             void       *parameter,
                             uint32_t stack_size,
                             uint8_t  priority);
k_status_t aiot_thread_delete(k_task_handle_t thread);
k_task_handle_t aiot_thread_self(void);
void iot_sleep(int ms);




#endif

