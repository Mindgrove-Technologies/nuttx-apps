/****************************************************************************
 * examples/mywdt/mywdt_main.c
 ****************************************************************************/

#include <nuttx/config.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <nuttx/timers/watchdog.h>

#define WDT_DEVPATH    "/dev/watchdog0"
#define WDT_TIMEOUT_MS  1
#define WDT_PET_INTERVAL 2

int main(int argc, FAR char *argv[])
{
  int fd;
  int ret;

  printf("Mindgrove WDT Soft Reset Test\n");

  /* Open watchdog device */

  fd = open(WDT_DEVPATH, O_RDONLY);
  if (fd < 0)
    {
      printf("ERROR: Failed to open %s\n", WDT_DEVPATH);
      return EXIT_FAILURE;
    }

  printf("WDT opened: %s\n", WDT_DEVPATH);

  /* Set timeout */

  ret = ioctl(fd, WDIOC_SETTIMEOUT, WDT_TIMEOUT_MS);
  if (ret < 0)
    {
      printf("ERROR: WDIOC_SETTIMEOUT failed\n");
      close(fd);
      return EXIT_FAILURE;
    }

  printf("Timeout set: %d ms\n", WDT_TIMEOUT_MS);

  /* Start watchdog */

  ret = ioctl(fd, WDIOC_START, 0);
  if (ret < 0)
    {
      printf("ERROR: WDIOC_START failed\n");
      close(fd);
      return EXIT_FAILURE;
    }

  printf("WDT started — system will reset in %d ms\n", WDT_TIMEOUT_MS);

  /* DO NOT PET — wait for reset */

  while (1)
    {
      printf("Waiting for WDT reset...\n");
      sleep(1);
    }

  return EXIT_SUCCESS;
}