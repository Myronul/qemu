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



