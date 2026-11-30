// empty: pd_msm_host.h, force-included, declares what the driver uses from here
int pdos_wait_lock(void);
void pdos_wait_unlock(int state);
int pdos_wait_sleep(const void *event, s64 timeout_us, int interruptible, int *state);
void pdos_wakeup(const void *event, int all);
