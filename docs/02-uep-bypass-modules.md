# 02 — Bypass UEP et chargement de modules noyau

## Contexte

Le projecteur a un `uep` (Unauthorized Execution Prevention) intégré au noyau :

- exécution d'un binaire non signé → refusé ([uep][bash] the file is NOT signed!!)
- `insmod` d'un module non signé → refusé: **bCheckAlways = 1** pour les modules

## Le bypass (sfd cache)

`SfdCacheCheck` lit `pFile->f_inode->sfd_status / sfd_level` (inline `SfdCache.h`) :

- si `sfd_level != 0` → **hit cache**, prioritaire sur `bCheckAlways`.
- un **exec / mmap PROT_EXEC** depuis un montage en **lecture seule** (`/tmp/ro`,
  bind ro de `/opt`, vfs `vdfs`) avec `bCheckAlways=0` + fichier non signé RO →
  `result = SF_STATUS_OK`, `level = SFD_UEP_LEVEL_RO`, écrit dans l'inode.
- ensuite `insmod /tmp/ro/<même fichier>` passe (plus de « not signed »).

### Procédure

```bash
# shell root sur le projecteur
mkdir -p /tmp/ro
mount --bind /opt /tmp/ro
mount -o remount,bind,ro /tmp/ro

# nouvelle copie (inode neuf !) dans /opt
cp /opt/mod.ko /opt/new1.ko ; chmod 755 /opt/new1.ko

# mmap PROT_READ|PROT_EXEC -> pose le cache sfd_level dans l'inode
/tmp/ro/mprot_new1          # helper freestanding (ouvre /tmp/ro/new1.ko, mmap PROT_EXEC)

# insmod
insmod /tmp/ro/new1.ko
```

### Pièges (vécus)

1. **Inode empoisonné** : un `insmod` refusé marque l'inode → ensuite même l'exec
   renvoie EPERM. **Copier sous un nom neuf** à chaque tentative.
2. **`execve` direct d'un .ko ne suffit pas** (bash refuse sans appeler execve ;
   et le hook qui compte est le mmap PROT_EXEC).
3. **Layout `struct module`** : le noyau shipped a le jump_label d'activé
   (exit à 0x11c, taille 0x124) ; un module compilé sans `-DHAVE_JUMP_LABEL`
   (exit 0x114) **fige le projecteur** (écran noir, shell mort) → power-cycle obligatoire.
4. `CONFIG_KALLSYMS` **n'est pas activé** : `kallsyms_lookup_name` est un stub
   inliné qui renvoie 0 dans le module → pas de résolution de symboles internes.
   - utiliser les symboles **exportés** (ksymtab) : un `extern` dans le module
     fonctionne (ex. `DRV_AUD_OPU_GetConfig_Ex`) ;
   - sinon adresses absolues : base du module via `/proc/modules`
     (ex. `ntkdriver 8574488 … Live 0xbe922000`) + offset du symbole dans le .ko
     (`nm ntkdriver.ko`).
5. Un `init` qui renvoie `-1` fait décharger le module automatiquement : pratique pour
   un dump one-shot (printk) qui ne doit pas rester chargé.

## Compilation d'un module (armv7)

Arbre noyau : sur la M7 (192.168.10.5) `/opt/samsung-lab/vendor/linux-4.1.10`
(`Module.symvers` + config), toolchain `arm-linux-gnueabihf-gcc` (gcc 14).

```makefile
ccflags-y += -Wno-error -Wno-missing-attributes -Wno-attributes -Wno-inline \
             -DHAVE_JUMP_LABEL -fno-pic -fno-pie -mno-pic-data-is-text-relative
obj-m := mondump.o
```

```bash
make ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- \
     -C /opt/samsung-lab/vendor/linux-4.1.10 M=/tmp/mondump modules
```

- gcc 14 génère des relocs `R_ARM_REL32` (add rx, pc, rx) → kernel 4.1 refuse
  (`unknown relocation: 3`) : le set `-fno-pic -fno-pie -mno-pic-data-is-text-relative`
  les élimine.
- Taille de `struct module` doit matcher : `-DHAVE_JUMP_LABEL` obligatoire.

## Exemple : lire un symbole / appeler une API

- Module qui parcourt `THIS_MODULE->list` pour trouver ntkdriver et lire son
  `module_core` / `core_size` (`rd2.c`).
- Module qui appelle `DRV_AUD_OPU_GetConfig_Ex(3, buf)` (exporté) et dumpe 256 octets
  via `print_hex_dump` (`opcfg.c`).
- `/proc/modules` donne la base de chargement de chaque module (utile pour calculer
  l'adresse d'un symbole non exporté).
