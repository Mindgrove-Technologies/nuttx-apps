/****************************************************************************
 * examples/mypwm/mypwm_main.c
 *
 * PWM example application for NuttX
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <nuttx/timers/pwm.h>

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define PWM_DEVICE_PATH   "/dev/pwm3"
#define PWM_FREQUENCY     1000    /* 1 kHz */
#define PWM_DUTY_CYCLE    32768   /* 50% duty cycle (0xffff * 0.5) */
#define PWM_DURATION      1     /* seconds */

/****************************************************************************
 * Main Function
 ****************************************************************************/

int main(int argc, FAR char *argv[])
{
    int fd;
    int ret;
    struct pwm_info_s pwm_info;

    printf("mypwm: starting PWM example\n");

    /*------------------------------------------------------------------------
     * Open the PWM device
     *----------------------------------------------------------------------*/

    fd = open(PWM_DEVICE_PATH, O_RDONLY);
    if (fd < 0)
    {
        printf("mypwm: ERROR - failed to open %s: %d\n",
               PWM_DEVICE_PATH, errno);
        return EXIT_FAILURE;
    }

    printf("mypwm: opened %s successfully\n", PWM_DEVICE_PATH);

    /*------------------------------------------------------------------------
     * Configure PWM parameters
     *----------------------------------------------------------------------*/

    memset(&pwm_info, 0, sizeof(pwm_info));

    pwm_info.frequency = PWM_FREQUENCY;

#ifdef CONFIG_PWM_MULTICHAN
    /* Multi-channel PWM configuration */
    pwm_info.channels[0].channel = 1;
    pwm_info.channels[0].duty    = PWM_DUTY_CYCLE;
#else
    /* Single channel PWM configuration */
    pwm_info.duty = PWM_DUTY_CYCLE;
#endif

    printf("mypwm: frequency = %u Hz\n",  pwm_info.frequency);
    printf("mypwm: duty      = %u\n",     PWM_DUTY_CYCLE);
    printf("mypwm: duration  = %d sec\n", PWM_DURATION);

    /*------------------------------------------------------------------------
     * Set PWM configuration via ioctl
     *----------------------------------------------------------------------*/

    ret = ioctl(fd, PWMIOC_SETCHARACTERISTICS,
                (unsigned long)((uintptr_t)&pwm_info));
    if (ret < 0)
    {
        printf("mypwm: ERROR - PWMIOC_SETCHARACTERISTICS failed: %d\n",
               errno);
        close(fd);
        return EXIT_FAILURE;
    }

    /*------------------------------------------------------------------------
     * Start PWM output
     *----------------------------------------------------------------------*/

    ret = ioctl(fd, PWMIOC_START, 0);
    if (ret < 0)
    {
        printf("mypwm: ERROR - PWMIOC_START failed: %d\n", errno);
        close(fd);
        return EXIT_FAILURE;
    }

    printf("mypwm: PWM started successfully\n");

    /*------------------------------------------------------------------------
     * Run for PWM_DURATION seconds
     *----------------------------------------------------------------------*/

    sleep(PWM_DURATION);

    /*------------------------------------------------------------------------
     * Stop PWM output
     *----------------------------------------------------------------------*/

    ret = ioctl(fd, PWMIOC_STOP, 0);
    if (ret < 0)
    {
        printf("mypwm: ERROR - PWMIOC_STOP failed: %d\n", errno);
        close(fd);
        return EXIT_FAILURE;
    }

    printf("mypwm: PWM stopped\n");

    /*------------------------------------------------------------------------
     * Close device and exit
     *----------------------------------------------------------------------*/

    close(fd);
    printf("mypwm: done\n");

    return EXIT_SUCCESS;
}
