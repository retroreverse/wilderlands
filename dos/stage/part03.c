#include "gcomm.h"
#include "majorbbs.h"
#include "../WLDMSG.H"
/* WilderLands I, NE 2:4bea..6126. Address-based names are analyst labels.
 * Borland C 3.1: -c -ml -2 -O -W- -DTSC_C.
 * The original handlers omit unnecessary standard stack frames.
 * DSSTR uses Borland C segment-pointer syntax for a DS-relative constant.
 * imp_* declarations preserve the imported far-data ABI without changing common.h.
 * WORD/DWORD offsets and the segment-4 aggregate are instruction-evidenced views.
 * See build/part03/REPORT.md for translation-unit context and verification.
 */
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
extern int far imp_margc;  /* Host argument count */
extern char far * far imp_margv[];
extern int far imp_usrnum;  /* Current user index supplied by the host */
void far wld_02_e505(void);
void far wld_02_e60d(void);
int far wld_02_904b(void);
long far wld_02_e01f(char far *, char far *);
void far wld_02_d492(char far *, char far *);
void far wld_02_d52a(char far *, void (far *)(void), char far *);
extern char near abs_03_1e36[];  /* Data segment 3 at +0x1E36 */
/* Describe the table when the player examines it. */
int far _loadds wld_02_600e(void)
{
    if (imp_margc > 1) {
        wld_02_e505();
        wld_02_e60d();
        if (wld_02_904b() && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e36))))) {
            prfmsg(LTBLE);
            outprf(imp_usrnum);
            return 0;
        }
    }
    return 1;
}
extern char far cb_04_6e70[];
extern char near abs_03_1d6d[];  /* Data segment 3 at +0x1D6D */
extern char near abs_03_1d73[];  /* Data segment 3 at +0x1D73 */
extern char far * near abs_03_1add;  /* Data segment 3 at +0x1ADD */
/* Handle entry into the well in the park. */
int far _loadds wld_02_4f32(void)
{
    wld_02_e505();
    wld_02_e60d();
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d6d)))) && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d73))))) {
        wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(ENTWELL));
        wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_6e70), getmsg(CAMEDWN));
        return 0;
    }
    return 1;
}
extern char far cb_04_ad2a[];
extern char near abs_03_1db8[];  /* Data segment 3 at +0x1DB8 */
extern char near abs_03_1dbd[];  /* Data segment 3 at +0x1DBD */
/* Open the portcullis when the player pulls the lever. */
int far _loadds wld_02_54d6(void)
{
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1db8)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1dbd))))) {
        prfmsg(PORTOPN);
        outprf(imp_usrnum);
        wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(PORTC1));
        wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_ad2a), getmsg(PORTC2));
        return 0;
    }
    return 1;
}
extern char far cb_04_acec[];
/* Handle the courtyard lever that opens the portcullis. */
int far _loadds wld_02_5588(void)
{
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1db8)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1dbd))))) {
        prfmsg(PORTOPN);
        outprf(imp_usrnum);
        wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(PORTC3));
        wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_acec), getmsg(PORTC4));
        return 0;
    }
    return 1;
}
extern char far cb_04_b46e[];
extern char near abs_03_1e16[];  /* Data segment 3 at +0x1E16 */
/* Handle the wall mechanism operated by the tunnel handle. */
int far _loadds wld_02_5ca0(void)
{
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1db8)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e16))))) {
        prfmsg(WALL1);
        outprf(imp_usrnum);
        wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(LSOUTH));
        wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_b46e), getmsg(ENORTH));
        return 0;
    }
    return 1;
}
extern char far cb_04_c106[];
extern char near abs_03_1e1d[];  /* Data segment 3 at +0x1E1D */
extern char near abs_03_1d8e[];  /* Data segment 3 at +0x1D8E */
/* Process a request to climb the tree. */
int far _loadds wld_02_5d52(void)
{
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e1d)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d8e))))) {
        wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(WENTUP));
        wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_c106), getmsg(CAMEUP));
        return 0;
    }
    return 1;
}
extern char far cb_04_c144[];
extern char near abs_03_1e23[];  /* Data segment 3 at +0x1E23 */
/* Process a request to climb the ladder. */
int far _loadds wld_02_5de8(void)
{
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e1d)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e23))))) {
        wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(WENTUP));
        wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_c144), getmsg(CAMEUP));
        return 0;
    }
    return 1;
}
extern char far cb_04_b810[];
extern char near abs_03_1e30[];  /* Data segment 3 at +0x1E30 */
/* Handle a pull on the mansion's chain. */
int far _loadds wld_02_5f5c(void)
{
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1db8)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e30))))) {
        prfmsg(PLCHN);
        outprf(imp_usrnum);
        wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(LEAST));
        wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_b810), getmsg(EWEST));
        return 0;
    }
    return 1;
}
extern char far cb_04_c182[];
extern char near abs_03_1e3c[];  /* Data segment 3 at +0x1E3C */
extern char near abs_03_1d67[];  /* Data segment 3 at +0x1D67 */
/* Handle the movable stone on the porch. */
int far _loadds wld_02_6075(void)
{
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e3c)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d67))))) {
        prfmsg(PSTONE);
        outprf(imp_usrnum);
        wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(LSOUTH));
        wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_c182), getmsg(ENORTH));
        return 0;
    }
    return 1;
}
extern char near abs_03_1d5b[];  /* Data segment 3 at +0x1D5B */
extern char near abs_03_1d61[];  /* Data segment 3 at +0x1D61 */
/* Describe altar 4 and check the stone offered by the player. */
int far _loadds wld_02_4bea(void)
{
    if (imp_margc > 1) {
        wld_02_e505();
        wld_02_e60d();
        if (wld_02_904b() && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d5b))))) {
            prfmsg(ALTAR4);
            outprf(imp_usrnum);
            return 0;
        }
        if (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d61)))) && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d67)))) && (*(int far *)((*(char far * near *)&abs_03_1add) + (0x88))) == 1) {
            if (wld_02_e01f((*(char far * near *)&abs_03_1add), imp_margv[1])) {
                if ((*(int far *)((*(char far * near *)&abs_03_1add) + (0x101))) == 4) {
                    prfmsg(SOLVED);
                    outprf(imp_usrnum);
                    (*(int far *)((*(char far * near *)&abs_03_1add) + (0x88)))++;
                    return 0;
                }
                prfmsg(WRNGALT);
                outprf(imp_usrnum);
                return 0;
            }
            prfmsg(NOSTONE);
            outprf(imp_usrnum);
            return 0;
        }
    }
    return 1;
}
/* Describe altar 5 and check the stone offered by the player. */
int far _loadds wld_02_4d02(void)
{
    if (imp_margc > 1) {
        wld_02_e505();
        wld_02_e60d();
        if (wld_02_904b() && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d5b))))) {
            prfmsg(ALTAR5);
            outprf(imp_usrnum);
            return 0;
        }
        if (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d61)))) && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d67)))) && (*(int far *)((*(char far * near *)&abs_03_1add) + (0x88))) == 1) {
            if (wld_02_e01f((*(char far * near *)&abs_03_1add), imp_margv[1])) {
                if ((*(int far *)((*(char far * near *)&abs_03_1add) + (0x101))) == 1) {
                    prfmsg(SOLVED);
                    outprf(imp_usrnum);
                    (*(int far *)((*(char far * near *)&abs_03_1add) + (0x88)))++;
                    return 0;
                }
                prfmsg(WRNGALT);
                outprf(imp_usrnum);
                return 0;
            }
            prfmsg(NOSTONE);
            outprf(imp_usrnum);
            return 0;
        }
    }
    return 1;
}
/* Describe altar 6 and check the stone offered by the player. */
int far _loadds wld_02_4e1a(void)
{
    if (imp_margc > 1) {
        wld_02_e505();
        wld_02_e60d();
        if (wld_02_904b() && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d5b))))) {
            prfmsg(ALTAR6);
            outprf(imp_usrnum);
            return 0;
        }
        if (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d61)))) && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d67)))) && (*(int far *)((*(char far * near *)&abs_03_1add) + (0x88))) == 1) {
            if (wld_02_e01f((*(char far * near *)&abs_03_1add), imp_margv[1])) {
                if ((*(int far *)((*(char far * near *)&abs_03_1add) + (0x101))) == 6) {
                    prfmsg(SOLVED);
                    outprf(imp_usrnum);
                    (*(int far *)((*(char far * near *)&abs_03_1add) + (0x88)))++;
                    return 0;
                }
                prfmsg(WRNGALT);
                outprf(imp_usrnum);
                return 0;
            }
            prfmsg(NOSTONE);
            outprf(imp_usrnum);
            return 0;
        }
    }
    return 1;
}
void far wld_02_d09e(void);
int far wld_02_445e(long);
int far wld_02_4411(int, int);
void far wld_02_44dc(long);
void far wld_02_4581(long);
void far wld_02_45f1(int);
void far wld_02_2710(int);
extern char far cb_04_8898[];
extern char far cb_04_8192[];
extern char far cb_04_b186[];
extern char far cb_04_b2fa[];
extern struct { char pad[8]; int state; } far * far imp_usrptr;
extern char near abs_03_1d83[];  /* Data segment 3 at +0x1D83 */
extern char near abs_03_1d88[];  /* Data segment 3 at +0x1D88 */
/* Present the door riddle and check the player's answer. */
int far _loadds wld_02_5118(void)
{
    wld_02_e505();
    wld_02_e60d();
    if (imp_margc == 2) {
        if (wld_02_904b() && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d83))))) {
            prfmsg(RIDDLE); outprf(imp_usrnum); return 0;
        }
        if (sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d88)))) || sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d8e))))) {
            prfmsg(UFIND); outprf(imp_usrnum);
            wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(TELPRT1));
            wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_8898), getmsg(TELPRT));
            return 0;
        }
    }
    return 1;
}
extern char near abs_03_1d93[];  /* Data segment 3 at +0x1D93 */
extern char near abs_03_1d97[];  /* Data segment 3 at +0x1D97 */
extern char near abs_03_1d9c[];  /* Data segment 3 at +0x1D9C */
/* Respond when the player tries to take the broadsword. */
int far _loadds wld_02_5219(void)
{
    wld_02_e505();
    wld_02_e60d();
    if (imp_margc == 2) {
        if (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d93)))) ||
            (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d97)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d9c)))))) {
        }
        prfmsg(DISTURB); outprf(imp_usrnum); return 0;
    }
    return 1;
}
extern char near abs_03_1c33[];  /* Data segment 3 at +0x1C33 */
extern char near abs_03_1da7[];  /* Data segment 3 at +0x1DA7 */
/* Process a ticket purchase aboard the ship. */
int far _loadds wld_02_52b3(void)
{
    wld_02_e505();
    wld_02_e60d();
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1c33)))) && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1da7))))) {
        if (wld_02_445e(20L)) {
            (*(int far *)((*(char far * near *)&abs_03_1add) + (0x7e))) = (*(int far *)((*(char far * near *)&abs_03_1add) + (0x7e))) - 20;
            if (wld_02_4411(2,1) == 1) prfmsg(BUYTCKT1);
            else prfmsg(BUYTCKT2);
            prfmsg(HITENTR); outprf(imp_usrnum);
            imp_usrptr->state = 14;
            return 0;
        }
        prfmsg(SHIP1); outprf(imp_usrnum); return 0;
    }
    return 1;
}
extern char near abs_03_1dae[];  /* Data segment 3 at +0x1DAE */
extern char near abs_03_1bb4[];  /* Data segment 3 at +0x1BB4 */
extern char near abs_03_1db3[];  /* Data segment 3 at +0x1DB3 */
/* Handle prayer and inspection of the ring altar. */
int far _loadds wld_02_53a4(void)
{
    if (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1dae))))) {
        prfmsg(ISPRAY, (*(char far * near *)&abs_03_1add)+0x1e); wld_02_d09e();
        if (sameto((*(char far * near *)&abs_03_1add)+0xda, ((char far *)((void _seg *)_DS + (void near *)(abs_03_1bb4))))) return 1;
        prfmsg(RINGPRAY, (*(char far * near *)&abs_03_1add)+0xda); outprf(imp_usrnum);
        wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(TELPRT1));
        wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_8192), getmsg(ENTR2));
        return 0;
    }
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1db3)))) && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d5b))))) {
        prfmsg(RINGALT); outprf(imp_usrnum); return 0;
    }
    return 1;
}
extern char near abs_03_1dc3[];  /* Data segment 3 at +0x1DC3 */
extern char near abs_03_1dc6[];  /* Data segment 3 at +0x1DC6 */
extern char near abs_03_1dce[];  /* Data segment 3 at +0x1DCE */
/* Describe the picture or let the player enter the passage. */
int far _loadds wld_02_563a(void)
{
    wld_02_e505(); wld_02_e60d();
    if (imp_margc == 2) {
        if (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1dc3)))) ||
            (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d6d)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1dc6)))))) {
            prfmsg(ENTPASS); outprf(imp_usrnum);
            wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(PICTUR1));
            wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_b186), getmsg(PICTUR2));
            return 0;
        }
        if (wld_02_904b() && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1dce))))) {
            prfmsg(SEEPICT); outprf(imp_usrnum);
            prfmsg(PICTEXMN, (*(char far * near *)&abs_03_1add)+0x1e); wld_02_d09e();
        }
    }
    return 1;
}
extern char near abs_03_1dfc[];  /* Data segment 3 at +0x1DFC */
extern char near abs_03_1e02[];  /* Data segment 3 at +0x1E02 */
extern char near abs_03_1e08[];  /* Data segment 3 at +0x1E08 */
/* Apply the effect of drinking from the fountain. */
int far _loadds wld_02_5aab(void)
{
    if (imp_margc > 1) {
        wld_02_e505(); wld_02_e60d();
        if (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1dfc)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e02))))) {
            if (wld_02_4411(10,1) < 7) {
                wld_02_45f1(35);
                prfmsg(DRNKF1); outprf(imp_usrnum);
                prfmsg(DRNKF3, (*(char far * near *)&abs_03_1add)+0x1e); wld_02_d09e(); return 0;
            }
            wld_02_2710(30);
            prfmsg(DRNKF2); outprf(imp_usrnum);
            prfmsg(DRNKF3, (*(char far * near *)&abs_03_1add)+0x1e); wld_02_d09e(); return 0;
        }
        if (wld_02_904b() && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e08))))) {
            prfmsg(LKFNT); outprf(imp_usrnum);
            prfmsg(LKFNT1, (*(char far * near *)&abs_03_1add)+0x1e); wld_02_d09e(); return 0;
        }
    }
    return 1;
}
extern char near abs_03_1e11[];  /* Data segment 3 at +0x1E11 */
/* Respond to the player's examination of the stone head. */
int far _loadds wld_02_5bba(void)
{
    if (imp_margc > 1) {
        wld_02_e505(); wld_02_e60d();
        if (sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d67)))) || sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e11))))) {
            if ((*(int far *)((*(char far * near *)&abs_03_1add) + (0x88))) > 12) {
                prfmsg(STONE2); outprf(imp_usrnum);
                wld_02_d492((*(char far * near *)&abs_03_1add), getmsg(TELPRT1));
                wld_02_d52a((*(char far * near *)&abs_03_1add), ((void (far *)(void))cb_04_b2fa), getmsg(TELPRT));
                return 0;
            }
            prfmsg(STONE1); outprf(imp_usrnum); return 0;
        }
    }
    return 1;
}
extern char near abs_03_1e2a[];  /* Data segment 3 at +0x1E2A */
/* Allow the player to examine or take the torch. */
int far _loadds wld_02_5e7e(void)
{
    if (imp_margc > 1) {
        wld_02_e505(); wld_02_e60d();
        if (wld_02_904b() && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e2a))))) {
            prfmsg(LTORCH); outprf(imp_usrnum); return 0;
        }
        if (sameto(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d93)))) && sameto(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1e2a))))) {
            prfmsg(TTORCH); outprf(imp_usrnum);
            prfmsg(GETTOR, (*(char far * near *)&abs_03_1add)+0x1e); wld_02_d09e(); return 0;
        }
    }
    return 1;
}
extern char near abs_03_1d78[];  /* Data segment 3 at +0x1D78 */
extern char near abs_03_1d7d[];  /* Data segment 3 at +0x1D7D */
/* Play the slot machine and settle the wager in gold. */
int far _loadds wld_02_4fd2(void)
{
    int first, third, won;
    register int second;
    register unsigned int prize;
    wld_02_e505(); wld_02_e60d();
    if (imp_margc == 2 && sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d78)))) && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d7d))))) {
        if (wld_02_445e(5L)) {
            won = 1;
            first = wld_02_4411(9,1);
            second = wld_02_4411(9,1);
            third = wld_02_4411(9,1);
            prfmsg(SLOTS, first, second, third); outprf(imp_usrnum);
            if (first == second && second == third) prize = 40;
            else if (second == third || first == second) prize = 10;
            else {
                won = 0; wld_02_44dc(5L); prfmsg(LSTGLD);
            }
            if (won == 1) {
                prfmsg(WONGLD, prize); wld_02_4581((long)prize);
            }
            outprf(imp_usrnum); return 0;
        }
        prfmsg(NOGOLD); outprf(imp_usrnum); return 0;
    }
    return 1;
}
extern struct {
    char prefix[0xb27e];
    char text[38];
    char chars[6];
    int words[6];
    int count;
} far data04;
extern char far data_04_b27e[];
extern int far data_03_1451;
extern long far data_03_1a5f;
void far wld_02_d1d6(char far *);
void far wld_02_e271(long, long far *);
extern char near abs_03_1dd6[];  /* Data segment 3 at +0x1DD6 */
extern char near abs_03_1ddc[];  /* Data segment 3 at +0x1DDC */
extern char near abs_03_1de0[];  /* Data segment 3 at +0x1DE0 */
extern char near abs_03_1de5[];  /* Data segment 3 at +0x1DE5 */
extern char near abs_03_1dee[];  /* Data segment 3 at +0x1DEE */
/* Check the offering placed on the altar's prongs. */
int far _loadds wld_02_5771(void)
{
    wld_02_e505(); wld_02_e60d();
    if (imp_margc == 3 && (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1dd6)))) || sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1ddc)))))) {
        if (sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1de0))))) {
            if (!(sameto(imp_margv[2], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1de5)))) || sameto(imp_margv[2], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d5b)))) || sameto(imp_margv[2], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1dee)))))) return 1;
                if (wld_02_e01f((*(char far * near *)&abs_03_1add), imp_margv[1])) {
                    prfmsg(OFFRTUSK); outprf(imp_usrnum);
                    prfmsg(OFFROTH, (*(char far * near *)&abs_03_1add)+0x1e); wld_02_d09e();
                    if (data04.count < 1) {
                        prfmsg(DEMONENT);
                        wld_02_d1d6(data_04_b27e);
                        data04.chars[data04.count++] = '/';
                        data04.words[data04.count-1] = data_03_1451;
                    }
                    return 0;
                }
                prfmsg(NOTUSK); outprf(imp_usrnum); return 0;
        }
        prfmsg(OFFRWHAT); outprf(imp_usrnum); return 0;
    }
    return 1;
}
extern char near abs_03_1df5[];  /* Data segment 3 at +0x1DF5 */
/* Resolve the player's attempt to offer a scroll. */
int far _loadds wld_02_5936(void)
{
    if (imp_margc > 1) {
        wld_02_e505(); wld_02_e60d();
        if (sameas(imp_margv[0], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1d61)))) && sameas(imp_margv[1], ((char far *)((void _seg *)_DS + (void near *)(abs_03_1df5))))) {
            if (wld_02_e01f((*(char far * near *)&abs_03_1add), imp_margv[1])) {
                if ((*(long far *)((*(char far * near *)&abs_03_1add) + (0xba))) & 0x8000L) {
                    prfmsg(NHAPP); outprf(imp_usrnum);
                    prfmsg(NHAPP1, (*(char far * near *)&abs_03_1add)+0x1e); wld_02_d09e();
                    return 1;
                }
                wld_02_e271((*(long far *)((*(char far * near *)&abs_03_1add) + (0x5e))), &data_03_1a5f);
                prfmsg(SCRLDRP, data_03_1a5f); outprf(imp_usrnum);
                prfmsg(SCRLDP1, (*(char far * near *)&abs_03_1add)+0x1e, imp_margv[1]); wld_02_d09e();
                (*(long far *)((*(char far * near *)&abs_03_1add) + (0xba))) |= 0x8000L;
                return 0;
            }
            prfmsg(NOSCROLL); outprf(imp_usrnum); return 0;
        }
    }
    return 1;
}
