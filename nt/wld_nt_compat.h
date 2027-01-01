/* Worldgroup 3.x NT compatibility bridge for WilderLands I (WLD.DLL).
 * Included by dos/W02.C under #ifdef GCWINNT after WG3/CRT headers and before
 * enabling 16-bit int width (#define int short) and 1-byte packing (-a1).
 */
#ifndef WLD_NT_COMPAT_H
#define WLD_NT_COMPAT_H

#include <dos.h>
#include <stddef.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <mem.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "usracc.h"
#include "locknkey.h"
#include "brkthu.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 32-bit NT ABI wrappers compiled with -a4 in wg3_compat.c. */
void *wld_opnbtv(char *fn, short sz);
void wld_setbtv(void *fp);
void wld_clsbtv(void *fp);
void wld_insbtv(void *buf);
void wld_updbtv(void *buf);
void wld_delbtv(void);
short wld_obtbtv(void *buf, void *key, short knum, short op);
void wld_getbtv(void *buf, void *key, short knum, short op);
short wld_register_module(void *mod_dos_packed);
void *wld_alcmem_256(unsigned long bytes);
void wld_setmem_256(void *p, unsigned long bytes, short val);
char wld_uac_sex(short unum);
char *wld_uacoff(short unum);
short wld_btupmt(short chan, short pmchar);
short wld_btuxmt(short chan, char *datstg);
void wld_outprf(short chan);
char *wld_getmsg(short n);
void wld_rtkick(short secs, void (*fn)(void));
void wld_stzcpy(char *dst, char *src, short n);
short wld_hasmkey(short k);
void wld_srand(unsigned short seed);
short wld_rand(void);
void wld_setmem(void *p, unsigned short n, short v);
void wld_movmem(void *src, void *dst, unsigned short n);
void wld_dfsthn(void);
void wld_zonkhl(char *stg);

/* NT host user/account views matching WG3 NT -a4 struct user / struct usracc
 * (verified by compile-time offsetof asserts in wg3_compat.c). */
typedef struct {
    unsigned long flags;  /* +0x00: struct user.flags (ULONG) */
    char _pad04[24];      /* +0x04..+0x1B */
    long state;           /* +0x1C: struct user.substt (32-bit INT) */
} wld_nt_user_state_view;

typedef struct {
    unsigned long flags;  /* +0x00: struct user.flags (ULONG) */
    char _pad04[24];      /* +0x04..+0x1B */
    long substt;          /* +0x1C: struct user.substt (32-bit INT) */
} wld_nt_user_substt_view;

#ifdef __cplusplus
}
#endif

/* Flat 32-bit pointer macros replacing DOS segmented MK_FP/FP_SEG/FP_OFF. */
#undef MK_FP
#undef FP_SEG
#undef FP_OFF
#define _DS 0
#define FP_SEG(p) (0)
#define FP_OFF(p) ((unsigned long)(p))
#define MK_FP(s, o) ((void *)(unsigned long)(o))

/* Map DOS shard-typed views directly to WG3 NT WGSEXP (dllimport) globals. */
#define usrptr_t1 ((wld_nt_user_state_view *)usrptr)
#define usrptr_t2 ((wld_nt_user_state_view *)usrptr)
#define usrptr_t3 ((wld_nt_user_substt_view *)usrptr)
#define usaptr_t1 ((void *)usaptr)
#define margv_t1 margv
#define margn_t1 margn

/* Route DOS MBBS/Btrieve/GSBL/CRT calls with 16-bit int params through -a4 wrappers. */
#define opnbtv wld_opnbtv
#define setbtv wld_setbtv
#define clsbtv wld_clsbtv
#define insbtv wld_insbtv
#define updbtv wld_updbtv
#define delbtv wld_delbtv
#define obtbtv wld_obtbtv
#define getbtv wld_getbtv
#define register_module wld_register_module
#define uacoff wld_uacoff
#define btupmt wld_btupmt
#define btuxmt wld_btuxmt
#define outprf wld_outprf
#define getmsg wld_getmsg
#define rtkick wld_rtkick
#define stzcpy wld_stzcpy
#define hasmkey wld_hasmkey
#define srand wld_srand
#define rand wld_rand
#define setmem wld_setmem
#define movmem wld_movmem
#define dfsthn wld_dfsthn
#define zonkhl wld_zonkhl

/* Preserve exact 16-bit DOS struct/data layout and 1-byte packing for W02.C + D03.C. */
#pragma option -a1
#define int short
#define _loadds

#endif /* WLD_NT_COMPAT_H */
