idf_component_register(
    SRCS "osal_task/osal_task.c"
         "osal_queue/osal_queue.c"
         "osal_mutex/osal_mutex.c"
         "osal_time/osal_time.c"
    INCLUDE_DIRS "osal_task"   # 必须把每个子文件夹都加进来
                 "osal_queue" 
                 "osal_mutex" 
                 "osal_time"
)