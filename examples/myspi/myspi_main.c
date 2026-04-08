#include <nuttx/config.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdint.h>

#include <nuttx/spi/spi.h>
#include <nuttx/spi/spi_transfer.h> 
#include "nuttx/spi/spi_transfer.h"


#define CONFIG_SPI_CS_CONTROL 1
int main(int argc, char *argv[])
{
  // int fd;
  // uint8_t tx_val[4] = {0xde,0xad,0xbe,0xaf};
  uint8_t tx_val[192] = {
    0x4F, 0x12, 0x8B, 0xFA, 0x33, 0x6C, 0xA5, 0xD4,
    0x1F, 0x80, 0xC7, 0x55, 0x09, 0x9E, 0x2B, 0x7A,
    0xC1, 0x5D, 0x0E, 0x77, 0x90, 0x29, 0xEF, 0xB2,
    0x44, 0x66, 0x3E, 0xBD, 0x11, 0xD0, 0x8F, 0xFE,
    0x4F, 0x12, 0x8B, 0xFA, 0x33, 0x6C, 0xA5, 0xD4,
    0x1F, 0x80, 0xC7, 0x55, 0x09, 0x9E, 0x2B, 0x7A,
    0xC1, 0x5D, 0x0E, 0x77, 0x90, 0x29, 0xEF, 0xB2,
    0x44, 0x66, 0x3E, 0xBD, 0x11, 0xD0, 0x8F, 0xFE,
    0x4F, 0x12, 0x8B, 0xFA, 0x33, 0x6C, 0xA5, 0xD4,
    0x1F, 0x80, 0xC7, 0x55, 0x09, 0x9E, 0x2B, 0x7A,
    0xC1, 0x5D, 0x0E, 0x77, 0x90, 0x29, 0xEF, 0xB2,
    0x44, 0x66, 0x3E, 0xBD, 0x11, 0xD0, 0x8F, 0xFE,
    0x4F, 0x12, 0x8B, 0xFA, 0x33, 0x6C, 0xA5, 0xD4,
    0x1F, 0x80, 0xC7, 0x55, 0x09, 0x9E, 0x2B, 0x7A,
    0xC1, 0x5D, 0x0E, 0x77, 0x90, 0x29, 0xEF, 0xB2,
    0x44, 0x66, 0x3E, 0xBD, 0x11, 0xD0, 0x8F, 0xFE,
    0x4F, 0x12, 0x8B, 0xFA, 0x33, 0x6C, 0xA5, 0xD4,
    0x1F, 0x80, 0xC7, 0x55, 0x09, 0x9E, 0x2B, 0x7A,
    0xC1, 0x5D, 0x0E, 0x77, 0x90, 0x29, 0xEF, 0xB2,
    0x44, 0x66, 0x3E, 0xBD, 0x11, 0xD0, 0x8F, 0xFE,
    0x4F, 0x12, 0x8B, 0xFA, 0x33, 0x6C, 0xA5, 0xD4,
    0x1F, 0x80, 0xC7, 0x55, 0x09, 0x9E, 0x2B, 0x7A,
    0xC1, 0x5D, 0x0E, 0x77, 0x90, 0x29, 0xEF, 0xB2,
    0x44, 0x66, 0x3E, 0xBD, 0x11, 0xD0, 0x8F, 0xFE
};

// uint16_t mg_test_data[200] =
// {
//   0xA3F1, 0x1C9B, 0x7E42, 0x9D10, 0x55AA,
//   0x0F3C, 0xC812, 0x6B7E, 0x3421, 0x8E90,
//   0x12AF, 0xF03D, 0x4C8B, 0x91E2, 0x7A10,
//   0xD345, 0x2F9A, 0xAE01, 0x5C77, 0x8899,
//   0x1034, 0xE1F0, 0x67C2, 0xBADA, 0x3E9F,
//   0x44D2, 0x9A3B, 0xF1E2, 0x8C10, 0x6E55,
//   0x7F01, 0x20A9, 0xDDEE, 0xA0B1, 0x1E2D,
//   0x3344, 0x5566, 0x7788, 0x99AA, 0xBBCC,
//   0xCCDD, 0xEEFF, 0x1357, 0x2468, 0xACE1,
//   0xFACE, 0xDEAD, 0xBEEF, 0xCAFE, 0xBABE,
//   0x0A1B, 0x1B2C, 0x2C3D, 0x3D4E, 0x4E5F,
//   0x5F60, 0x6071, 0x7182, 0x8293, 0x93A4,
//   0xA4B5, 0xB5C6, 0xC6D7, 0xD7E8, 0xE8F9,
//   0xF90A, 0xABCD, 0xDCBA, 0x135A, 0x246B,
//   0x357C, 0x468D, 0x579E, 0x68AF, 0x79B0,
//   0x8AC1, 0x9BD2, 0xACE3, 0xBDF4, 0xCEF5,
//   0xD006, 0xE117, 0xF228, 0x0349, 0x145A,
//   0x256B, 0x367C, 0x478D, 0x589E, 0x69AF,
//   0xA3F1, 0x1C9B, 0x7E42, 0x9D10, 0x55AA,
//   0x0F3C, 0xC812, 0x6B7E, 0x3421, 0x8E90,
//   0x12AF, 0xF03D, 0x4C8B, 0x91E2, 0x7A10,
//   0xD345, 0x2F9A, 0xAE01, 0x5C77, 0x8899,
//   0x1034, 0xE1F0, 0x67C2, 0xBADA, 0x3E9F,
//   0x44D2, 0x9A3B, 0xF1E2, 0x8C10, 0x6E55,
//   0x7F01, 0x20A9, 0xDDEE, 0xA0B1, 0x1E2D,
//   0x3344, 0x5566, 0x7788, 0x99AA, 0xBBCC,
//   0xCCDD, 0xEEFF, 0x1357, 0x2468, 0xACE1,
//   0xFACE, 0xDEAD, 0xBEEF, 0xCAFE, 0xBABE,
//   0x0A1B, 0x1B2C, 0x2C3D, 0x3D4E, 0x4E5F,
//   0x5F60, 0x6071, 0x7182, 0x8293, 0x93A4,
//   0xA4B5, 0xB5C6, 0xC6D7, 0xD7E8, 0xE8F9,
//   0xF90A, 0xABCD, 0xDCBA, 0x135A, 0x246B,
//   0x357C, 0x468D, 0x579E, 0x68AF, 0x79B0,
//   0x8AC1, 0x9BD2, 0xACE3, 0xBDF4, 0xCEF5,
//   0xD006, 0xE117, 0xF228, 0x0349, 0x145A,
//   0x256B, 0x367C, 0x478D, 0x589E, 0x69AF,
//   0x0F3C, 0xC812, 0x6B7E, 0x3421, 0x8E90,
//   0x12AF, 0xF03D, 0x4C8B, 0x91E2, 0x7A10,
//   0xD345, 0x2F9A, 0xAE01, 0x5C77, 0x8899,
//   0x1034, 0xE1F0, 0x67C2, 0xBADA, 0x3E9F
 
  

// };

// uint32_t data32[100]={1977243006, 2439418024, 457098375, 1681456897, 715812217, 1411781809, 4102512311, 699694635, 3486412500, 1816652778, 2888868879, 3903996802, 3334049769, 911072786, 2892822237, 2897118985, 2233544629, 3844675212, 90265718, 2417738601, 588606919, 4127131040, 4132857308, 973244455, 1686711260, 275228203, 3354762851, 3725298663, 530506027, 3144735544, 906667352, 2835490199, 3553462742, 1164638263, 1228092886, 2681577496, 1402009252, 140846824, 1305854471, 4030328144, 1559699668, 2959484266, 437361805, 3722961944, 4112834978, 3263461714, 4202800164, 1567875342, 3501441375, 895313497, 1340501351, 3841907947, 3110781480, 3369838832, 3887994127, 1471275954, 2578779772, 2005452291, 4240532958, 454718864, 2324507850, 1562843344, 1051094495, 461935653, 3111482930, 1866628916, 1470460520, 2546765601, 3733458563, 1291813968, 2666735530, 1146463526, 1313823031, 3678088033, 3862297341, 2611178380, 1179272492, 369950269, 129466442, 23129494, 1612951933, 3294676303, 882019494, 233514519, 419757960, 2259981725, 237359782, 3227877540, 1787343050, 244830810, 146531690, 2130974887, 2469025000, 1890486954, 2263122716, 3637342179, 1784806937, 966382700, 22817203, 2274502799};
  uint8_t rx_val[10];

//   // 1. Notice the name: spi_trans_s (NOT spi_transfer_s)
//   struct spi_trans_s trans[2]; 
//   struct spi_sequence_s seq;

//   fd = open("/dev/spislv0", O_RDWR);
//   if (fd < 0) {
//     perror("ERROR: Failed to open /dev/spi0");
//     return -1;
//   }
  
//   printf("after");
//    trans[0].hwfeat   = HWFEAT_FORCE_CS_ACTIVE_AFTER_TRANSFER; 
//   // 2. Initialize the single transaction
//   trans[0].deselect = true;      // Drop CS after this byte
//   trans[0].delay    = 0;
//   trans[0].nwords   = 10;         // In your header, this is 'nwords', not 'length'
//   trans[0].txbuffer =tx_val;
//   trans[0].rxbuffer = NULL;

//   trans[1].hwfeat   = !HWFEAT_FORCE_CS_ACTIVE_AFTER_TRANSFER; 
//   // 1. Initialize the single transaction
//   trans[1].deselect = true;      // Drop CS after this byte
//   trans[1].delay    = 0;
//   trans[1].nwords   = 10;         // In your header, this is 'nwords', not 'length'
//   trans[1].txbuffer =tx_val+10;
//   trans[1].rxbuffer = NULL;
//   // 3. Initialize the sequence
//   seq.dev       = 0;          // CS0
//   seq.mode      = SPIDEV_MODE0;
//   seq.nbits     = 8;
//   seq.frequency = 2000000;    // 1MHz
//   seq.ntrans    = 2;
//   seq.trans     = trans;

//   // printf("Loopback: Sending 0x%02X...\n", tx_val);
  
//   // 4. Perform the IOCTL
//   int ret = ioctl(fd, SPIIOC_TRANSFER, (unsigned long)((uintptr_t)&seq));
// printf ("after ioct\n\r");
// for (int i=0;i<10;i++){
 
//      printf("0x%x,",rx_val[i]);
  
// }
//   // if (ret < 0) {
//   //   perror("ERROR: SPIIOC_TRANSFER failed");
//   // } else {
//   //   printf("Loopback: Received 0x%02X\n", rx_val);
//   //   if (tx_val == rx_val) {
//   //     printf("SUCCESS: Loopback match!\n");
//   //   } else {
//   //     printf("FAILURE: Mismatch. Check your MOSI-MISO jumper.\n");
//   //   }
//   // }

//   close(fd);
//   return 0;
// }

int fd;
  uint8_t tx_buf[8] = {0xAA, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77};

  printf("SPI SLAVE: Starting...\n");

  /* Open SPI slave device */
  fd = open("/dev/spislv0", O_WRONLY);
  if (fd < 0)
    {
      perror("open");
      return -1;
    }

  printf("SPI SLAVE: TX buffer queued, waiting for master clocks...\n");

  /* Queue TX data */
  write(fd, tx_buf, sizeof(tx_buf));

  /* Do NOT read */
  /* Do NOT exit immediately */
  while (1)
    {
      sleep(1);
    }

  close(fd);
  return 0;
}

// #include <nuttx/spi/spi.h>
// #include <fcntl.h>
// #include <sys/ioctl.h>
// #include <stdio.h>

// #define VERSION_REG 0x37 // Example register address

// int main(int argc, char *argv[])
// {
//   int fd;
//   uint8_t tx_cmd = ((VERSION_REG << 1) & 0x7E) | 0x80;
//   uint8_t rx_data = 0;

//   // We use 2 transactions in 1 sequence to keep CS active
//   struct spi_trans_s trans[2];
//   struct spi_sequence_s seq;

//   fd = open("/dev/spi0", O_RDWR);
//   if (fd < 0) {
//     perror("ERROR: Failed to open /dev/spi0");
//     return -1;
//   }

//   /* 1. First Transaction: Send Read Command */
//   trans[0].deselect = false;   // IMPORTANT: Keep CS LOW for the response
//   trans[0].delay    = 0;
//   trans[0].nwords   = 1;
//   trans[0].txbuffer = &tx_cmd;
//   trans[0].rxbuffer = NULL;

//   /* 2. Second Transaction: Receive Register Value */
//   trans[1].deselect = true;    // Drop CS after this byte
//   trans[1].delay    = 0;
//   trans[1].nwords   = 1;
//   trans[1].txbuffer = NULL;    // Driver sends dummy bits to provide clock
//   trans[1].rxbuffer = &rx_data;

//   /* 3. Setup the Sequence */
//   seq.dev       = 0;           // CS line 0
//   seq.mode      = SPIDEV_MODE0;
//   seq.nbits     = 8;
//   seq.frequency = 1000000;     // 5MHz from your test
//   seq.ntrans    = 2;
//   seq.trans     = trans;

//   /* 4. Perform the exchange */
//   int ret = ioctl(fd, SPIIOC_TRANSFER, (unsigned long)((uintptr_t)&seq));

//   if (ret < 0) {
//     perror("SPI Transfer Failed");
//   } else {
//     printf("RFID Command Sent: 0x%02X\n", tx_cmd);
//     printf("RFID Version Received: 0x%02X\n", rx_data);
    
//     if (rx_data == 0xB2) {
//       printf("Success: RFID Module detected!\n");
//     } else {
//       printf("Error: Expected 0xB2, got 0x%02X\n", rx_data);
//     }
//   }

//   close(fd);
//   return 0;
// }