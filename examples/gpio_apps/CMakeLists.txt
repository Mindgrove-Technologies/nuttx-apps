# GPIO WRITE
if(CONFIG_EXAMPLES_GPIO_WRITE)
  nuttx_add_application(
    NAME gpio_write
    PRIORITY 100
    STACKSIZE 2048
    MODULE ${CONFIG_EXAMPLES_GPIO_WRITE}
    SRCS gpio_apps.c
  )
endif()

# GPIO READ
if(CONFIG_EXAMPLES_GPIO_READ)
  nuttx_add_application(
    NAME gpio_read
    PRIORITY 100
    STACKSIZE 2048
    MODULE ${CONFIG_EXAMPLES_GPIO_READ}
    SRCS gpio_apps.c
  )
endif()

# GPIO TOGGLE
if(CONFIG_EXAMPLES_GPIO_TOGGLE)
  nuttx_add_application(
    NAME gpio_toggle
    PRIORITY 100
    STACKSIZE 2048
    MODULE ${CONFIG_EXAMPLES_GPIO_TOGGLE}
    SRCS gpio_apps.c
  )
endif()

# GPIO INTERRUPT
if(CONFIG_EXAMPLES_GPIO_INTERRUPT)
  nuttx_add_application(
    NAME gpio_interrupt
    PRIORITY 100
    STACKSIZE 2048
    MODULE ${CONFIG_EXAMPLES_GPIO_INTERRUPT}
    SRCS gpio_apps.c
  )
endif()