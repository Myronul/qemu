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


static void xmc4500_soc_init(MachineState* machine)
{
    xmc4500State* s = XMC4500_SOC(machine);
    deviceState* nvic;
    Clock* sysClk;
    Clock* refClk;

    object_initialize_child(OBJECT(s), "mcu", &s->mcu, TYPE_ARMV7M);
}