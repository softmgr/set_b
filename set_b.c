#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>

typedef struct hw_module_t {
    uint32_t tag;
    uint16_t module_api_version;
    uint16_t hal_api_version;
    const char *id;
    const char *name;
    const char *author;
    void *methods;
    void *dso;
    uint64_t reserved[25];
} hw_module_t;

typedef struct boot_control_module {
    hw_module_t common;
    void (*init)(struct boot_control_module *);
    unsigned (*getNumberSlots)(struct boot_control_module *);
    unsigned (*getCurrentSlot)(struct boot_control_module *);
    int (*markBootSuccessful)(struct boot_control_module *);
    int (*setActiveBootSlot)(struct boot_control_module *, unsigned);
} boot_control_module_t;

int main(void) {
    const char *so_path = "/vendor/lib64/hw/bootctrl.sdm845.so";
    void *h = dlopen(so_path, RTLD_NOW);
    if (!h) {
        printf("dlopen failed: %s\n", dlerror());
        return 1;
    }

    boot_control_module_t *m = (boot_control_module_t *)dlsym(h, "HMI");
    if (!m) {
        printf("dlsym(HMI) failed: %s\n", dlerror());
        return 2;
    }

    printf("id=%s, name=%s, init=%p, setActive=%p\n",
           m->common.id ? m->common.id : "null",
           m->common.name ? m->common.name : "null",
           (void *)m->init, (void *)m->setActiveBootSlot);
    fflush(stdout);

    if (m->init) {
        m->init(m);
    }
    printf("slots=%u, before cur=%u\n", m->getNumberSlots(m), m->getCurrentSlot(m));

    int ret = m->setActiveBootSlot(m, 1);
    printf("setActiveBootSlot(1)=%d, after cur=%u\n", ret, m->getCurrentSlot(m));
    return ret;
}