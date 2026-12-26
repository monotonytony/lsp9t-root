#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/list.h>
#include <linux/string.h>

static int __init rd2_init(void)
{
    struct module *m;
    list_for_each_entry(m, &THIS_MODULE->list, list) {
        if (!strcmp(m->name, "ntkdriver")) {
            unsigned long core = (unsigned long)m->module_core;
            pr_info("rd2: ntkdriver core=%px size=%u init_size=%u\n",
                    m->module_core, m->core_size, m->init_size);
            {
                unsigned long bss = core + m->core_size - 0x144c38UL;
                int i;
                pr_info("rd2: cand bss=%lx\n", bss);
                for (i = 0; i < 8; i++)
                    pr_info("rd2: bss+%x=%08x\n", 0x73e3c + i*4,
                            *(u32 *)(bss + 0x73e3c + i*4));
            }
        }
    }
    return -1;
}
static void __exit rd2_exit(void) { }
module_init(rd2_init);
module_exit(rd2_exit);
MODULE_LICENSE("GPL");
