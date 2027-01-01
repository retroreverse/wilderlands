/* Worldgroup 3.x NT compatibility wrappers for WilderLands I (WLD.DLL).
 * Compiled with -a4 (WG3 NT ABI) while W02.C and D04.C compile with -a1 and
 * 16-bit int width to preserve exact 315-byte Btrieve records and contiguous
 * 62-byte room / 30-byte item / monster tables.
 */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "usracc.h"
#include "locknkey.h"
#include "brkthu.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Compile-time verification of WG3 NT host struct offsets used by wld_nt_compat.h. */
typedef char check_user_flags_off[offsetof(struct user, flags) == 0 ? 1 : -1];
typedef char check_user_substt_off[offsetof(struct user, substt) == 28 ? 1 : -1];
typedef char check_user_substt_sz[sizeof(((struct user *)0)->substt) == 4 ? 1 : -1];
typedef char check_usracc_userid_off[offsetof(struct usracc, userid) == 0 ? 1 : -1];
typedef char check_usracc_sex_off[offsetof(struct usracc, sex) == 213 ? 1 : -1];

/* Packed 1-byte view of W02.C's struct wld_module_record. */
#pragma option -a1
struct wld_dos_module_record {
    char descrp[25];
    short (*lonrou)(void);
    short (*sttrou)(void);
    void (*stsrou)(void);
    short (*injrou)(void);
    short (*lofrou)(void);
    void (*huprou)(void);
    void (*mcurou)(void);
    void (*dlarou)(char *);
    void (*finrou)(void);
};
#pragma option -a4

typedef char check_dos_mod_sz[sizeof(struct wld_dos_module_record) == 61 ? 1 : -1];

extern void initialize_wilderlands(void);

static struct module nt_mod;
static struct wld_dos_module_record *dos_mod_ptr = NULL;
static char btv_scratch[4096];

/* DLL entry point exported as _init__wilder in WLD.DEF. */
void init__wilder(void) {
    initialize_wilderlands();
}

/* 32-bit GBOOL bridge for lonrou (announce_wld_login). */
static GBOOL nt_lonrou_bridge(VOID) {
    if (dos_mod_ptr && dos_mod_ptr->lonrou) {
        return (GBOOL)(int)dos_mod_ptr->lonrou();
    }
    return 0;
}

/* 32-bit GBOOL bridge for sttrou (process_player_input). */
static GBOOL nt_sttrou_bridge(VOID) {
    if (dos_mod_ptr && dos_mod_ptr->sttrou) {
        return (GBOOL)(int)dos_mod_ptr->sttrou();
    }
    return 0;
}

/* Bridge packed DOS wld_module_record into -a4 WG3 NT struct module. */
short wld_register_module(void *mod_dos_packed) {
    struct wld_dos_module_record *src = (struct wld_dos_module_record *)mod_dos_packed;
    dos_mod_ptr = src;
    memset(&nt_mod, 0, sizeof(nt_mod));
    memcpy(nt_mod.descrp, src->descrp, MNMSIZ);
    nt_mod.descrp[MNMSIZ - 1] = '\0';
    nt_mod.lonrou = src->lonrou ? nt_lonrou_bridge : NULL;
    nt_mod.sttrou = src->sttrou ? nt_sttrou_bridge : NULL;
    nt_mod.stsrou = src->stsrou ? dfsthn : NULL;
    nt_mod.injrou = NULL;
    nt_mod.lofrou = NULL;
    nt_mod.huprou = src->huprou;
    nt_mod.mcurou = src->mcurou;
    nt_mod.dlarou = src->dlarou;
    nt_mod.finrou = src->finrou;
    return (short)register_module(&nt_mod);
}

/* 256-line safe 32-bit allocation/zeroing (256 * 315 = 80,640 > 65,535). */
void *wld_alcmem_256(unsigned long bytes) {
    return alcmem((UINT)bytes);
}

void wld_setmem_256(void *p, unsigned long bytes, short val) {
    memset(p, (int)val, (size_t)bytes);
}

/* Btrieve -> Worldgroup 3.x NT DFA layer wrappers. */
void *wld_opnbtv(char *fn, short sz) {
    return (void *)dfaOpen(fn, (USHORT)(unsigned short)sz, NULL);
}

void wld_setbtv(void *fp) {
    dfaSetBlk((DFAFILE *)fp);
}

void wld_clsbtv(void *fp) {
    if (fp != NULL) {
        dfaClose((DFAFILE *)fp);
    }
}

void wld_insbtv(void *buf) {
    dfaInsert(buf);
}

void wld_updbtv(void *buf) {
    dfaUpdate(buf);
}

void wld_delbtv(void) {
    dfaDelete();
}

short wld_obtbtv(void *buf, void *key, short knum, short op) {
    return (short)dfaAcqLock(buf != NULL ? buf : (void *)btv_scratch, key, (SHORT)knum, (USHORT)(unsigned short)op, 0);
}

void wld_getbtv(void *buf, void *key, short knum, short op) {
    dfaGetLock(buf != NULL ? buf : (void *)btv_scratch, key, (SHORT)knum, (USHORT)(unsigned short)op, 0);
}

/* Host account & I/O wrappers widening 16-bit short params to 32-bit NT ABI. */
char wld_uac_sex(short unum) {
    struct usracc *u = uacoff((INT)unum);
    return u ? u->sex : 'M';
}

char *wld_uacoff(short unum) {
    return (char *)uacoff((INT)unum);
}

short wld_btupmt(short chan, short pmchar) {
    return (short)btupmt((INT)chan, (CHAR)pmchar);
}

short wld_btuxmt(short chan, char *datstg) {
    return (short)btuxmt((INT)chan, datstg);
}

void wld_outprf(short chan) {
    outprf((INT)chan);
}

char *wld_getmsg(short n) {
    return getmsg((INT)n);
}

void wld_rtkick(short secs, void (*fn)(void)) {
    rtkick((INT)secs, fn);
}

void wld_stzcpy(char *dst, char *src, short n) {
    stzcpy(dst, src, (INT)n);
}

short wld_hasmkey(short k) {
    return (short)hasmkey((INT)k);
}

void wld_srand(unsigned short seed) {
    srand((unsigned int)seed);
}

short wld_rand(void) {
    return (short)(rand() & 0x7FFF);
}

void wld_setmem(void *p, unsigned short n, short v) {
    memset(p, (int)v, (size_t)n);
}

void wld_movmem(void *src, void *dst, unsigned short n) {
    memmove(dst, src, (size_t)n);
}

/* Status-input forwarder avoiding __import mismatch in D03.C initializer. */
void wld_dfsthn(void) {
    dfsthn();
}

/* Strip control and high-bit characters in-place (MajorBBS 6.x zonkhl compat). */
void wld_zonkhl(char *stg) {
    char *r = stg;
    char *w = stg;
    if (!stg) {
        return;
    }
    while (*r) {
        unsigned char c = (unsigned char)*r++;
        if (c >= 0x20 && c < 0x7F) {
            *w++ = (char)c;
        }
    }
    *w = '\0';
}

#ifdef __cplusplus
}
#endif
