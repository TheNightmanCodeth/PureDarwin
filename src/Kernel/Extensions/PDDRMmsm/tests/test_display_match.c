// SPDX-License-Identifier: MPL-2.0 OR BSD-2-Clause OR MIT
#include "test.h"
#include "pd_msm.h"

static struct device_node *mdss;
static struct device_node *of_find_compatible_node(struct device_node *from,
    const char *type, const char *compatible)
{
    return of_device_is_compatible(mdss, compatible) ? mdss : NULL;
}
#define for_each_available_child_of_node(node, child) \
    for (int i = 0; i < (node)->nchildren && ((child) = (node)->children[i]); i++)

#include "../pd_msm_display_dt.c"

static int probe_result;
static int probe(const struct pd_msm_display_device *device, struct device_node *controller,
    uint64_t phys, uint32_t width, uint32_t height, uint32_t pitch)
{
    CHECK(controller == mdss);
    return probe_result;
}
const struct pd_msm_display_device pd_msm_x13s_display = {
    .board_compatible = "lenovo,thinkpad-x13s",
    .controller_compatible = "qcom,sc8280xp-mdss",
    .zap_firmware = "qcom/sc8280xp/LENOVO/21BX/qcdxkmsuc8280.mbn",
    .width = 1920, .height = 1200, .probe = probe,
};

TEST(board_identity_after_import)
{
    struct device_node *root = fake_node("/", "ACPI");
    struct device_node *gpu = fake_node("gpu", "qcom,adreno-690.0");
    struct device_node *zap = fake_node("zap-shader", NULL);
    mdss = fake_node("mdss", "qcom,sc8280xp-mdss");
    fake_node_child(root, mdss);
    fake_node_child(root, gpu);
    fake_node_child(gpu, zap);
    CHECK(!pd_msm_display_match(gpu, 0, 1920, 1200, 7680));
    zap->firmware_name = pd_msm_x13s_display.zap_firmware;
    CHECK(pd_msm_display_match(gpu, 0, 1920, 1200, 7680) == &pd_msm_x13s_display);
    root->compatible = "VMA2MACOSAP";
    CHECK(pd_msm_display_match(gpu, 0, 1920, 1200, 7680) == &pd_msm_x13s_display);
    root->compatible = "vendor,other-board";
    CHECK(!pd_msm_display_match(gpu, 0, 1920, 1200, 7680));
    root->compatible = pd_msm_x13s_display.board_compatible;
    zap->firmware_name = NULL;
    CHECK(pd_msm_display_match(gpu, 0, 1920, 1200, 7680) == &pd_msm_x13s_display);
    probe_result = -ENODEV;
    CHECK(!pd_msm_display_match(gpu, 0, 1920, 1200, 7680));
}

TEST_MAIN("display_match", T(board_identity_after_import))
