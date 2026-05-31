#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/dfu/mcuboot.h>

#include <zephyr/settings/settings.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/bluetooth/services/bas.h>
#include <zephyr/bluetooth/services/cts.h>
#include <zephyr/bluetooth/services/hrs.h>
#include <zephyr/bluetooth/services/ias.h>

#include "sensor/maxm32664.h"
#include "sensor/bma400.h"

#define THREAD0_STACKSIZE 1024
#define THREAD1_STACKSIZE 1024
#define THREAD0_PRIORITY 5
#define THREAD1_PRIORITY 5

K_THREAD_STACK_DEFINE(thread0_stack, THREAD0_STACKSIZE);
K_THREAD_STACK_DEFINE(thread1_stack, THREAD1_STACKSIZE);
K_QUEUE_DEFINE(queue);

struct k_thread thread0_id;
struct k_thread thread1_id;

void thread0(void *p1, void *p2, void *p3) {}
void thread1(void *p1, void *p2, void *p3) {}

int main(void)
{
    // if a new over the air image is available, it needs to be confirmed.
    if (!boot_is_img_confirmed())
    {
        int ret = boot_write_img_confirmed();
        if (ret == 0)
        {
            printk("MCUboot: new image confirmed.\n");
        }
        else
        {
            printk("MCUboot: failed to confirm new image.\n");
        }
    }

    k_thread_create(&thread0_id, thread0_stack, THREAD0_STACKSIZE, thread0, NULL, NULL, NULL, THREAD0_PRIORITY, 0, K_NO_WAIT);
    k_thread_create(&thread1_id, thread1_stack, THREAD1_STACKSIZE, thread1, NULL, NULL, NULL, THREAD1_PRIORITY, 0, K_NO_WAIT);

    while (true)
    {}

    return 0;
}