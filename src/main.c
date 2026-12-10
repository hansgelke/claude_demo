/*
 * claude_demo - main.c
 *
 * Raspberry Pi Pico 2 (RP2350) on Zephyr RTOS.
 *
 * Task overview
 * -------------
 *   blinking_led   toggles the user LED (GPIO25, devicetree alias "led0")
 *                  every 1 s.
 *
 * Every task is a Zephyr thread created statically with K_THREAD_DEFINE,
 * so it starts automatically after boot. main() only reports start-up
 * and then returns; the tasks keep running.
 *
 * Later the tasks move to their own files (e.g. src/tasks/blinking_led.c);
 * main.c then just stays the entry point.
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(claude_demo, LOG_LEVEL_INF);

/* ------------------------------------------------------------------------ */
/* Task: blinking_led                                                       */
/* ------------------------------------------------------------------------ */

#define BLINKING_LED_STACK_SIZE 1024
#define BLINKING_LED_PRIORITY   7       /* preemptible, low priority */
#define BLINKING_LED_PERIOD_MS  1000    /* LED toggles every 1 s */

/* User LED from the board devicetree (Pico 2: GPIO25) */
#define LED0_NODE DT_ALIAS(led0)
#if !DT_NODE_HAS_STATUS_OKAY(LED0_NODE)
#error "Board has no 'led0' devicetree alias"
#endif

static const struct gpio_dt_spec user_led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

static void blinking_led(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	if (!gpio_is_ready_dt(&user_led)) {
		LOG_ERR("LED GPIO device not ready");
		return;
	}

	if (gpio_pin_configure_dt(&user_led, GPIO_OUTPUT_INACTIVE) < 0) {
		LOG_ERR("Cannot configure LED pin");
		return;
	}

	LOG_INF("blinking_led task started (period %d ms)", BLINKING_LED_PERIOD_MS);

	bool led_on = false;

	while (true) {
		gpio_pin_toggle_dt(&user_led);
		led_on = !led_on;
		LOG_INF("%s", led_on ? "led_on" : "led_off");
		k_msleep(BLINKING_LED_PERIOD_MS);
	}
}

K_THREAD_DEFINE(blinking_led_tid, BLINKING_LED_STACK_SIZE,
		blinking_led, NULL, NULL, NULL,
		BLINKING_LED_PRIORITY, 0, 0);

/* ------------------------------------------------------------------------ */
/* main                                                                     */
/* ------------------------------------------------------------------------ */

int main(void)
{
	k_thread_name_set(blinking_led_tid, "blinking_led");

	printk("\n*** claude_demo on %s ***\n", CONFIG_BOARD_TARGET);
	LOG_INF("Tasks started: blinking_led");

	return 0;
}
