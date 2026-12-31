#include "gcomm.h"
#include "majorbbs.h"
#include "../WLDMSG.H"
#pragma option -k-
/* Partial shared ABI. Unrecovered fields intentionally remain opaque.
 * Address labels are analyst names, not original symbols. */
typedef char wld_int_must_be_16[(sizeof(int)==2)?1:-1];
typedef char wld_long_must_be_32[(sizeof(long)==4)?1:-1];
typedef char wld_far_pointer_must_be_32[(sizeof(void far *)==4)?1:-1];
/* 2:0044 and 2:0063 use record stride 013Bh; field layout unestablished. */
typedef struct wld_record_opaque { unsigned char bytes[315]; } WLD_RECORD_OPAQUE;
typedef char wld_record_size_check[(sizeof(WLD_RECORD_OPAQUE)==0x13b)?1:-1];
/* DS=NE segment 3. These declarations do not establish linker placement. */
extern int wld_03_1ad7; /* REGISTER_MODULE return, 2:002e */
extern void far *wld_03_1ac7; /* OPNMSG return, 2:003d..0041 */
extern void far *wld_03_1acb; /* OPNBTV return, 2:0053..0057 */
extern WLD_RECORD_OPAQUE far *wld_03_1ae1; /* ALCMEM return, 2:006e..0072 */
int far wld_02_32d0(int choice);
int far wld_02_3b27(int choice);
int far wld_02_4791(int first, int second, int third);
extern int far imp_usrnum;  /* Current user index supplied by the host */
extern int far imp_margc;  /* Host argument count */
/* DS:1add is the far record pointer; fields at +32h and +5ah. */
void far wld_02_d09e(void);
void far wld_02_aa09(void);
/* 2:74c8..7505 */
extern char far * near abs_03_1add;  /* Data segment 3 at +0x1ADD */
/* Announce "frown" to the room and send the actor a separate reply. */
int far _loadds wld_02_74c8(void)
{
    prfmsg(WLDFRN1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDFRN2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7506..7557 */
/* Announce "snarl" to the room and send the actor a separate reply. */
int far _loadds wld_02_7506(void)
{
    if (imp_margc == 1) {
        prfmsg(WLDSNL1, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(WLDSNL2);
        outprf(imp_usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7558..75a9 */
/* Announce "pout" to the room and send the actor a separate reply. */
int far _loadds wld_02_7558(void)
{
    if (imp_margc == 1) {
        prfmsg(WLDPOT1, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(WLDPOT2);
        outprf(imp_usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:75aa..75e7 */
/* Announce "growl" to the room and send the actor a separate reply. */
int far _loadds wld_02_75aa(void)
{
    prfmsg(WLDGRW1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDGRW2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:75e8..7625 */
/* Announce "grunt" to the room and send the actor a separate reply. */
int far _loadds wld_02_75e8(void)
{
    prfmsg(WLDGRU1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDGRU2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7626..7663 */
/* Announce "smile" to the room and send the actor a separate reply. */
int far _loadds wld_02_7626(void)
{
    prfmsg(WLDSML1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDSML2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7664..76ac */
/* Announce "grin" to the room and send the actor a separate reply. */
int far _loadds wld_02_7664(void)
{
    prfmsg(WLDGRN1, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(WLDGRN2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:76ad..76ea */
/* Announce "dance" to the room and send the actor a separate reply. */
int far _loadds wld_02_76ad(void)
{
    prfmsg(WLDDAN1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDDAN2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:76eb..7728 */
/* Announce "sigh" to the room and send the actor a separate reply. */
int far _loadds wld_02_76eb(void)
{
    prfmsg(WLDSIH1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDSIH2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7729..7766 */
/* Announce "sing" to the room and send the actor a separate reply. */
int far _loadds wld_02_7729(void)
{
    prfmsg(WLDSIN1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDSIN2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7767..77a4 */
/* Announce "sneeze" to the room and send the actor a separate reply. */
int far _loadds wld_02_7767(void)
{
    prfmsg(WLDSNZ1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDSNZ2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:77a5..77e2 */
/* Announce "fuss" to the room and send the actor a separate reply. */
int far _loadds wld_02_77a5(void)
{
    prfmsg(WLDWHM1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDWHM2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:77e3..782b */
/* Announce "smoke" to the room and send the actor a separate reply. */
int far _loadds wld_02_77e3(void)
{
    prfmsg(WLDSMO1, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(WLDSMO2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:782c..7869 */
/* Announce "spit" to the room and send the actor a separate reply. */
int far _loadds wld_02_782c(void)
{
    prfmsg(WLDSPI1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDSPI2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:786a..78b2 */
/* Announce "snicker" to the room and send the actor a separate reply. */
int far _loadds wld_02_786a(void)
{
    prfmsg(WLDSNK1, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(WLDSNK2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:78b3..78f0 */
/* Announce "groan" to the room and send the actor a separate reply. */
int far _loadds wld_02_78b3(void)
{
    prfmsg(WLDGON1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDGON2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:78f1..7942 */
/* Announce "moan" to the room and send the actor a separate reply. */
int far _loadds wld_02_78f1(void)
{
    if (imp_margc == 1) {
        prfmsg(WLDMON1, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(WLDMON2);
        outprf(imp_usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7943..7980 */
/* Announce "belch" to the room and send the actor a separate reply. */
int far _loadds wld_02_7943(void)
{
    prfmsg(WLDBUR1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDBUR2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7981..79be */
/* Announce "fart" to the room and send the actor a separate reply. */
int far _loadds wld_02_7981(void)
{
    prfmsg(WLDFAR1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDFAR2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:79bf..79fc */
/* Announce "yawn" to the room and send the actor a separate reply. */
int far _loadds wld_02_79bf(void)
{
    prfmsg(WLDYAW1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDYAW2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:79fd..7a3a */
/* Announce "redeyes" to the room and send the actor a separate reply. */
int far _loadds wld_02_79fd(void)
{
    prfmsg(WLDRED1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDRED2);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7a3b..7a78 */
/* Announce "nod" to the room and send the actor a separate reply. */
int far _loadds wld_02_7a3b(void)
{
    prfmsg(WLDNOD1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDNOD2);
    outprf(imp_usrnum);
    return 0;
}
