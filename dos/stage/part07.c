#include <dos.h>
#include "gcomm.h"
#include "majorbbs.h"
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
extern int far usrnum;
extern int far margc;
extern char far * far margv[];
extern struct user far * far usrptr;
void far wld_02_d09e(void);
void far wld_02_ac38(void);
void far wld_02_aa09(void);
/* 2:7a79..7ab6 */
extern unsigned char far * near abs_03_1add;
int far _loadds wld_02_7a79(void)
{
    prfmsg(1317, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1318);
    outprf(usrnum);
    return 0;
}
/* 2:7ab7..7af4 */
int far _loadds wld_02_7ab7(void)
{
    prfmsg(1319, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1320);
    outprf(usrnum);
    return 0;
}
/* 2:7af5..7b32 */
int far _loadds wld_02_7af5(void)
{
    prfmsg(1321, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1322);
    outprf(usrnum);
    return 0;
}
/* 2:7b33..7b70 */
int far _loadds wld_02_7b33(void)
{
    prfmsg(1323, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1324);
    outprf(usrnum);
    return 0;
}
/* 2:7b71..7bae */
int far _loadds wld_02_7b71(void)
{
    prfmsg(1325, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1326);
    outprf(usrnum);
    return 0;
}
/* 2:7baf..7bec */
int far _loadds wld_02_7baf(void)
{
    prfmsg(1327, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1328);
    outprf(usrnum);
    return 0;
}
/* 2:7bed..7c3e */
int far _loadds wld_02_7bed(void)
{
    if (margc == 1) {
    prfmsg(1329, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1330);
    outprf(usrnum);
    } else {
        wld_02_ac38();
    }
    return 0;
}
/* 2:7c3f..7c7c */
int far _loadds wld_02_7c3f(void)
{
    prfmsg(1331, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1332);
    outprf(usrnum);
    return 0;
}
/* 2:7c7d..7cc5 */
int far _loadds wld_02_7c7d(void)
{
    prfmsg(1333, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    prfmsg(1334);
    outprf(usrnum);
    return 0;
}
/* 2:7cc6..7d03 */
int far _loadds wld_02_7cc6(void)
{
    prfmsg(1335, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1336);
    outprf(usrnum);
    return 0;
}
/* 2:7d04..7d41 */
int far _loadds wld_02_7d04(void)
{
    prfmsg(1337, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1338);
    outprf(usrnum);
    return 0;
}
/* 2:7d42..7d8a */
int far _loadds wld_02_7d42(void)
{
    prfmsg(1339, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    prfmsg(1340);
    outprf(usrnum);
    return 0;
}
/* 2:7d8b..7ddc */
int far _loadds wld_02_7d8b(void)
{
    if (margc == 1) {
    prfmsg(1341, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1342);
    outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7ddd..7e1a */
int far _loadds wld_02_7ddd(void)
{
    prfmsg(1343, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(1344);
    outprf(usrnum);
    return 0;
}
/* 2:7e1b..7e81 */
int far _loadds wld_02_7e1b(void)
{
    if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==5) prfmsg(949);
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==3) prfmsg(950);
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==6) prfmsg(951);
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==1) prfmsg(952);
    else prfmsg(953);
    outprf(usrnum);
    return 0;
}
/* 2:7e82..8235 */
extern char near abs_03_1eb7[];
extern char near abs_03_1ebe[];
extern char near abs_03_1ec3[];
extern char near abs_03_1eca[];
extern char near abs_03_1ed2[];
extern char near abs_03_1ed9[];
extern char near abs_03_1ee2[];
extern char near abs_03_1ee8[];
extern char near abs_03_1eee[];
extern char near abs_03_1ef3[];
extern char near abs_03_1efb[];
extern char near abs_03_1d0e[];
extern char near abs_03_1f00[];
extern char near abs_03_1f08[];
extern char near abs_03_1f0d[];
extern char near abs_03_1f16[];
extern char near abs_03_1f1d[];
extern char near abs_03_1f24[];
extern char near abs_03_1f2a[];
extern char near abs_03_1f31[];
extern char near abs_03_1f3a[];
extern char near abs_03_1f40[];
extern char near abs_03_1f49[];
extern char near abs_03_1f51[];
int far _loadds wld_02_7e82(void)
{
    if (margc < 2) { prfmsg(25); outprf(usrnum); }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1eb7)))) {
            prfmsg(26);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ebe)))) {
            prfmsg(35);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ec3)))) {
            prfmsg(46);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1eca)))) {
            prfmsg(37);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ed2)))) {
            prfmsg(38);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ed9)))) {
            prfmsg(27);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ee2)))) {
            prfmsg(34);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ee8)))) {
            prfmsg(43);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1eee)))) {
            prfmsg(31);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ef3)))) {
            prfmsg(22);
            outprf(usrnum);
            usrptr->substt = 4;
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1efb)))) {
            prfmsg(28);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1d0e)))) {
            prfmsg(45);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f00)))) {
            prfmsg(36);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f08)))) {
            prfmsg(48);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f0d)))) {
            prfmsg(40);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f16)))) {
            prfmsg(29);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f1d)))) {
            prfmsg(42);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f24)))) {
            prfmsg(33);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f2a)))) {
            prfmsg(30);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f31)))) {
            prfmsg(44);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f3a)))) {
            prfmsg(39);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f40)))) {
            prfmsg(47);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f49)))) {
            prfmsg(41);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f51)))) {
            prfmsg(32);
            outprf(usrnum);
        }
        else { prfmsg(25); outprf(usrnum); }
    return 0;
}
/* 2:8236..8261 */
int far _loadds wld_02_8236(void)
{
    (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x56))) |= 1;
    prfmsg(1345);
    outprf(usrnum);
    return 0;
}
/* 2:8262..828d */
int far _loadds wld_02_8262(void)
{
    (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x56))) &= ~1;
    prfmsg(1346);
    outprf(usrnum);
    return 0;
}
/* 2:828e..82ce */
extern char near abs_03_1f59[];
int far _loadds wld_02_828e(void)
{
    prfmsg(1405, spr(((char far *)MK_FP(_DS,abs_03_1f59)), (*(long far *)((*(unsigned char far * near *)&abs_03_1add)+(0xbe)))));
    outprf(usrnum);
    return 0;
}
/* 2:82cf..832a */
int far _loadds wld_02_82cf(void)
{
    prfmsg(1468, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7e))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x80))));
    outprf(usrnum);
    prfmsg(1469, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    return 0;
}
/* 2:832b..8385 */
int far _loadds wld_02_832b(void)
{
    prfmsg(1401, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x62))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x64))));
    outprf(usrnum);
    prfmsg(1517, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    return 0;
}
/* 2:8386..8567 */
extern char near abs_03_1f5d[];
extern char near abs_03_1f64[];
extern char near abs_03_1f6b[];
extern char near abs_03_1f73[];
extern char near abs_03_1f83[];
int far _loadds wld_02_8386(void)
{
    prfmsg(1402, (*(unsigned char far * near *)&abs_03_1add)+0xc2, (*(unsigned char far * near *)&abs_03_1add)+0xcb, (*(unsigned char far * near *)&abs_03_1add)+0xe8);
    prfmsg(1404, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x72))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x74))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x76))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x78))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7a))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7c))));
    prfmsg(1401, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x62))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x64))));
    prfmsg(1405, spr(((char far *)MK_FP(_DS,abs_03_1f59)), (*(long far *)((*(unsigned char far * near *)&abs_03_1add)+(0xbe)))));
    prfmsg(1403, (*(unsigned char far * near *)&abs_03_1add)+0xda);
    prfmsg(1406, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7e))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x80))));
    prfmsg(1407, (*(unsigned char far * near *)&abs_03_1add)+0x127);
    prfmsg(1408, (*(unsigned char far * near *)&abs_03_1add)+0x113);
    if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>0 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<20) prfmsg(1409, ((char far *)MK_FP(_DS,abs_03_1f5d)));
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>19 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<40) prfmsg(1409, ((char far *)MK_FP(_DS,abs_03_1f64)));
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>39 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<60) prfmsg(1409, ((char far *)MK_FP(_DS,abs_03_1f6b)));
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>59 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<80) prfmsg(1409, ((char far *)MK_FP(_DS,abs_03_1f73)));
    else prfmsg(1409, ((char far *)MK_FP(_DS,abs_03_1f83)));
    prfmsg(1410, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x88))));
    outprf(usrnum);
    prfmsg(1517, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    return 0;
}
