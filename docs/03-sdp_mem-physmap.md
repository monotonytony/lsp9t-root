# 03 — /dev/sdp_mem : RAM physique et MMIO

## La primitive

`/dev/sdp_mem` (char device, majeur 234 mineur 0, mode 0600 root) est créé par
`ntkdriver.ko` (classe `bt_mem`, fops `g_stBTMemFOPS`).
Son `mmap` (`_BTMEM_FOPS_MMAP`) fait :

```
remap_pfn_range(vma, vm_start, vm_pgoff, ...)
```

→ `mmap(len, PROT_READ|PROT_WRITE, MAP_SHARED, fd, pgoff=PFN)` = accès **RAM physique
arbitraire** (non cache), où PFN = adresse_physique >> 12.

Vérifié : lecture de la RAM à 0x07400000, scan RAM → `Linux version 4.1.10` @0x24f208c,
`mem=808M@32M` @0x2665306.

## Fenêtres RAM (/proc/iomem, root)

| début | fin | taille |
|---|---|---|
| 0x02000000 | 0x347fffff | 808 M (celle du noyau : kernel phys 0x2008000, virt 0xc0008000+(phys-0x2008000)) |
| 0x3c800000 | 0x3fffffff | 56 M |
| 0x80000000 | 0xafffffff | 768 M |

## MMIO

La même primitive donne accès aux pages MMIO (PFN = phys>>12), à condition que la page
soit mappée dans le contrôleur mémoire :
- page **HDMI-RX audio** : `0xfc194000` (pfn `0xfc194`)
- page **HDMI-RX aux** : `0xfc19c000`
- blocs audio **IPU/OPU** : `0xfc1a0000` et `0xfc1f0000` (8 Ko chacune)
- banque **ports HDMI** (aHDMI_PortReg) : `0xfb800000-0xfb811000` (blocs port 0 =
  0xfb801000 ; 4 blocs de 2 pages : fb800/801, fb804/805, fb808/809, fb80c/80d)
  → `aHDMI_PortReg[i]` (offset .bss + 0x73e3c de ntkdriver) = `0xf2181000 + i*0x100`
  = ioremap de 0xfb800000.
- attention : lire une page non mappée (ex. 0xfc160000, 0xfc170000, 0xfb810000)
  → **SIGBUS** → coredump → le shell semble pendu quelque temps.

## Outils (sources dans tools/)

| outil | rôle |
|---|---|
| `pgdump` | hexdump des mots non nuls d'une page (ex. 0xfc194000 ou 0xfb801000) |
| `pgsum` | checksum (nz/xor) page par page + fork par page pour survivre aux SIGBUS |
| `scanram` | scan de toute la RAM (1 Mo par enfant fork) sur un motif (préambule IEC 61937 72 f8 1f 4e) |
| `peekb` | hexdump 256 octets au pointeur `0xfc1f0000+0x28` |
| `regdump` / `regw` | lecture/écriture simple d'un mot d'une page MMIO |
| `pwN.c` | écritures ciblées (c00, ea0, 9b4, a48, …) |
| `mprot*.c` | helper mmap PROT_EXEC pour le bypass UEP |
| `tvrun.py` | injection sdb `appinstall tpk` → exécution uid 901 |

Tous les binaires freestanding sont compilés sur la M7 :
`arm-linux-gnueabihf-gcc -nostdlib -static -O2 -fno-builtin -o out out.c`

## Rappel sécurité

- **RAM-only** : rien d'écrit sur la flash du projecteur.
- Ne pas écrire n'importe où : écrire dans les registres MMIO peut casser le lien eARC
  (ex. écrire 0xea0 à 0xfb801000 + c00 → plus de signal jusqu'au reboot) ou geler le
  projecteur (cf. modules).
