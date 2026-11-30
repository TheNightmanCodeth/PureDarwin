// empty: pd_msm_host.h, force-included, declares what the driver uses from here
int devm_clk_bulk_get_all(struct device *dev, struct clk_bulk_data **clks);
int clk_bulk_prepare_enable(int count, const struct clk_bulk_data *clks);
