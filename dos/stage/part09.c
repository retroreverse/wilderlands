#include "gcomm.h"
#include "majorbbs.h"
#include <dos.h>
#include "../WLDMSG.H"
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
extern int far margc;  /* Number of parsed command words */
extern int far pfnlvl;
extern char * far margv[];  /* Parsed command words */
extern int far usrnum;  /* Current host channel */
#pragma option -k-
/* Address-based partial record views, supported by the instruction offsets. */
#pragma option -a-
typedef struct { char a[0x32]; char name[0x34]; int value66; char b[4]; int value6c; int value6e; char c[0x4a]; unsigned long flags; char d[0x43]; int value101; } P09_RECORD;
void far wld_02_d09e(void);
void far wld_02_d492(P09_RECORD far *,char far *);
void far wld_02_d52a(P09_RECORD far *,char far *,char far *);
extern P09_RECORD far * near abs_03_1add;
/* Activate amulet first effect. */
int far _loadds wld_02_98c3(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(LIG1); outprf(usrnum); prfmsg(LIG2,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(UGTALP); outprf(usrnum); prfmsg(OGTALP,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); (*(P09_RECORD far * near *)&abs_03_1add)->value6c=60; (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x80L; } return 0;
}
/* Announce "uneektu" to the room and send the actor a separate reply. */
int far _loadds wld_02_995d(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value101==3) { prfmsg(BALLS1); outprf(usrnum); prfmsg(BALLS2,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(CNTCAST); outprf(usrnum); } return 0;
}
/* Apply the effect of the golden ring. */
int far _loadds wld_02_99c2(void) {
 prfmsg(COLRIN); outprf(usrnum); prfmsg(COLRINO,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); return 0;
}
/* Activate amulet second effect. */
int far _loadds wld_02_9a5f(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(ICE1); outprf(usrnum); prfmsg(ICE2,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(UGTALP); outprf(usrnum); prfmsg(OGTALP,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); (*(P09_RECORD far * near *)&abs_03_1add)->value6c=60; (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x40L; } return 0;
}
/* Set the delay before the player can act again. */
void far _loadds wld_02_a9b6(int value) { (*(P09_RECORD far * near *)&abs_03_1add)->value66=value; }
/* Notify the room that the player cannot cast yet. */
void far _loadds wld_02_a9cd(void) { prfmsg(NOCAST,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); prfmsg(NOPOWR); outprf(usrnum); }
/* Activate medallion effect. */
int far _loadds wld_02_9e15(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(MEDAL1); outprf(usrnum); prfmsg(MEDAL2,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(UGTMDP); outprf(usrnum); prfmsg(OGTMDP,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e();
 (*(P09_RECORD far * near *)&abs_03_1add)->value6c=90;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x80L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x20L;
 } return 0;
}
/* Activate darken effect. */
int far _loadds wld_02_9ebf(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(THKSTF1); outprf(usrnum); prfmsg(THKSTF2,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(UGTSTP); outprf(usrnum); prfmsg(OGTSTP,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e();
 (*(P09_RECORD far * near *)&abs_03_1add)->value6c=200;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x80L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x20L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x40L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x100L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x200L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x80000L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x40000L;
 } return 0;
}
/* Activate pendant effect. */
int far _loadds wld_02_9fbc(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(PEND1); outprf(usrnum); prfmsg(PEND2,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(PENSEY); outprf(usrnum); prfmsg(PENSEO,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e();
 (*(P09_RECORD far * near *)&abs_03_1add)->value6e=120;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x2L;
 } return 0;
}
/* Apply the effect of the charm. */
int far _loadds wld_02_a055(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(CHARM1); outprf(usrnum); prfmsg(CHARM2,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(UGTCHP); outprf(usrnum); prfmsg(OGTCHP,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e();
 (*(P09_RECORD far * near *)&abs_03_1add)->value6c=95;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x40000L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x80000L;
 } return 0;
}
/* Activate darkenrod effect. */
int far _loadds wld_02_a15d(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(THKROD1); outprf(usrnum); prfmsg(THKROD2,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(UGTRDP); outprf(usrnum); prfmsg(OGTRDP,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e();
 (*(P09_RECORD far * near *)&abs_03_1add)->value6c=110;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x40000L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x100L;
 } return 0;
}
extern char far p09_segment4;
/* Resolve the teleport triggered by the orb. */
int far _loadds wld_02_9a00(void) {
 prfmsg(ORBTLPT); outprf(usrnum);
 wld_02_d492((*(P09_RECORD far * near *)&abs_03_1add),getmsg(ORB1));
 wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x516))),getmsg(ORB2));
 return 0;
}
/* Resolve the teleport triggered by the necklace. */
int far _loadds wld_02_9af8(void) {
 prfmsg(PRYTLPT); outprf(usrnum);
 wld_02_d492((*(P09_RECORD far * near *)&abs_03_1add),getmsg(NTEL1));
 wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x2e8))),getmsg(NTEL2));
 return 0;
}
/* Activate locket effect. */
int far _loadds wld_02_9d57(void) {
 prfmsg(LCKTLPT); outprf(usrnum);
 wld_02_d492((*(P09_RECORD far * near *)&abs_03_1add),getmsg(LOCK1));
 wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x2d4a))),getmsg(LOCK2));
 return 0;
}
/* Apply the effect of the darken. */
int far _loadds wld_02_9db6(void) {
 prfmsg(TELESTF); outprf(usrnum);
 wld_02_d492((*(P09_RECORD far * near *)&abs_03_1add),getmsg(STAFF1));
 wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x21e8))),getmsg(STAFF2));
 return 0;
}
/* Apply the effect of the darkenrod. */
int far _loadds wld_02_a0fe(void) {
 prfmsg(TELEROD); outprf(usrnum);
 wld_02_d492((*(P09_RECORD far * near *)&abs_03_1add),getmsg(RODRUB1));
 wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x2fb6))),getmsg(RODRUB2));
 return 0;
}
void far wld_02_dfc1(void);
void far wld_02_d26a(void);
void far wld_02_e807(int);
/* Relay the spoken phrase to the room and nearby listeners. */
int far _loadds wld_02_aa09(void) {
 if(margc==1) { prfmsg(UNSURE,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); wld_02_e807(0x497); }
 else if(pfnlvl>=2) { prfmsg(SHADES,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); wld_02_e807(0x498); }
 else { wld_02_dfc1(); prfmsg(SAY1,(*(P09_RECORD far * near *)&abs_03_1add)->name,margv[0],margv[1]); wld_02_d09e(); prfmsg(NEARBY); wld_02_d26a(); wld_02_e807(0x499); }
 return 0;
}
P09_RECORD far * far wld_02_e398(char far *);
void far wld_02_dff0(void);
void far wld_02_d16a(P09_RECORD far *);
char far * far wld_02_e7ae(char far *);
extern P09_RECORD far * near abs_03_1ad9;
/* Send a private phrase to a visible player in the room. */
int far _loadds wld_02_aac2(void) {
 if(margc<3) { prfmsg(LKSTRA,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); prfmsg(WHISPER); outprf(usrnum); }
 else if(pfnlvl>=2) { prfmsg(BNASTY,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); wld_02_e807(0x49a); }
 else if(((*(P09_RECORD far * near *)&abs_03_1ad9)=wld_02_e398(margv[2]))!=0) {
  wld_02_dff0(); prfmsg(WHIS2U,(*(P09_RECORD far * near *)&abs_03_1add)->name,margv[3]); outprf((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x54))));
  prfmsg(HEARSU,((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x1e))); outprf(usrnum); prfmsg(WHIS2S,(*(P09_RECORD far * near *)&abs_03_1add)->name,(*(P09_RECORD far * near *)&abs_03_1ad9)->name); wld_02_d16a((*(P09_RECORD far * near *)&abs_03_1ad9));
 } else { prfmsg(LKEXAS,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); prfmsg(SNOTHR,wld_02_e7ae(margv[2])); outprf(usrnum); }
 return 0;
}
/* Capitalize the shouted phrase and relay it to nearby rooms. */
int far _loadds wld_02_ac38(void) {
 unsigned char far *p;
 if(margc==1) { prfmsg(SINGLD,(*(P09_RECORD far * near *)&abs_03_1add)->name,margv[0]); wld_02_d09e(); prfmsg(SINGNR,margv[0]); wld_02_d26a(); wld_02_e807(0x49b); }
 else if(pfnlvl>=2) { prfmsg(BRUDEV,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); wld_02_e807(0x545); }
 else { wld_02_dfc1(); for(p=(unsigned char far *)margv[1];*p;p++) *p=toupper(*p);
  prfmsg(YELL2,(*(P09_RECORD far * near *)&abs_03_1add)->name,margv[0],margv[1]); wld_02_d09e(); prfmsg(YELL3,margv[0],margv[1]); wld_02_d26a(); wld_02_e807(0x49c);
 } return 0;
}
void far wld_02_bea9(void);
void far wld_02_bf89(void);
void far wld_02_c069(void);
void far wld_02_c149(void);
void far wld_02_c229(void);
void far wld_02_c309(void);
extern char near abs_03_1b5d[];  /* Data segment 3 at +0x1B5D */
extern char near abs_03_1fea[];  /* Data segment 3 at +0x1FEA */
extern char near abs_03_1b0f[];  /* Data segment 3 at +0x1B0F */
extern char near abs_03_1ff0[];  /* Data segment 3 at +0x1FF0 */
extern char near abs_03_1b41[];  /* Data segment 3 at +0x1B41 */
extern char near abs_03_1ff6[];  /* Data segment 3 at +0x1FF6 */
extern char near abs_03_1b47[];  /* Data segment 3 at +0x1B47 */
extern char near abs_03_1ffb[];  /* Data segment 3 at +0x1FFB */
extern char near abs_03_1c31[];  /* Data segment 3 at +0x1C31 */
extern char near abs_03_2000[];  /* Data segment 3 at +0x2000 */
extern char near abs_03_1bb9[];  /* Data segment 3 at +0x1BB9 */
extern char near abs_03_2003[];  /* Data segment 3 at +0x2003 */
/* Handle the player command "amble". */
int far _loadds wld_02_ad7d(void) {
 if(margc<2) { wld_02_e807(0x49d); prfmsg(DAYDRM,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1b5d))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1fea)))) wld_02_bea9();
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1b0f))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1ff0)))) wld_02_bf89();
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1b41))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1ff6)))) wld_02_c069();
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1b47))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1ffb)))) wld_02_c149();
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1c31))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_2000)))) wld_02_c229();
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1bb9))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_2003)))) wld_02_c309();
 else { wld_02_e807(0x49e); prfmsg(PONDPS,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 return 0;
}
/* Caller-local pure C helper copies retain BCC same-unit far calls.
 * Their mapped targets are outside this shard and are not counted below. */
int far wld_02_eb03(void);
/* Roll the requested dice and return their sum. */
int far _loadds wld_02_4411(int sides,int count)
{
    int seed,die,i,total;
    total=0;
    if(sides<1) return 0;
    seed=wld_02_eb03();srand(seed);
    i=0;
    while(i<count) {die=rand()%sides+1;total+=die;i++;}
    return total;
}
void far wld_02_4581(int,int);
/* Apply combat damage to the selected opponent. */
void far _loadds wld_02_25f1(int damage) {
 if(((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x62)))-=damage)<=0) {
  prfmsg(DIED);outprf((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x54))));clrprf();
  prfmsg(YOUFND,(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x7e))),(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x80))),((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x1e)));outprf(usrnum);
  if((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1add))+(0x86)))<80) (*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1add))+(0x86)))++;
  wld_02_4581((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x7e))),(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x80))));
  (*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x64)))=(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x64)))-wld_02_4411(5,1);
  (*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x62)))=(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x64)))/2;
  (*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x7e)))=(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x80)))=0;
  wld_02_d492((*(P09_RECORD far * near *)&abs_03_1ad9),getmsg(PDIED));wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1ad9),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x592))),getmsg(BORNAG));
 }
}
/* Form the far base before adding the field offset so BCC can reuse
 * the near offset in repeated variadic arguments. */
#pragma option -Od -O1 -Z- -Oc -Og -Ob -2
/* Activate wand effect. */
int far _loadds wld_02_9b57(void) {
 if(margc<3) { prfmsg(WAND1); outprf(usrnum); prfmsg(WAND2,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),((char far *)((*(P09_RECORD far * near *)&abs_03_1add))+(0x5a))); wld_02_d09e(); }
 else if(((*(P09_RECORD far * near *)&abs_03_1ad9)=wld_02_e398(margv[2]))!=0) {
  prfmsg(WAND3,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),((char far *)((*(P09_RECORD far * near *)&abs_03_1add))+(0x5a))); wld_02_d09e();
  if((*(P09_RECORD far * near *)&abs_03_1ad9)->flags&0x20L) {
   prfmsg(FIRPRTC,((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x1e))); outprf(usrnum); prfmsg(FPROTH,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),(*(P09_RECORD far * near *)&abs_03_1ad9)->name); wld_02_d16a((*(P09_RECORD far * near *)&abs_03_1ad9));
   prfmsg(FPROOP,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32)); outprf((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x54))));
  } else {
   prfmsg(FIRWND); outprf(usrnum); prfmsg(FRWNDP,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),(char far *)&(*(P09_RECORD far * near *)&abs_03_1add)->a[0x5a],((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32)); outprf((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x54))));
   prfmsg(FRWNDO,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),(char far *)&(*(P09_RECORD far * near *)&abs_03_1add)->a[0x5a],((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),(*(P09_RECORD far * near *)&abs_03_1ad9)->name); wld_02_d16a((*(P09_RECORD far * near *)&abs_03_1ad9));
   wld_02_25f1(10);
  }
 } else { prfmsg(WAND4); outprf(usrnum); prfmsg(WAND5,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),((char far *)((*(P09_RECORD far * near *)&abs_03_1add))+(0x5a))); wld_02_d09e(); }
 return 0;
}
#pragma option -Od -O1 -Z- -Oc -Og -Ob -2
typedef struct {
 char pad[36]; int kind; unsigned char monsters[6]; int health[6]; int count; char tail[4];
} P09_ROOM;
typedef struct {
 char far *name; int pad4; int kind; int level; char pad10[6];
 char far *attack; int damage; char pad22[8]; int health; char tail[2];
} P09_MONSTER;
extern P09_ROOM far p09_rooms[];
extern char far p09_segment3;
extern P09_MONSTER far p09_monsters[];
int far wld_02_4411(int,int);
void far wld_02_d1d6(P09_ROOM far *);
void far wld_02_d21b(void);
extern int far p09_nterms;
extern P09_RECORD far * volatile near p09_current;
extern void far * near abs_03_1ac7;  /* Data segment 3 at +0x1AC7 */
extern int near abs_03_1acf;  /* Data segment 3 at +0x1ACF */
extern int near abs_03_1ad1;  /* Data segment 3 at +0x1AD1 */
extern int near abs_03_1ad3;  /* Data segment 3 at +0x1AD3 */
extern int near abs_03_1ad5;  /* Data segment 3 at +0x1AD5 */
extern P09_RECORD far * near abs_03_1ae1;
extern WLD_RECORD_OPAQUE far * near abs_03_1add_b;
extern char near abs_03_1ba6[];  /* Data segment 3 at +0x1BA6 */
/* Advance the game clock and process timed player effects. */
void far _loadds wld_02_a207(void) {
 int i, room, damage;
 setmbk(*(void far * near *)&abs_03_1ac7);
 if((*(int near *)&abs_03_1acf)<1) (*(int near *)&abs_03_1acf)++;
 else {
  (*(int near *)&abs_03_1acf)=0;
  room=wld_02_4411(75,1)+140;
  damage=wld_02_4411(41,1)+565;
  if((p09_rooms[room]).kind==8 || (p09_rooms[room]).kind==9 || (p09_rooms[room]).kind==10 || (p09_rooms[room]).kind==11) {
   if((((p09_rooms[room])).count)<3) {
    prfmsg(MNSTENT); wld_02_d1d6(&(p09_rooms[room])); i=wld_02_4411(9,1);
    (p09_rooms[room]).monsters[(((p09_rooms[room])).count)++]=i;
    (p09_rooms[room]).health[(((p09_rooms[room])).count)-1]=(p09_monsters[i]).health;
   }
   if((((p09_rooms[damage])).count)<3) {
    prfmsg(MNSTENT); wld_02_d1d6(&(p09_rooms[damage])); i=wld_02_4411(9,1);
    (p09_rooms[damage]).monsters[(((p09_rooms[damage])).count)++]=i;
    (p09_rooms[damage]).health[(((p09_rooms[damage])).count)-1]=(p09_monsters[i]).health;
   }
  }
 }
 if((*(int near *)&abs_03_1ad1)<67) (*(int near *)&abs_03_1ad1)++;
 else { (*(int near *)&abs_03_1ad1)=0; prfmsg(RNDMSG); wld_02_d21b(); }
 if((*(int near *)&abs_03_1ad3)<15) (*(int near *)&abs_03_1ad3)++;
 else {
  (*(int near *)&abs_03_1ad3)=0;
  if((((p09_rooms[564])).count)<1) {
   (p09_rooms[564]).monsters[(((p09_rooms[564])).count)++]=34;
   (p09_rooms[564]).health[(((p09_rooms[564])).count)-1]=240;
   prfmsg(GLOBE); wld_02_d1d6(&(p09_rooms[564]));
  }
  if((((p09_rooms[743])).count)<2) {
   i=wld_02_4411(14,1)+34;
   (p09_rooms[743]).monsters[(((p09_rooms[743])).count)++]=i;
   (p09_rooms[743]).health[(((p09_rooms[743])).count)-1]=(p09_monsters[i]).health;
   prfmsg(PORTA); wld_02_d1d6(&(p09_rooms[743]));
  }
  if((((p09_rooms[773])).count)<1) {
   (p09_rooms[773]).monsters[(((p09_rooms[773])).count)++]=50;
   (p09_rooms[773]).health[(((p09_rooms[773])).count)-1]=(p09_monsters[50]).health;
   prfmsg(MNSTENT); wld_02_d1d6(&(p09_rooms[773]));
  }
 }
 if((*(int near *)&abs_03_1ad5)<100) (*(int near *)&abs_03_1ad5)++;
 else { (*(int near *)&abs_03_1ad5)=0; prfmsg(QMSPL103); wld_02_d1d6((P09_ROOM far *)((char far *)((void _seg *)&p09_segment4 + (void near *)(0x516)))); }
 for(room=0,p09_current=*(P09_RECORD far * near *)&abs_03_1ae1;room<p09_nterms;room++,(*(WLD_RECORD_OPAQUE far * near *)&abs_03_1add_b)++) {
  if((*(int far *)((char far *)(p09_current)+(0x56)))&2) {
   if(p09_current->value66>0) p09_current->value66-=10;
   if(((**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).kind!=1 || (**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).kind!=2 || (**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).kind!=21) && (((**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e)))).count)>0 && wld_02_4411(2,1)==1) {
    i=wld_02_4411((((**(P09_ROOM far * far *)((char far *)(p09_current)+(94)))).count),1)-1;
    if((p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(94))).monsters[i]]).kind>2) {
     damage=wld_02_4411(5,1)+(p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(94))).monsters[i]]).damage+(p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(94))).monsters[i]]).level/2-(*(int far *)((char far *)(p09_current)+(249)));
     if(damage>0) {
      prfmsg(MSTRATTK,(p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).monsters[i]]).name,(p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).monsters[i]]).attack,damage); outprf((*(int far *)((char far *)(p09_current)+(0x54))));
      if(((*(int far *)((char far *)(p09_current)+(98)))-=damage)<=0) {
       prfmsg(DIED); outprf(usrnum); (*(int far *)((char far *)(p09_current)+(126)))=(*(int far *)((char far *)(p09_current)+(128)))=0;
       (*(int far *)((char far *)(p09_current)+(100)))=(*(int far *)((char far *)(p09_current)+(100)))-wld_02_4411(5,1);
       (*(int far *)((char far *)(p09_current)+(98)))=(*(int far *)((char far *)(p09_current)+(100)))/2;
       wld_02_d492(p09_current,getmsg(PDIED)); wld_02_d52a(p09_current,((char far *)((void _seg *)&p09_segment4 + (void near *)(0x592))),getmsg(BORNAG));
      }
     } else { prfmsg(MSTMISS,(p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(94))).monsters[i]]).name); outprf(usrnum); }
    }
   }
   if((*(int far *)((char far *)(p09_current)+(0x68)))>0 && ((*(int far *)((char far *)(p09_current)+(0x68)))-=10)<=0) {
    if(p09_current->flags&0xc04L) { p09_current->flags&=~0xc04L; prfmsg(BVISP); } else prfmsg(BNODRG);
    outprf((*(int far *)((char far *)(p09_current)+(84)))); strcpy(p09_current->name,((char far *)(p09_current)+(30)));
    if((*(int far *)((char far *)(p09_current)+(0x58)))==0x3d7) (*(int far *)((char far *)(p09_current)+(0x58)))=sameas(((char far *)(p09_current)+(0x5a)),(char far *)MK_FP(_DS,abs_03_1ba6))?7:8;
    prfmsg(BVISO2,p09_current->name); wld_02_d09e();
   }
   if((*(int far *)((char far *)(p09_current)+(0x6a)))>0 && ((*(int far *)((char far *)(p09_current)+(0x6a)))-=10)<=0) {
    p09_current->flags&=0x2018L; prfmsg(LOSCP); outprf((*(int far *)((char far *)(p09_current)+(0x54)))); prfmsg(LOSCO,p09_current->name); wld_02_d09e();
   }
   if(p09_current->value6c>0 && (p09_current->value6c-=10)<=0) {
    p09_current->flags&=0xfff3fc1fL; prfmsg(LOSPP); outprf((*(int far *)((char far *)(p09_current)+(0x54)))); prfmsg(LOSPO,p09_current->name); wld_02_d09e();
   }
   if(p09_current->value6e>0 && (p09_current->value6e-=10)<=0) {
    p09_current->flags&=0xffffeffdL; prfmsg(LOSPWP); outprf((*(int far *)((char far *)(p09_current)+(0x54)))); prfmsg(LOSPWO,p09_current->name); wld_02_d09e();
   }
  }
 }
 rtkick(10,wld_02_a207);
}
