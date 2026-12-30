
#pragma option -k-
/* Reconstructed segment 2:6eaf..74c7. Address names are analyst labels. */
/* SDK ABI: imported data uses far addressing in the original DLL. */
extern int far usrnum;
extern int far margc;
void far prfmsg(int msg, ...);
void far outprf(int chan);
void far wld_02_d09e(void);
void far wld_02_aa09(void);
/* 2:6eaf..6ef7; complete return-terminated function. */
extern char far * near abs_03_1add;
int far _loadds wld_02_6eaf(void)
{
    prfmsg(0x4cb, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(0x4cc);
    outprf(usrnum);
    return 0;
}
/* 2:6ef8..6f35; complete return-terminated function. */
int far _loadds wld_02_6ef8(void)
{
    prfmsg(0x4cd, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4ce);
    outprf(usrnum);
    return 0;
}
/* 2:6f36..6f73; complete return-terminated function. */
int far _loadds wld_02_6f36(void)
{
    prfmsg(0x4cf, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4d0);
    outprf(usrnum);
    return 0;
}
/* 2:6f74..6fb1; complete return-terminated function. */
int far _loadds wld_02_6f74(void)
{
    prfmsg(0x4d1, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4d2);
    outprf(usrnum);
    return 0;
}
/* 2:6fb2..6ffa; complete return-terminated function. */
int far _loadds wld_02_6fb2(void)
{
    prfmsg(0x4d3, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(0x4d4);
    outprf(usrnum);
    return 0;
}
/* 2:6ffb..7038; complete return-terminated function. */
int far _loadds wld_02_6ffb(void)
{
    prfmsg(0x4d5, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4d6);
    outprf(usrnum);
    return 0;
}
/* 2:7039..7076; complete return-terminated function. */
int far _loadds wld_02_7039(void)
{
    prfmsg(0x4d7, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4d8);
    outprf(usrnum);
    return 0;
}
/* 2:7077..70b4; complete return-terminated function. */
int far _loadds wld_02_7077(void)
{
    prfmsg(0x4d9, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4da);
    outprf(usrnum);
    return 0;
}
/* 2:70b5..70fd; complete return-terminated function. */
int far _loadds wld_02_70b5(void)
{
    prfmsg(0x4db, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(0x4dc);
    outprf(usrnum);
    return 0;
}
/* 2:70fe..713b; complete return-terminated function. */
int far _loadds wld_02_70fe(void)
{
    prfmsg(0x4dd, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4de);
    outprf(usrnum);
    return 0;
}
/* 2:713c..7179; complete return-terminated function. */
int far _loadds wld_02_713c(void)
{
    prfmsg(0x4df, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4e0);
    outprf(usrnum);
    return 0;
}
/* 2:717a..71d6; complete return-terminated function. */
int far _loadds wld_02_717a(void)
{
    if (margc == 1) {
        prfmsg(0x4e1, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
        wld_02_d09e();
        prfmsg(0x4e2);
        outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:71d7..7228; complete return-terminated function. */
int far _loadds wld_02_71d7(void)
{
    if (margc == 1) {
        prfmsg(0x4e3, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(0x4e4);
        outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7229..727a; complete return-terminated function. */
int far _loadds wld_02_7229(void)
{
    if (margc == 1) {
        prfmsg(0x4e5, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(0x4e6);
        outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:727b..72cc; complete return-terminated function. */
int far _loadds wld_02_727b(void)
{
    if (margc == 1) {
        prfmsg(0x4e7, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(0x4e8);
        outprf(usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:72cd..730a; complete return-terminated function. */
int far _loadds wld_02_72cd(void)
{
    prfmsg(0x4e9, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4ea);
    outprf(usrnum);
    return 0;
}
/* 2:730b..7348; complete return-terminated function. */
int far _loadds wld_02_730b(void)
{
    prfmsg(0x4eb, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4ec);
    outprf(usrnum);
    return 0;
}
/* 2:7349..7386; complete return-terminated function. */
int far _loadds wld_02_7349(void)
{
    prfmsg(0x4ed, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4ee);
    outprf(usrnum);
    return 0;
}
/* 2:7387..73c4; complete return-terminated function. */
int far _loadds wld_02_7387(void)
{
    prfmsg(0x4ef, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4f0);
    outprf(usrnum);
    return 0;
}
/* 2:73c5..740d; complete return-terminated function. */
int far _loadds wld_02_73c5(void)
{
    prfmsg(0x4f1, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(0x4f2);
    outprf(usrnum);
    return 0;
}
/* 2:740e..744b; complete return-terminated function. */
int far _loadds wld_02_740e(void)
{
    prfmsg(0x4f3, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4f4);
    outprf(usrnum);
    return 0;
}
/* 2:744c..7489; complete return-terminated function. */
int far _loadds wld_02_744c(void)
{
    prfmsg(0x4f5, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4f6);
    outprf(usrnum);
    return 0;
}
/* 2:748a..74c7; complete return-terminated function. */
int far _loadds wld_02_748a(void)
{
    prfmsg(0x4f7, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(0x4f8);
    outprf(usrnum);
    return 0;
}
