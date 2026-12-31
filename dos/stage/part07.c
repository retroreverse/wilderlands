#include <dos.h>
#include "gcomm.h"
#include "majorbbs.h"
#include "../WLDMSG.H"
#pragma option -k-
/* Address-based reconstruction for Borland C 3.1, large model.
 * DS-relative operands name original segment-3 storage. */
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
extern int far usrnum;  /* Current host channel */
extern int far margc;  /* Number of parsed command words */
extern char far * far margv[];  /* Parsed command words */
extern struct user far * far usrptr;  /* Host state for the current user */
void far wld_02_d09e(void);
void far wld_02_ac38(void);
void far wld_02_aa09(void);
/* 2:7a79..7ab6 */
extern unsigned char far * near abs_03_1add;  /* Data segment 3 at +0x1ADD */
/* Announce "bet" to the room and send the actor a separate reply. */
int far _loadds wld_02_7a79(void)
{
    prfmsg(WLDGAM1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDGAM2);
    outprf(usrnum);
    return 0;
}
/* 2:7ab7..7af4 */
/* Announce "buy" to the room and send the actor a separate reply. */
int far _loadds wld_02_7ab7(void)
{
    prfmsg(WLDTRD1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDTRD2);
    outprf(usrnum);
    return 0;
}
/* 2:7af5..7b32 */
/* Announce "commune" to the room and send the actor a separate reply. */
int far _loadds wld_02_7af5(void)
{
    prfmsg(WLDPRA1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDPRA2);
    outprf(usrnum);
    return 0;
}
/* 2:7b33..7b70 */
/* Announce "act" to the room and send the actor a separate reply. */
int far _loadds wld_02_7b33(void)
{
    prfmsg(WLDANY1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDANY2);
    outprf(usrnum);
    return 0;
}
/* 2:7b71..7bae */
/* Announce "barf" to the room and send the actor a separate reply. */
int far _loadds wld_02_7b71(void)
{
    prfmsg(WLDSIC1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDSIC2);
    outprf(usrnum);
    return 0;
}
/* 2:7baf..7bec */
/* Announce "stomp" to the room and send the actor a separate reply. */
int far _loadds wld_02_7baf(void)
{
    prfmsg(WLDSTM1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDSTM2);
    outprf(usrnum);
    return 0;
}
/* 2:7bed..7c3e */
/* Announce "bawl" to the room and send the actor a separate reply. */
int far _loadds wld_02_7bed(void)
{
    if (margc == 1) {
    prfmsg(WLDCRY1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDCRY2);
    outprf(usrnum);
    } else {
        wld_02_ac38();
    }
    return 0;
}
/* 2:7c3f..7c7c */
/* Announce "cough" to the room and send the actor a separate reply. */
int far _loadds wld_02_7c3f(void)
{
    prfmsg(WLDCOU1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDCOU2);
    outprf(usrnum);
    return 0;
}
/* 2:7c7d..7cc5 */
/* Announce "chuckle" to the room and send the actor a separate reply. */
int far _loadds wld_02_7c7d(void)
{
    prfmsg(WLDCHU1, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    prfmsg(WLDCHU2);
    outprf(usrnum);
    return 0;
}
/* 2:7cc6..7d03 */
/* Announce "whistle" to the room and send the actor a separate reply. */
int far _loadds wld_02_7cc6(void)
{
    prfmsg(WLDWIS1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDWIS2);
    outprf(usrnum);
    return 0;
}
/* 2:7d04..7d41 */
/* Announce "hum" to the room and send the actor a separate reply. */
int far _loadds wld_02_7d04(void)
{
    prfmsg(WLDHUM1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDHUM2);
    outprf(usrnum);
    return 0;
}
/* 2:7d42..7d8a */
/* Announce "blink" to the room and send the actor a separate reply. */
int far _loadds wld_02_7d42(void)
{
    prfmsg(WLDBLK1, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    prfmsg(WLDBLK2);
    outprf(usrnum);
    return 0;
}
/* 2:7d8b..7ddc */
/* Announce "sniff" to the room and send the actor a separate reply. */
int far _loadds wld_02_7d8b(void)
{
    if (margc == 1) {
    prfmsg(WLDSNF1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDSNF2);
    outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7ddd..7e1a */
/* Announce "snore" to the room and send the actor a separate reply. */
int far _loadds wld_02_7ddd(void)
{
    prfmsg(WLDSNO1, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(WLDSNO2);
    outprf(usrnum);
    return 0;
}
/* 2:7e1b..7e81 */
/* Handle the player command "list". */
int far _loadds wld_02_7e1b(void)
{
    if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==5) prfmsg(CLRCSPL);
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==3) prfmsg(MAGSPL);
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==6) prfmsg(DRDSPL);
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==1) prfmsg(RNGSPL);
    else prfmsg(NOSPELLS);
    outprf(usrnum);
    return 0;
}
/* 2:7e82..8235 */
extern char near abs_03_1eb7[];  /* Data segment 3 at +0x1EB7 */
extern char near abs_03_1ebe[];  /* Data segment 3 at +0x1EBE */
extern char near abs_03_1ec3[];  /* Data segment 3 at +0x1EC3 */
extern char near abs_03_1eca[];  /* Data segment 3 at +0x1ECA */
extern char near abs_03_1ed2[];  /* Data segment 3 at +0x1ED2 */
extern char near abs_03_1ed9[];  /* Data segment 3 at +0x1ED9 */
extern char near abs_03_1ee2[];  /* Data segment 3 at +0x1EE2 */
extern char near abs_03_1ee8[];  /* Data segment 3 at +0x1EE8 */
extern char near abs_03_1eee[];  /* Data segment 3 at +0x1EEE */
extern char near abs_03_1ef3[];  /* Data segment 3 at +0x1EF3 */
extern char near abs_03_1efb[];  /* Data segment 3 at +0x1EFB */
extern char near abs_03_1d0e[];  /* Data segment 3 at +0x1D0E */
extern char near abs_03_1f00[];  /* Data segment 3 at +0x1F00 */
extern char near abs_03_1f08[];  /* Data segment 3 at +0x1F08 */
extern char near abs_03_1f0d[];  /* Data segment 3 at +0x1F0D */
extern char near abs_03_1f16[];  /* Data segment 3 at +0x1F16 */
extern char near abs_03_1f1d[];  /* Data segment 3 at +0x1F1D */
extern char near abs_03_1f24[];  /* Data segment 3 at +0x1F24 */
extern char near abs_03_1f2a[];  /* Data segment 3 at +0x1F2A */
extern char near abs_03_1f31[];  /* Data segment 3 at +0x1F31 */
extern char near abs_03_1f3a[];  /* Data segment 3 at +0x1F3A */
extern char near abs_03_1f40[];  /* Data segment 3 at +0x1F40 */
extern char near abs_03_1f49[];  /* Data segment 3 at +0x1F49 */
extern char near abs_03_1f51[];  /* Data segment 3 at +0x1F51 */
/* Handle the player command "help". */
int far _loadds wld_02_7e82(void)
{
    if (margc < 2) { prfmsg(HELP); outprf(usrnum); }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1eb7)))) {
            prfmsg(ATTHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ebe)))) {
            prfmsg(BANKHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ec3)))) {
            prfmsg(HLPCSNO);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1eca)))) {
            prfmsg(CLASSHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ed2)))) {
            prfmsg(CLRCHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ed9)))) {
            prfmsg(CMDHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ee2)))) {
            prfmsg(DEATHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ee8)))) {
            prfmsg(DRDHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1eee)))) {
            prfmsg(GODHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ef3)))) {
            prfmsg(INTRO2);
            outprf(usrnum);
            usrptr->substt = 4;
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1efb)))) {
            prfmsg(INFHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1d0e)))) {
            prfmsg(HLPJOIN);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f00)))) {
            prfmsg(LIBHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f08)))) {
            prfmsg(LSTHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f0d)))) {
            prfmsg(MAGEHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f16)))) {
            prfmsg(PLYHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f1d)))) {
            prfmsg(RNGHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f24)))) {
            prfmsg(HLPSHPS);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f2a)))) {
            prfmsg(SPLHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f31)))) {
            prfmsg(TELEHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f3a)))) {
            prfmsg(THFHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f40)))) {
            prfmsg(TRNHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f49)))) {
            prfmsg(WARHLP);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f51)))) {
            prfmsg(WPNHLP);
            outprf(usrnum);
        }
        else { prfmsg(HELP); outprf(usrnum); }
    return 0;
}
/* 2:8236..8261 */
/* Handle the player command "brief". */
int far _loadds wld_02_8236(void)
{
    (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x56))) |= 1;
    prfmsg(WLDBRF);
    outprf(usrnum);
    return 0;
}
/* 2:8262..828d */
/* Handle the player command "full". */
int far _loadds wld_02_8262(void)
{
    (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x56))) &= ~1;
    prfmsg(WLDLON);
    outprf(usrnum);
    return 0;
}
/* 2:828e..82ce */
extern char near abs_03_1f59[];  /* Data segment 3 at +0x1F59 */
/* Handle the player command "exp". */
int far _loadds wld_02_828e(void)
{
    prfmsg(EXPER, spr(((char far *)MK_FP(_DS,abs_03_1f59)), (*(long far *)((*(unsigned char far * near *)&abs_03_1add)+(0xbe)))));
    outprf(usrnum);
    return 0;
}
/* 2:82cf..832a */
/* Announce "gold" to the room and send the actor a separate reply. */
int far _loadds wld_02_82cf(void)
{
    prfmsg(GOLD1, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7e))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x80))));
    outprf(usrnum);
    prfmsg(GOLD2, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    return 0;
}
/* 2:832b..8385 */
/* Announce "hits" to the room and send the actor a separate reply. */
int far _loadds wld_02_832b(void)
{
    prfmsg(HITS, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x62))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x64))));
    outprf(usrnum);
    prfmsg(QMSIM226, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    return 0;
}
/* 2:8386..8567 */
extern char near abs_03_1f5d[];  /* Data segment 3 at +0x1F5D */
extern char near abs_03_1f64[];  /* Data segment 3 at +0x1F64 */
extern char near abs_03_1f6b[];  /* Data segment 3 at +0x1F6B */
extern char near abs_03_1f73[];  /* Data segment 3 at +0x1F73 */
extern char near abs_03_1f83[];  /* Data segment 3 at +0x1F83 */
/* Handle the player command "statistics". */
int far _loadds wld_02_8386(void)
{
    prfmsg(RACE, (*(unsigned char far * near *)&abs_03_1add)+0xc2, (*(unsigned char far * near *)&abs_03_1add)+0xcb, (*(unsigned char far * near *)&abs_03_1add)+0xe8);
    prfmsg(STATS, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x72))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x74))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x76))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x78))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7a))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7c))));
    prfmsg(HITS, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x62))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x64))));
    prfmsg(EXPER, spr(((char far *)MK_FP(_DS,abs_03_1f59)), (*(long far *)((*(unsigned char far * near *)&abs_03_1add)+(0xbe)))));
    prfmsg(GODS, (*(unsigned char far * near *)&abs_03_1add)+0xda);
    prfmsg(GOLD, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7e))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x80))));
    prfmsg(ARMOR, (*(unsigned char far * near *)&abs_03_1add)+0x127);
    prfmsg(WEAPON, (*(unsigned char far * near *)&abs_03_1add)+0x113);
    if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>0 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<20) prfmsg(ALIGN, ((char far *)MK_FP(_DS,abs_03_1f5d)));
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>19 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<40) prfmsg(ALIGN, ((char far *)MK_FP(_DS,abs_03_1f64)));
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>39 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<60) prfmsg(ALIGN, ((char far *)MK_FP(_DS,abs_03_1f6b)));
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>59 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<80) prfmsg(ALIGN, ((char far *)MK_FP(_DS,abs_03_1f73)));
    else prfmsg(ALIGN, ((char far *)MK_FP(_DS,abs_03_1f83)));
    prfmsg(ULEVEL, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x88))));
    outprf(usrnum);
    prfmsg(QMSIM226, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    return 0;
}
