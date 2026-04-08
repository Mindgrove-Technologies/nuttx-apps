#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <nuttx/i2c/i2c_master.h>


int main(void)
{
  int fd;
  uint8_t reg = 0x00;     /* Seconds register */
  uint8_t seconds;
  uint16_t addr = 0x68;  /* RTC slave address */

  struct i2c_msg_s msgs[2];
  struct i2c_transfer_s transfer;

  /* Open I2C device */
  fd = open("/dev/i2c0", O_RDWR);
  if (fd < 0)
    {
      perror("open");
      return -1;
    }

  while (1)
    {
     
      /* -------- Write register address -------- */
      msgs[0].frequency = 100000;
      msgs[0].addr      = addr;
      msgs[0].flags     = 0;          /* WRITE */
      msgs[0].buffer    = &reg;
      msgs[0].length    = 1;

      /* -------- Read seconds -------- */
      msgs[1].frequency = 100000;
      msgs[1].addr      = addr;
      msgs[1].flags     = I2C_M_READ; /* READ */
      msgs[1].buffer    = &seconds;
      msgs[1].length    = 1;

      transfer.msgv = msgs;
      transfer.msgc = 2;

      if (ioctl(fd, I2CIOC_TRANSFER, &transfer) < 0)
        {
          perror("I2C transfer failed");
        }
      else
        {
          printf("Seconds: %d\n", seconds);
        }

   
    }

  close(fd);
  return 0;
}
