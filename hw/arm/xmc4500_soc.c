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
    create_unimplemented_device("timer[2]",  0x40000000, 0x400);
    create_unimplemented_device("timer[3]",  0x40000400, 0x400);
    create_unimplemented_device("timer[4]",  0x40000800, 0x400);
    create_unimplemented_device("timer[6]",  0x40001000, 0x400);
    create_unimplemented_device("timer[7]",  0x40001400, 0x400);
    create_unimplemented_device("RTC",       0x40002800, 0x400);
    create_unimplemented_device("WWDG",      0x40002C00, 0x400);
    create_unimplemented_device("IWDG",      0x40003000, 0x400);
    create_unimplemented_device("I2C1",      0x40005400, 0x400);
    create_unimplemented_device("I2C2",      0x40005800, 0x400);
    create_unimplemented_device("BKP",       0x40006C00, 0x400);
    create_unimplemented_device("PWR",       0x40007000, 0x400);
    create_unimplemented_device("DAC",       0x40007400, 0x400);
    create_unimplemented_device("CEC",       0x40007800, 0x400);
    create_unimplemented_device("AFIO",      0x40010000, 0x400);
    create_unimplemented_device("EXTI",      0x40010400, 0x400);
    create_unimplemented_device("GPIOA",     0x40010800, 0x400);
    create_unimplemented_device("GPIOB",     0x40010C00, 0x400);
    create_unimplemented_device("GPIOC",     0x40011000, 0x400);
    create_unimplemented_device("GPIOD",     0x40011400, 0x400);
    create_unimplemented_device("GPIOE",     0x40011800, 0x400);
    create_unimplemented_device("ADC1",      0x40012400, 0x400);
    create_unimplemented_device("timer[1]",  0x40012C00, 0x400);
    create_unimplemented_device("timer[15]", 0x40014000, 0x400);
    create_unimplemented_device("timer[16]", 0x40014400, 0x400);
    create_unimplemented_device("timer[17]", 0x40014800, 0x400);
    create_unimplemented_device("DMA",       0x40020000, 0x400);
    create_unimplemented_device("RCC",       0x40021000, 0x400);
    create_unimplemented_device("Flash Int", 0x40022000, 0x400);
    create_unimplemented_device("CRC",       0x40023000, 0x400);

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



