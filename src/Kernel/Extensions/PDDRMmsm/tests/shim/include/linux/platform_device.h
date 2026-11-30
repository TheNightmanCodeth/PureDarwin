// empty: pd_msm_host.h, force-included, declares what the driver uses from here
int platform_get_irq(struct platform_device *pdev, unsigned int index);
int pd_platform_free_irq_checked(unsigned int irq, void *arg);
void *devm_platform_ioremap_resource(struct platform_device *pdev, unsigned int index);
