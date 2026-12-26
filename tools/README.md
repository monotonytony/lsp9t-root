# tools

Sources utiles (freestanding ARM, compilées sur la M7 avec
`arm-linux-gnueabihf-gcc -nostdlib -static -O2 -fno-builtin`).

- `tvrun.py` : exécution `uid=901` sur le projecteur (injection `appinstall tpk` via sdb)
- `mprot.c` : helper mmap PROT_EXEC (bypass UEP pour insmod) — adapter le chemin
- `regdump.c` / `pgdump.c` : hexdump d'une page MMIO (0xfc194000 / 0xfb801000)
- `pgsum.c` : checksum page par page avec fork (survit aux SIGBUS)
- `scanram.c` : scan complet de la RAM à la recherche du préambule IEC 61937
- `peekb.c` : hexdump 256 o au pointeur `0xfc1f0000+0x28`
- `pw8_a48.c` : écriture 0xa48 = 0x150001 (test large-burst)
- `rd2.c` : module noyau — parcourt la liste des modules, lit `module_core`/`core_size` de ntkdriver
- `opcfg.c` : module noyau — appelle `DRV_AUD_OPU_GetConfig_Ex(3, buf)` et dumpe la config OPU

Les modules se compilent avec :
`ccflags-y += -Wno-error -DHAVE_JUMP_LABEL -fno-pic -fno-pie -mno-pic-data-is-text-relative`
et `make ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- -C /opt/samsung-lab/vendor/linux-4.1.10 M=... modules`.
