#include "gcomm.h"
#include "majorbbs.h"
#pragma option -k-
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
extern int far imp_usrnum;
extern int far imp_margc;
/* DS:1add is the far record pointer; fields at +32h and +5ah. */
void far wld_02_d09e(void);
void far wld_02_aa09(void);
/* 2:74c8..7505 */
extern char far * near abs_03_1add;
int far _loadds wld_02_74c8(void)
{
    prfmsg(0x4f9, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4fa);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7506..7557 */
int far _loadds wld_02_7506(void)
{
    if (imp_margc == 1) {
        prfmsg(0x4fb, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(0x4fc);
        outprf(imp_usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7558..75a9 */
int far _loadds wld_02_7558(void)
{
    if (imp_margc == 1) {
        prfmsg(0x4fd, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(0x4fe);
        outprf(imp_usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:75aa..75e7 */
int far _loadds wld_02_75aa(void)
{
    prfmsg(0x4ff, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x500);
    outprf(imp_usrnum);
    return 0;
}
/* 2:75e8..7625 */
int far _loadds wld_02_75e8(void)
{
    prfmsg(0x501, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x502);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7626..7663 */
int far _loadds wld_02_7626(void)
{
    prfmsg(0x503, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x504);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7664..76ac */
int far _loadds wld_02_7664(void)
{
    prfmsg(0x505, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(0x506);
    outprf(imp_usrnum);
    return 0;
}
/* 2:76ad..76ea */
int far _loadds wld_02_76ad(void)
{
    prfmsg(0x507, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x508);
    outprf(imp_usrnum);
    return 0;
}
/* 2:76eb..7728 */
int far _loadds wld_02_76eb(void)
{
    prfmsg(0x509, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x50a);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7729..7766 */
int far _loadds wld_02_7729(void)
{
    prfmsg(0x50b, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x50c);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7767..77a4 */
int far _loadds wld_02_7767(void)
{
    prfmsg(0x50d, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x50e);
    outprf(imp_usrnum);
    return 0;
}
/* 2:77a5..77e2 */
int far _loadds wld_02_77a5(void)
{
    prfmsg(0x50f, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x510);
    outprf(imp_usrnum);
    return 0;
}
/* 2:77e3..782b */
int far _loadds wld_02_77e3(void)
{
    prfmsg(0x511, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(0x512);
    outprf(imp_usrnum);
    return 0;
}
/* 2:782c..7869 */
int far _loadds wld_02_782c(void)
{
    prfmsg(0x513, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x514);
    outprf(imp_usrnum);
    return 0;
}
/* 2:786a..78b2 */
int far _loadds wld_02_786a(void)
{
    prfmsg(0x515, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(0x516);
    outprf(imp_usrnum);
    return 0;
}
/* 2:78b3..78f0 */
int far _loadds wld_02_78b3(void)
{
    prfmsg(0x517, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x518);
    outprf(imp_usrnum);
    return 0;
}
/* 2:78f1..7942 */
int far _loadds wld_02_78f1(void)
{
    if (imp_margc == 1) {
        prfmsg(0x519, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(0x51a);
        outprf(imp_usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7943..7980 */
int far _loadds wld_02_7943(void)
{
    prfmsg(0x51b, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x51c);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7981..79be */
int far _loadds wld_02_7981(void)
{
    prfmsg(0x51d, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x51e);
    outprf(imp_usrnum);
    return 0;
}
/* 2:79bf..79fc */
int far _loadds wld_02_79bf(void)
{
    prfmsg(0x51f, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x520);
    outprf(imp_usrnum);
    return 0;
}
/* 2:79fd..7a3a */
int far _loadds wld_02_79fd(void)
{
    prfmsg(0x521, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x522);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7a3b..7a78 */
int far _loadds wld_02_7a3b(void)
{
    prfmsg(0x523, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x524);
    outprf(imp_usrnum);
    return 0;
}
