#include "../WLDMSG.H"

#pragma option -k-
/* Reconstructed segment 2:6eaf..74c7. Address names are analyst labels. */
/* SDK ABI: imported data uses far addressing in the original DLL. */
extern int far usrnum;  /* Current host channel */
extern int far margc;  /* Number of parsed command words */
void far prfmsg(int msg, ...);
void far outprf(int chan);
void far wld_02_d09e(void);
void far wld_02_aa09(void);
/* 2:6eaf..6ef7; complete return-terminated function. */
extern char far * near abs_03_1add;  /* Data segment 3 at +0x1ADD */
/* Announce "applaud" to the room and send the actor a separate reply. */
int far _loadds wld_02_6eaf(void)
{
    prfmsg(WLDAP1, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(WLDAP2);
    outprf(usrnum);
    return 0;
}
/* 2:6ef8..6f35; complete return-terminated function. */
/* Announce "giggle" to the room and send the actor a separate reply. */
int far _loadds wld_02_6ef8(void)
{
    prfmsg(WLDGI1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDGI2);
    outprf(usrnum);
    return 0;
}
/* 2:6f36..6f73; complete return-terminated function. */
/* Announce "jump" to the room and send the actor a separate reply. */
int far _loadds wld_02_6f36(void)
{
    prfmsg(WLDJM1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDJM2);
    outprf(usrnum);
    return 0;
}
/* 2:6f74..6fb1; complete return-terminated function. */
/* Announce "laugh" to the room and send the actor a separate reply. */
int far _loadds wld_02_6f74(void)
{
    prfmsg(WLDLG1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDLG2);
    outprf(usrnum);
    return 0;
}
/* 2:6fb2..6ffa; complete return-terminated function. */
/* Announce "shrug" to the room and send the actor a separate reply. */
int far _loadds wld_02_6fb2(void)
{
    prfmsg(WLDSH1, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(WLDSH2);
    outprf(usrnum);
    return 0;
}
/* 2:6ffb..7038; complete return-terminated function. */
/* Announce "lie" to the room and send the actor a separate reply. */
int far _loadds wld_02_6ffb(void)
{
    prfmsg(WLDLI1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDLI2);
    outprf(usrnum);
    return 0;
}
/* 2:7039..7076; complete return-terminated function. */
/* Announce "choke" to the room and send the actor a separate reply. */
int far _loadds wld_02_7039(void)
{
    prfmsg(WLDWH1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDWH2);
    outprf(usrnum);
    return 0;
}
/* 2:7077..70b4; complete return-terminated function. */
/* Announce "sit" to the room and send the actor a separate reply. */
int far _loadds wld_02_7077(void)
{
    prfmsg(WLDSI1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDSI2);
    outprf(usrnum);
    return 0;
}
/* 2:70b5..70fd; complete return-terminated function. */
/* Announce "grovel" to the room and send the actor a separate reply. */
int far _loadds wld_02_70b5(void)
{
    prfmsg(WLDGRV1, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(WLDGRV2);
    outprf(usrnum);
    return 0;
}
/* 2:70fe..713b; complete return-terminated function. */
/* Announce "sneer" to the room and send the actor a separate reply. */
int far _loadds wld_02_70fe(void)
{
    prfmsg(WLDSNR1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDSNR2);
    outprf(usrnum);
    return 0;
}
/* 2:713c..7179; complete return-terminated function. */
/* Announce "cackle" to the room and send the actor a separate reply. */
int far _loadds wld_02_713c(void)
{
    prfmsg(WLDCAC1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDCAC2);
    outprf(usrnum);
    return 0;
}
/* 2:717a..71d6; complete return-terminated function. */
/* Announce "curse" to the room and send the actor a separate reply. */
int far _loadds wld_02_717a(void)
{
    if (margc == 1) {
        prfmsg(WLDSWE1, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
        wld_02_d09e();
        prfmsg(WLDSWE2);
        outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:71d7..7228; complete return-terminated function. */
/* Announce "chortle" to the room and send the actor a separate reply. */
int far _loadds wld_02_71d7(void)
{
    if (margc == 1) {
        prfmsg(WLDCHO1, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(WLDCHO2);
        outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7229..727a; complete return-terminated function. */
/* Announce "beg" to the room and send the actor a separate reply. */
int far _loadds wld_02_7229(void)
{
    if (margc == 1) {
        prfmsg(WLDBEG1, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(WLDBEG2);
        outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:727b..72cc; complete return-terminated function. */
/* Announce "cheer" to the room and send the actor a separate reply. */
int far _loadds wld_02_727b(void)
{
    if (margc == 1) {
        prfmsg(WLDCHR1, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(WLDCHR2);
        outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:72cd..730a; complete return-terminated function. */
/* Announce "blush" to the room and send the actor a separate reply. */
int far _loadds wld_02_72cd(void)
{
    prfmsg(WLDBLU1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDBLU2);
    outprf(usrnum);
    return 0;
}
/* 2:730b..7348; complete return-terminated function. */
/* Announce "gasp" to the room and send the actor a separate reply. */
int far _loadds wld_02_730b(void)
{
    prfmsg(WLDGAS1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDGAS2);
    outprf(usrnum);
    return 0;
}
/* 2:7349..7386; complete return-terminated function. */
/* Announce "cower" to the room and send the actor a separate reply. */
int far _loadds wld_02_7349(void)
{
    prfmsg(WLDCOW1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDCOW2);
    outprf(usrnum);
    return 0;
}
/* 2:7387..73c4; complete return-terminated function. */
/* Announce "bow" to the room and send the actor a separate reply. */
int far _loadds wld_02_7387(void)
{
    prfmsg(WLDBOW1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDBOW2);
    outprf(usrnum);
    return 0;
}
/* 2:73c5..740d; complete return-terminated function. */
/* Announce "smirk" to the room and send the actor a separate reply. */
int far _loadds wld_02_73c5(void)
{
    prfmsg(WLDSMK1, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(WLDSMK2);
    outprf(usrnum);
    return 0;
}
/* 2:740e..744b; complete return-terminated function. */
/* Announce "chivalry" to the room and send the actor a separate reply. */
int far _loadds wld_02_740e(void)
{
    prfmsg(WLDCHV1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDCHV2);
    outprf(usrnum);
    return 0;
}
/* 2:744c..7489; complete return-terminated function. */
/* Announce "boo" to the room and send the actor a separate reply. */
int far _loadds wld_02_744c(void)
{
    prfmsg(WLDBOO1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDBOO2);
    outprf(usrnum);
    return 0;
}
/* 2:748a..74c7; complete return-terminated function. */
/* Announce "hiss" to the room and send the actor a separate reply. */
int far _loadds wld_02_748a(void)
{
    prfmsg(WLDHIS1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(WLDHIS2);
    outprf(usrnum);
    return 0;
}
