#include "qemu/osdep.h"
#include "qapi/error.h"
#include "qemu/module.h"
#include "hw/arm/boot.h"
#include "system/address-spaces.h"
#include "hw/arm/xmc4500_soc.h"
#include "hw/core/qdev-properties.h"
#include "hw/core/qdev-clock.h"
#include "hw/misc/unimp.h"
#include "system/system.h"


static void xmc4500_soc_initfn(Object* obj)
{
    /*Function to init every instance of that object (like a constructor)*/
    XMC4500State* state = XMC4500_SOC(obj);

    object_initialize_child(obj, "armv7m", &state->armv7m, TYPE_ARMV7M);
    state->sysclk = qdev_init_clock_in(DEVICE(s), "sysclk", NULL, NULL, 0);
    state->refclk = qdev_init_clock_in(DEVICE(s), "refclk", NULL, NULL, 0);
}


static void xmc4500_soc_realize(DeviceState* dev_soc, Error** errp)
{
    XMC4500State* state = XMC4500_SOC(dev_soc);
    DeviceState* dev; /*current device part from object*/
    DeviceState* armv7m; /*parent class part from object*/
    MemoryRegion* systemMemory = get_system_memory();

    if (clock_has_source(state->refclk)) 
    {
        error_setg(errp, "refclk clock must not be wired up by the board code");
        return;
    }

    if (!clock_has_source(state->sysclk)) 
    {
        error_setg(errp, "sysclk clock must be wired up by the board code");
        return;
    }

    clock_set_mul_div(state->refclk, 8, 1);
    clock_set_source(state->refclk, state->sysclk);

    /*Init flash region*/
    memory_region_init_rom(&(state->flash), OBJECT(dev_soc), "XMC4500.flash", FLASH_SIZE, &error_fatal);
    memory_region_init_alias(&(state->alias), OBJECT(dev_soc), "XMC4500.flash.alias", FLASH_SIZE, &error_fatal);
    memory_region_add_subregion(systemMemory, FLASH_BASE_ADDRESS, &(state->flash));
    memory_region_add_subregion(systemMemory, 0, &(state->alias));

    /*Init SRAM*/
    memory_region_init_ram(&(state->sram), NULL, "XMC4500.sram", SRAM_SIZE, &error_fatal);
    memory_region_add_subregion(systemMemory, SRAM_BASE_ADDRESS, &(state->sram));

    /*Init ARMv7m*/
    armv7m = DEVICE(&(state->armv7m)); /*bind pointer to current device arm cpu*/
    qdev_prop_set_uint32(armv7m, "num-irq", 61);
    qdev_prop_set_uint8(armv7m, "num-prio-bits", 4);
    qdev_prop_set_string(armv7m, "cpu-type", ARM_CPU_TYPE_NAME("cortex-m4"));
    qdev_prop_set_bit(armv7m, "enable-bitband", true);
    qdev_connect_clock_in(armv7m, "cpuclk", state->sysclk);
    qdev_connect_clock_in(armv7m, "refclk", state->refclk);
    object_property_set_link(OBJECT(&(state->armv7m)), "memory",
                             OBJECT(get_system_memory()), &error_abort);
    if(!sysbus_realize(SYS_BUS_DEVICE(&(state->armv7m)), errp)) 
    {
        return;
    }

    /*create unimplemented devices in the memory as where they sould be*/
    /*Peripherals 0*/
    create_unimplemented_device("PBA0",      0x40000000, 0x400);
    create_unimplemented_device("VADC",      0x40000400, 0x400);
    create_unimplemented_device("DSD",       0x40000800, 0x400);
    create_unimplemented_device("CCU40",     0x40001000, 0x400);
    create_unimplemented_device("CCU41",     0x40001400, 0x400);
    create_unimplemented_device("CCU42",     0x40002800, 0x400);
    create_unimplemented_device("CCU80",     0x40002C00, 0x400);
    create_unimplemented_device("CCU81",     0x40003000, 0x400);
    create_unimplemented_device("POSIF0",    0x40005400, 0x400);
    create_unimplemented_device("POSIF1",    0x40005800, 0x400);
    create_unimplemented_device("USIC0",     0x40006C00, 0x400);
    create_unimplemented_device("ERU1",      0x40007000, 0x400);
    /*Peripherals 1*/
    create_unimplemented_device("PBA1",      0x40007400, 0x400);
    create_unimplemented_device("CCU43",     0x40007800, 0x400);
    create_unimplemented_device("LEDTS0",    0x40010000, 0x400);
    create_unimplemented_device("CAN",       0x40010400, 0x400);
    create_unimplemented_device("DAC",       0x40010800, 0x400);
    create_unimplemented_device("SDMMC",     0x40010C00, 0x400);
    create_unimplemented_device("USIC1",     0x40011000, 0x400);
    create_unimplemented_device("USIC2",     0x40011400, 0x400);
    create_unimplemented_device("PORTS",     0x40011800, 0x400);
    /*Peripherals 2*/
    create_unimplemented_device("PBA2",      0x40012400, 0x400);
    create_unimplemented_device("SCU&RTC",   0x40012C00, 0x400);
    create_unimplemented_device("WDR",       0x40014000, 0x400);
    create_unimplemented_device("ETH",       0x40014400, 0x400);
    create_unimplemented_device("DMA0",      0x40014800, 0x400);
    create_unimplemented_device("DMA1",      0x40020000, 0x400);
    create_unimplemented_device("FCE",       0x40021000, 0x400);
    create_unimplemented_device("USB",       0x40022000, 0x400);
    /*Peripherals 3*/
    create_unimplemented_device("PMU0reg",   0x40023000, 0x400);
    create_unimplemented_device("PMU0pref",  0x40023000, 0x400);
    create_unimplemented_device("EBUreg",    0x40023000, 0x400);
    /*External SRAM*/
    create_unimplemented_device("EBUCS0m",   0x40023000, 0x400);
    create_unimplemented_device("EBUCS1m",   0x40023000, 0x400);
    create_unimplemented_device("EBUCS2m",   0x40023000, 0x400);
    create_unimplemented_device("EBUCS3m",   0x40023000, 0x400);
    /*External device*/
    create_unimplemented_device("EBUCS0d",   0x40023000, 0x400);
    create_unimplemented_device("EBUCS1d",   0x40023000, 0x400);
    create_unimplemented_device("EBUCS2d",   0x40023000, 0x400);
    create_unimplemented_device("EBUCS3d",   0x40023000, 0x400);
    /*Private peripheral Bus*/
    create_unimplemented_device("ITM",       0x40023000, 0x400);
    create_unimplemented_device("DWT",       0x40023000, 0x400);
    create_unimplemented_device("FPB",       0x40023000, 0x400);
    create_unimplemented_device("SCS",       0x40023000, 0x400);
    create_unimplemented_device("SysTick",   0x40023000, 0x400);
    create_unimplemented_device("FPU",       0x40023000, 0x400);
    create_unimplemented_device("TPIU",      0x40023000, 0x400);
    create_unimplemented_device("ETM",       0x40023000, 0x400);
    create_unimplemented_device("ROMtbl",    0x40023000, 0x400);
}


static void xmc4500_soc_class_init(ObjectClass* klass, const void* data)
{
    /*Function that will initialise the entire class QOM but not
    the entire soc*/
    DeviceClass* dc = DEVICE_CLASS(klass);
    dc->realize = xmc4500_soc_realize; /*register the fuction to realize an isntance*/
}


/*init the struct object with initfn for instance and class*/
static const TypeInfo xmc4500_soc_info = {
    .name = TYPE_XMC_4500_SOC,
    .parent = TYPE_SYS_BUS_DEVICE, /*class SysbusDevice*/
    .instance_size = sizeof(XMC4500State),
    .instance_init = xmc4500_soc_initfn,
    .class_init = xmc4500_soc_class_init
};

static void xmc4500_soc_types(void)
{
    type_register_static(&xmc4500_soc_info);
}

type_init(xmc4500_soc_types); /*register de call back function for init*/



