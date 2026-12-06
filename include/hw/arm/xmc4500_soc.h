#ifndef HW_ARM_XMC4500_SOC_H
#define HW_ARM_XMC4500_SOC_H

#include "hw/arm/armv7m.h"
#include "qom/object.h"
#include "hw/core/clock.h"

#define TYPE_XMC4500_SOC "xmc4500_soc"
OBJECT_DECLARE_SIMPLE_TYPE(XMC4500State, XMC4500_SOC)

#define FLASH_BASE_ADDRESS 0x08000000
#define FLASH_SIZE (1024*1024) /*1024Kbytes*/
#define SRAM_BASE_ADDRESS 0x20000000
#define SRAM_SIZE (64*1024) /*64Kbytes*/

struct XMC4500State 
{
    SysBusDevice parent_obj;
    ARMv7MState armv7m;

    MemoryRegion sram;
    MemoryRegion flash;
    MemoryRegion flash_alias;

    Clock *sysclk;
    Clock *refclk;
};

#endif