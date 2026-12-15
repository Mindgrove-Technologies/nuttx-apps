#include <nuttx/config.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <nuttx/ioexpander/gpio.h>
#include <sched.h>

#define GPIO_TASK_STACKSIZE  8192
#define GPIO_TASK_PRIORITY   100

/* ------------------------------------------------------------------ */
/* GPIO WRITE                                                          */
/* ------------------------------------------------------------------ */
int gpio_write_test(void)
{
    char devpath[20];
    sprintf(devpath, "/dev/gpio0");

    int fd = open(devpath, O_RDWR);
    if (fd < 0)
    {
        printf("Failed to open %s errno=%d\n", devpath, errno);
        return -1;
    }

    if (ioctl(fd, GPIOC_SETPINTYPE, GPIO_OUTPUT_PIN) < 0)
    {
        printf("Failed to set pintype errno=%d\n", errno);
        close(fd);
        return -1;
    }

    printf("GPIO write test started on %s\n", devpath);

    while (1)
    {
        if (ioctl(fd, GPIOC_WRITE, 1) < 0)
            printf("Write HIGH failed errno=%d\n", errno);

        usleep(500000); /* 500ms */

        if (ioctl(fd, GPIOC_WRITE, 0) < 0)
            printf("Write LOW failed errno=%d\n", errno);

        usleep(500000); /* 500ms */
    }

    close(fd);
    return 0;
}

/* ------------------------------------------------------------------ */
/* GPIO READ                                                           */
/* ------------------------------------------------------------------ */
int gpio_read(const char *devpath)
{
    int fd;
    bool value;

    fd = open(devpath, O_RDONLY);
    if (fd < 0)
    {
        printf("Failed to open %s errno=%d\n", devpath, errno);
        return -1;
    }

    if (ioctl(fd, GPIOC_SETPINTYPE, GPIO_INPUT_PIN) < 0)
    {
        printf("Failed to set INPUT mode errno=%d\n", errno);
        close(fd);
        return -1;
    }

    printf("GPIO read started on %s\n", devpath);

    while (1)
    {
        if (ioctl(fd, GPIOC_READ, &value) < 0)
            printf("GPIO read failed errno=%d\n", errno);
        else
            printf("GPIO value = %d\n", value);

        usleep(200000); /* 200ms — avoid flooding the console */
    }

    close(fd);
    return 0;
}

/* ------------------------------------------------------------------ */
/* GPIO INTERRUPT                                                      */
/* ------------------------------------------------------------------ */
static volatile int g_irq_count = 0;

static void gpio_signal_handler(int signo, siginfo_t *info, void *context)
{
    g_irq_count++;
}

typedef enum
{
    GPIO_EDGE_FALLING,
    GPIO_EDGE_RISING
} gpio_edge_t;

int gpio_interrupt(const char *devpath, gpio_edge_t edge)
{
    int fd;
    int last_count = 0;
    struct sigaction sa;
    struct sigevent sev;
    enum gpio_pintype_e pintype;

    pintype = (edge == GPIO_EDGE_RISING)
              ? GPIO_INTERRUPT_RISING_PIN
              : GPIO_INTERRUPT_FALLING_PIN;

    fd = open(devpath, O_RDONLY);
    if (fd < 0)
    {
        printf("Failed to open %s errno=%d\n", devpath, errno);
        return -1;
    }

    sa.sa_sigaction = gpio_signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_SIGINFO;
    if (sigaction(SIGUSR1, &sa, NULL) < 0)
    {
        printf("Failed to register signal handler errno=%d\n", errno);
        close(fd);
        return -1;
    }

    if (ioctl(fd, GPIOC_SETPINTYPE, (unsigned long)pintype) < 0)
    {
        printf("Failed to set pintype errno=%d\n", errno);
        close(fd);
        return -1;
    }

    sev.sigev_notify          = SIGEV_SIGNAL;
    sev.sigev_signo           = SIGUSR1;
    sev.sigev_value.sival_ptr = NULL;
    if (ioctl(fd, GPIOC_REGISTER, (unsigned long)&sev) < 0)
    {
        printf("Failed to register signal errno=%d\n", errno);
        close(fd);
        return -1;
    }

    printf("GPIO %s edge interrupt started on %s\n",
           (edge == GPIO_EDGE_RISING) ? "rising" : "falling",
           devpath);

    while (1)
    {
        pause();

        if (g_irq_count != last_count)
        {
            printf("%s edge IRQ count: %d\n",
                   (edge == GPIO_EDGE_RISING) ? "Rising" : "Falling",
                   g_irq_count);
            last_count = g_irq_count;
        }
    }

    ioctl(fd, GPIOC_UNREGISTER, 0);
    close(fd);
    return 0;
}

/* ------------------------------------------------------------------ */
/* Task wrappers — task_create needs int()(int, char**)               */
/* ------------------------------------------------------------------ */
static int task_gpio_write(int argc, char *argv[])
{
    return gpio_write_test();
}

static int task_gpio_read(int argc, char *argv[])
{
    return gpio_read("/dev/gpio2");
}

static int task_gpio_interrupt_falling(int argc, char *argv[])
{
    return gpio_interrupt("/dev/gpio1", GPIO_EDGE_FALLING);
}

static int task_gpio_interrupt_rising(int argc, char *argv[])
{
    return gpio_interrupt("/dev/gpio1", GPIO_EDGE_RISING);
}

/* ------------------------------------------------------------------ */
/* Main                                                                */
/* ------------------------------------------------------------------ */
int gpio_apps_main(void)
{
    printf("Starting GPIO tests\n");

    /* Uncomment the tests you want to run simultaneously */

    task_create("gpio_write",
                GPIO_TASK_PRIORITY,
                GPIO_TASK_STACKSIZE,
                task_gpio_write,
                NULL);

    task_create("gpio_read",
                GPIO_TASK_PRIORITY,
                GPIO_TASK_STACKSIZE,
                task_gpio_read,
                NULL);

    task_create("gpio_falling",
                GPIO_TASK_PRIORITY,
                GPIO_TASK_STACKSIZE,
                task_gpio_interrupt_falling,
                NULL);

    /* NOTE: rising and falling on the same pin at the same time
     * won't work — only one pintype can be active per fd.
     * Open a different pin for rising, or alternate them.      */

    /* task_create("gpio_rising",
                GPIO_TASK_PRIORITY,
                GPIO_TASK_STACKSIZE,
                task_gpio_interrupt_rising,
                NULL); */

    return 0;
}