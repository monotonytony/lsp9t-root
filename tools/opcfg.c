#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/string.h>

extern int DRV_AUD_OPU_GetConfig_Ex(int id, void *buf);

static int __init opcfg_init(void)
{
    u8 *buf;
    int r;
    buf = kmalloc(0x8020, GFP_KERNEL);
    if (!buf) { pr_info("opcfg: nomem\n"); return -1; }
    memset(buf, 0, 0x8020);
    r = DRV_AUD_OPU_GetConfig_Ex(3, buf);
    pr_info("opcfg: ret=%d\n", r);
    print_hex_dump(KERN_INFO, "opcfg: ", DUMP_PREFIX_OFFSET, 16, 1, buf, 0x100, true);
    kfree(buf);
    return -1;
}
static void __exit opcfg_exit(void) { }
module_init(opcfg_init);
module_exit(opcfg_exit);
MODULE_LICENSE("GPL");
