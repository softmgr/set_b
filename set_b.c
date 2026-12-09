#include <dlfcn.h>
#include <stdio.h>

struct boot_control_module {
    void *common[19];
    void (*init)(struct boot_control_module *);
    unsigned (*getNumberSlots)(struct boot_control_module *);
    unsigned (*getCurrentSlot)(struct boot_control_module *);
    int (*markBootSuccessful)(struct boot_control_module *);
    int (*setActiveBootSlot)(struct boot_control_module *, unsigned);
};

int main(void) {
    const char *so_path = "/vendor/lib64/hw/bootctrl.sdm845.so";
    void *h = dlopen(so_path, RTLD_NOW);
    if (!h) {
        printf("dlopen failed: %s\n", dlerror());
        return 1;
    }

    struct boot_control_module *m = (struct boot_control_module *)dlsym(h, "HMI");
    if (!m) {
        printf("dlsym(HMI) failed: %s\n", dlerror());
        return 2;
    }

    m->init(m);
    printf("slots=%u, before cur=%u\n", m->getNumberSlots(m), m->getCurrentSlot(m));

    int ret = m->setActiveBootSlot(m, 1);
    printf("setActiveBootSlot(1)=%d, after cur=%u\n", ret, m->getCurrentSlot(m));
    return ret;
}