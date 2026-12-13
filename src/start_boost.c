/* zip_scroll_scaler の代わり。止まった状態から回し始めた最初の1段だけ早く出し、
 * その後は divisor カウントで1段。 */
#define DT_DRV_COMPAT zmk_input_processor_start_boost

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/input/input.h>
#include <drivers/input_processor.h>

#include "start_boost.h"

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct start_boost_config {
    int32_t divisor;
    int32_t start;
    int32_t idle_ms;
};

static int start_boost_handle_event(const struct device *dev, struct input_event *event,
                                    uint32_t param1, uint32_t param2,
                                    struct zmk_input_processor_state *state) {
    const struct start_boost_config *config = dev->config;

    if (event->type != INPUT_EV_REL ||
        (event->code != INPUT_REL_WHEEL && event->code != INPUT_REL_HWHEEL)) {
        return ZMK_INPUT_PROC_CONTINUE;
    }

    int axis = event->code == INPUT_REL_WHEEL ? 1 : 0;
    event->value = start_boost_step(dev->data, axis, event->value, k_uptime_get(),
                                    config->divisor, config->start, config->idle_ms);
    return ZMK_INPUT_PROC_CONTINUE;
}

static const struct zmk_input_processor_driver_api start_boost_api = {
    .handle_event = start_boost_handle_event,
};

#define START_BOOST_INST(n)                                                                        \
    static struct start_boost_state start_boost_state_##n;                                         \
    static const struct start_boost_config start_boost_config_##n = {                              \
        .divisor = DT_INST_PROP(n, divisor),                                                       \
        .start = DT_INST_PROP(n, start_counts),                                                    \
        .idle_ms = DT_INST_PROP(n, idle_ms),                                                       \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, NULL, NULL, &start_boost_state_##n, &start_boost_config_##n,          \
                          POST_KERNEL, CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &start_boost_api);

DT_INST_FOREACH_STATUS_OKAY(START_BOOST_INST)

#endif
