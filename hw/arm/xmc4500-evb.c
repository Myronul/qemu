#include "qemu/osdep.h"
#include "qapi/error.h"
#include "hw/core/boards.h"
#include "hw/core/qdev-clock.h"
#include "hw/arm/boot.h"
#include "hw/arm/machines-qom.h"
#include "hw/arm/xmc4500_soc.h"

#define SYSCLK_FRQ 120000000ULL /*120MHZ*/

static void xmc4500_evb_init(MachineState *machine)
{
    DeviceState *soc;
    Clock *sysclk = clock_new(OBJECT(machine), "SYSCLK");

    clock_set_hz(sysclk, SYSCLK_FRQ);

    soc = qdev_new(TYPE_XMC4500_SOC);
    object_property_add_child(OBJECT(machine), "soc", OBJECT(soc));
    qdev_connect_clock_in(soc, "sysclk", sysclk);
    sysbus_realize_and_unref(SYS_BUS_DEVICE(soc), &error_fatal);

    armv7m_load_kernel(XMC4500_SOC(soc)->armv7m.cpu,
                       machine->kernel_filename, 0, FLASH_SIZE);
}

static void xmc4500_evb_machine_init(MachineClass *mc)
{
    static const char * const valid_cpu_types[] = {
        ARM_CPU_TYPE_NAME("cortex-m4"),
        NULL
    };

    mc->desc = "Infineon XMC4500 EVB (Cortex-M4)";
    mc->init = xmc4500_evb_init;
    mc->valid_cpu_types = valid_cpu_types;
}

DEFINE_MACHINE_ARM("xmc4500-evb", xmc4500_evb_machine_init)
