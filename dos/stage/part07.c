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
typedef struct wld_record_opaque { unsigned char bytes[0x13b]; } WLD_RECORD_OPAQUE;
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
    prfmsg(0x525, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x526);
    outprf(usrnum);
    return 0;
}
/* 2:7ab7..7af4 */
int far _loadds wld_02_7ab7(void)
{
    prfmsg(0x527, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x528);
    outprf(usrnum);
    return 0;
}
/* 2:7af5..7b32 */
int far _loadds wld_02_7af5(void)
{
    prfmsg(0x529, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x52a);
    outprf(usrnum);
    return 0;
}
/* 2:7b33..7b70 */
int far _loadds wld_02_7b33(void)
{
    prfmsg(0x52b, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x52c);
    outprf(usrnum);
    return 0;
}
/* 2:7b71..7bae */
int far _loadds wld_02_7b71(void)
{
    prfmsg(0x52d, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x52e);
    outprf(usrnum);
    return 0;
}
/* 2:7baf..7bec */
int far _loadds wld_02_7baf(void)
{
    prfmsg(0x52f, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x530);
    outprf(usrnum);
    return 0;
}
/* 2:7bed..7c3e */
int far _loadds wld_02_7bed(void)
{
    if (margc == 1) {
    prfmsg(0x531, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x532);
    outprf(usrnum);
    } else {
        wld_02_ac38();
    }
    return 0;
}
/* 2:7c3f..7c7c */
int far _loadds wld_02_7c3f(void)
{
    prfmsg(0x533, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x534);
    outprf(usrnum);
    return 0;
}
/* 2:7c7d..7cc5 */
int far _loadds wld_02_7c7d(void)
{
    prfmsg(0x535, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    prfmsg(0x536);
    outprf(usrnum);
    return 0;
}
/* 2:7cc6..7d03 */
int far _loadds wld_02_7cc6(void)
{
    prfmsg(0x537, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x538);
    outprf(usrnum);
    return 0;
}
/* 2:7d04..7d41 */
int far _loadds wld_02_7d04(void)
{
    prfmsg(0x539, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x53a);
    outprf(usrnum);
    return 0;
}
/* 2:7d42..7d8a */
int far _loadds wld_02_7d42(void)
{
    prfmsg(0x53b, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    prfmsg(0x53c);
    outprf(usrnum);
    return 0;
}
/* 2:7d8b..7ddc */
int far _loadds wld_02_7d8b(void)
{
    if (margc == 1) {
    prfmsg(0x53d, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x53e);
    outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7ddd..7e1a */
int far _loadds wld_02_7ddd(void)
{
    prfmsg(0x53f, (*(unsigned char far * near *)&abs_03_1add)+0x32);
    wld_02_d09e();
    prfmsg(0x540);
    outprf(usrnum);
    return 0;
}
/* 2:7e1b..7e81 */
int far _loadds wld_02_7e1b(void)
{
    if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==5) prfmsg(0x3b5);
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==3) prfmsg(0x3b6);
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==6) prfmsg(0x3b7);
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x101)))==1) prfmsg(0x3b8);
    else prfmsg(0x3b9);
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
    if (margc < 2) { prfmsg(0x19); outprf(usrnum); }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1eb7)))) {
            prfmsg(0x1a);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ebe)))) {
            prfmsg(0x23);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ec3)))) {
            prfmsg(0x2e);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1eca)))) {
            prfmsg(0x25);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ed2)))) {
            prfmsg(0x26);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ed9)))) {
            prfmsg(0x1b);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ee2)))) {
            prfmsg(0x22);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ee8)))) {
            prfmsg(0x2b);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1eee)))) {
            prfmsg(0x1f);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1ef3)))) {
            prfmsg(0x16);
            outprf(usrnum);
            usrptr->substt = 4;
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1efb)))) {
            prfmsg(0x1c);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1d0e)))) {
            prfmsg(0x2d);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f00)))) {
            prfmsg(0x24);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f08)))) {
            prfmsg(0x30);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f0d)))) {
            prfmsg(0x28);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f16)))) {
            prfmsg(0x1d);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f1d)))) {
            prfmsg(0x2a);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f24)))) {
            prfmsg(0x21);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f2a)))) {
            prfmsg(0x1e);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f31)))) {
            prfmsg(0x2c);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f3a)))) {
            prfmsg(0x27);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f40)))) {
            prfmsg(0x2f);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f49)))) {
            prfmsg(0x29);
            outprf(usrnum);
        }
        else if (sameas(margv[1], ((char far *)MK_FP(_DS,abs_03_1f51)))) {
            prfmsg(0x20);
            outprf(usrnum);
        }
        else { prfmsg(0x19); outprf(usrnum); }
    return 0;
}
/* 2:8236..8261 */
int far _loadds wld_02_8236(void)
{
    (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x56))) |= 1;
    prfmsg(0x541);
    outprf(usrnum);
    return 0;
}
/* 2:8262..828d */
int far _loadds wld_02_8262(void)
{
    (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x56))) &= ~1;
    prfmsg(0x542);
    outprf(usrnum);
    return 0;
}
/* 2:828e..82ce */
extern char near abs_03_1f59[];
int far _loadds wld_02_828e(void)
{
    prfmsg(0x57d, spr(((char far *)MK_FP(_DS,abs_03_1f59)), (*(long far *)((*(unsigned char far * near *)&abs_03_1add)+(0xbe)))));
    outprf(usrnum);
    return 0;
}
/* 2:82cf..832a */
int far _loadds wld_02_82cf(void)
{
    prfmsg(0x5bc, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7e))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x80))));
    outprf(usrnum);
    prfmsg(0x5bd, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    return 0;
}
/* 2:832b..8385 */
int far _loadds wld_02_832b(void)
{
    prfmsg(0x579, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x62))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x64))));
    outprf(usrnum);
    prfmsg(0x5ed, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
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
    prfmsg(0x57a, (*(unsigned char far * near *)&abs_03_1add)+0xc2, (*(unsigned char far * near *)&abs_03_1add)+0xcb, (*(unsigned char far * near *)&abs_03_1add)+0xe8);
    prfmsg(0x57c, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x72))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x74))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x76))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x78))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7a))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7c))));
    prfmsg(0x579, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x62))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x64))));
    prfmsg(0x57d, spr(((char far *)MK_FP(_DS,abs_03_1f59)), (*(long far *)((*(unsigned char far * near *)&abs_03_1add)+(0xbe)))));
    prfmsg(0x57b, (*(unsigned char far * near *)&abs_03_1add)+0xda);
    prfmsg(0x57e, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x7e))), (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x80))));
    prfmsg(0x57f, (*(unsigned char far * near *)&abs_03_1add)+0x127);
    prfmsg(0x580, (*(unsigned char far * near *)&abs_03_1add)+0x113);
    if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>0 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<20) prfmsg(0x581, ((char far *)MK_FP(_DS,abs_03_1f5d)));
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>19 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<40) prfmsg(0x581, ((char far *)MK_FP(_DS,abs_03_1f64)));
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>39 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<60) prfmsg(0x581, ((char far *)MK_FP(_DS,abs_03_1f6b)));
    else if ((*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))>59 && (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x86)))<80) prfmsg(0x581, ((char far *)MK_FP(_DS,abs_03_1f73)));
    else prfmsg(0x581, ((char far *)MK_FP(_DS,abs_03_1f83)));
    prfmsg(0x582, (*(int far *)((*(unsigned char far * near *)&abs_03_1add)+(0x88))));
    outprf(usrnum);
    prfmsg(0x5ed, (*(unsigned char far * near *)&abs_03_1add)+0x32, (*(unsigned char far * near *)&abs_03_1add)+0x5a);
    wld_02_d09e();
    return 0;
}
