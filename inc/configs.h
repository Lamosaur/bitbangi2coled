#ifndef CONFIGS_H
#define CONFIGS_H

#define PLATFORM_NANO120SERIES  (0)
#define PLATFORM_M262ZIAAE      (1)
#define PLATFORM_M482ZIDAE      (3)

#define PLATFORM PLATFORM_NANO120SERIES


#if PLATFORM == PLATFORM_NANO120SERIES
    #include "Nano100Series.h"
#elif PLATFORM == PLATFORM_M262ZIAAE
    #include "M261.h"
#elif PLATFORM == PLATFORM_M482ZIDAE
    #include "M480.h"
    #include "NuMicro.h"
#endif

#if PLATFORM == PLATFORM_M482ZIDAE
#define SCL_pin_no 1
#define SDA_pin_no 2
#define SCL_port PA
#define SDA_port PA
#define SCL_pin PA1
#define SDA_pin PA0

#elif  PLATFORM == PLATFORM_NANO120SERIES
#define SCL_pin_no BIT5
#define SDA_pin_no BIT4
#define SCL_port PA
#define SDA_port PA
#define SCL_pin PA5
#define SDA_pin PA4
#endif

#endif