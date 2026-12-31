#include "gcomm.h"
#include "majorbbs.h"
#include "../WLDMSG.H"
#pragma option -k-
#pragma option -O1 -Z-
/* Address-based reconstruction of NE 2:6127..6eae. Borland C 3.1.
 * See part04_map.json and build/part04/REPORT.md for validation.
 * The source options retain size optimization and explicit far-pointer reloads.
 */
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
extern int far imp_usrnum;  /* Current user index supplied by the host */
extern char far * far imp_margv[];
extern struct user far * far imp_usrptr;
typedef struct location04 { char pad[10]; unsigned flags; } LOCATION04;
typedef struct record04 {
 char pad0[84]; int channel; char pad1[8];
 LOCATION04 far *location;
 unsigned hp; int maxhp, cooldown, timer68, timer6a, timer6c, timer6e, timer70;
 int stat72, stat74, stat76, stat78, stat7a, stat7c;
 char pad2[10]; int level; char pad3[48]; unsigned long flags;
 char pad4[59]; int fieldf9; char pad5[6]; int class101;
} RECORD04;
extern char far string_03_17ad[];
extern char far cb_04_be1e[];
extern char far cb_04_b430[];
void far wld_02_20bd(int, char far *);
int far wld_02_4411(int,int);
void far wld_02_45f1(int);
void far wld_02_a9b6(int);
void far wld_02_a9cd(void);
void far wld_02_d09e(void);
void far wld_02_d492(RECORD04 far *,char far *);
void far wld_02_d52a(RECORD04 far *,void (far *)(void),char far *);
void far * far wld_02_e01f(RECORD04 far *,char far *);
void far wld_02_e231(RECORD04 far *,char far *);
RECORD04 far * far wld_02_e398(char far *);
RECORD04 far * far wld_02_e4a4(char far *);
char far * far wld_02_e7ae(char far *);
int far wld_02_6521(int);
/* Original-TU context: full C helper bodies copied from parts 01/02.
 * These dependencies are outside the 23-function shard coverage. Their
 * definitions let BCC emit its four-byte same-segment far calls naturally.
 */
typedef struct {
    char bytes0000[36];  /* Record bytes at +0x0000 */
    int type;
    unsigned char slots[6];  /* Occupied slot numbers */
    int hp[6];  /* Hit points */
    char bytes0038[6];  /* Record bytes at +0x0038 */
} WLD_LOCATION;
typedef struct { char bytes[30]; } WLD_ITEM;
typedef struct {
    char s0000[30];  /* Record bytes at +0x0000 */
    char s001e[20];  /* Record bytes at +0x001E */
    char s0032[34];  /* Record bytes at +0x0032 */
    int channel, flags, sex;
    char s005a[4];  /* Record bytes at +0x005A */
    WLD_LOCATION far *location;  /* Room being processed */
    char bytes0062[14];  /* Record bytes at +0x0062 */
    int count;
    char bytes0072[24];  /* Record bytes at +0x0072 */
    WLD_ITEM far *items[12];  /* Items held in these slots */
    long flags00ba, experience;
    char bytes00c2[9];  /* Record bytes at +0x00C2 */
    char s00cb[15], s00da[15];
    char bytes00e9[14];  /* Record bytes at +0x00E9 */
    int attack, defense, v00fb, v00fd, v00ff;
    char bytes0101[18];  /* Record bytes at +0x0101 */
    char s0113[20], s0127[20];
} WLD_RECORD;
typedef struct {
    char far *name;
    char bytes0004[4];  /* Record bytes at +0x0004 */
    int level;  /* Character level */
    char bytes000a[6];  /* Record bytes at +0x000A */
    char far *weapon;  /* Weapon used in combat */
    int attack, armor;
    char bytes0018[2];  /* Record bytes at +0x0018 */
    int gold, silver;
    char bytes001e[2];  /* Record bytes at +0x001E */
    int id;
} WLD_MONSTER;
WLD_MONSTER far * far wld_02_e41e(WLD_LOCATION far *,char far *);
void far wld_02_e167(WLD_LOCATION far *,char far *);
void far wld_02_d16a(WLD_RECORD far *);
void far wld_02_4630(int,int);
void far wld_02_25f1(int);
void far wld_02_2710(int);
void far clrprf(void);
int far wld_02_eb03(void);
void far srand(unsigned);
int far rand(void);
extern WLD_RECORD far * near abs_03_1add;  /* Data segment 3 at +0x1ADD */
extern char near abs_03_1bbb[];  /* Data segment 3 at +0x1BBB */
extern WLD_RECORD far * near abs_03_1ad9;  /* Data segment 3 at +0x1AD9 */
/* Resolve the attack and report its effect on the target. */
void far _loadds wld_02_20bd(int input, char far *weapon)
{
    int slot;  /* Index into the slot table */
    WLD_MONSTER far *monster;  /* Monster being processed */
    void far *item;  /* Item being processed */
    int i;
    register int enabled;  /* Whether this option is active */
    register int damage;  /* Damage applied by the attack */
    damage = input;
    enabled = 1;
    if ((*(int far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1add))+(0x68)))>0) {
        if ((item = wld_02_e01f((RECORD04 far *)(*(WLD_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)_DS + (void near *)(abs_03_1bbb))))) != (void far *)0)
            wld_02_e231((RECORD04 far *)(*(WLD_RECORD far * near *)&abs_03_1add),(char far *)item);
        else {
            prfmsg(MSTUNHID);
            outprf(imp_usrnum);
            enabled = 0;
        }
    } else if ((*(WLD_RECORD far * near *)&abs_03_1add)->location->type == 1 ||
               (*(WLD_RECORD far * near *)&abs_03_1add)->location->type == 2 ||
               (*(WLD_RECORD far * near *)&abs_03_1add)->location->type == 21) {
        prfmsg(NOFIGHT);
        outprf(imp_usrnum);
        enabled = 0;
    }
    if (enabled == 1) {
        if ((monster = wld_02_e41e((*(WLD_RECORD far * near *)&abs_03_1add)->location,imp_margv[1])) != (void far *)0) {
            i=0;
            do {
                if ((*(WLD_RECORD far * near *)&abs_03_1add)->location->slots[i] == monster->id) {
                    slot = i;
                    break;
                }
                i++;
            } while (i<6);
            damage = damage + wld_02_4411((*(int far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1add))+(0x88))),1) - monster->armor;
            if (damage > 0) {
                (*(long far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1add))+(0xbe))) = (*(long far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1add))+(0xbe))) + damage/2;
                prfmsg(HITMNST,monster->name,damage);
            } else
                prfmsg(YAMISS1,monster->name);
            outprf(imp_usrnum);
            prfmsg(WJATM,(*(WLD_RECORD far * near *)&abs_03_1add)->s0032,monster->name);
            wld_02_d09e();
            if ((*(WLD_RECORD far * near *)&abs_03_1add)->location->hp[slot] - damage <= 0) {
                prfmsg(KILLMNST,monster->name);
                wld_02_4630(monster->gold,monster->silver);
                prfmsg(DEADMNST,(*(WLD_RECORD far * near *)&abs_03_1add)->s001e,monster->name);
                wld_02_d09e();
                wld_02_e167((*(WLD_RECORD far * near *)&abs_03_1add)->location,monster->name);
            } else {
                (*(WLD_RECORD far * near *)&abs_03_1add)->location->hp[slot] = (*(WLD_RECORD far * near *)&abs_03_1add)->location->hp[slot] - damage;
                damage = wld_02_4411(5,1) + monster->attack + monster->level/2 - (*(int far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1add))+(0xf9)));
                if (damage > 0) {
                    prfmsg(MSTRATTK,monster->name,monster->weapon,damage);
                    outprf(imp_usrnum);
                    wld_02_2710(damage);
                } else {
                    prfmsg(MSTMISS,monster->name);
                    outprf(imp_usrnum);
                }
            }
        } else {
            if (((*(WLD_RECORD far * near *)&abs_03_1ad9) = (WLD_RECORD far *)wld_02_e398(imp_margv[1])) != (void far *)0) {
                if (!((*(long far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1ad9))+(0xba))) & 0x80L)) {
                    damage = damage - (*(int far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1add))+(0xf9)));
                    if (damage > 0) {
                        (*(long far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1add))+(0xbe))) = (*(long far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1add))+(0xbe))) + damage/2;
                        wld_02_25f1(damage);
                        prfmsg(ATTACK,(*(WLD_RECORD far * near *)&abs_03_1ad9)->s0032,weapon,damage);
                        outprf(imp_usrnum);
                        prfmsg(ATTACKU,(*(WLD_RECORD far * near *)&abs_03_1add)->s0032,(*(WLD_RECORD far * near *)&abs_03_1add)->s005a,weapon,damage);
                        outprf((*(int far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1ad9))+(0x54))));
                    } else {
                        prfmsg(YAMISS2,(*(WLD_RECORD far * near *)&abs_03_1ad9)->s0032);
                        outprf(imp_usrnum);
                        prfmsg(HJATATK,(*(WLD_RECORD far * near *)&abs_03_1add)->s0032);
                        outprf((*(int far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1ad9))+(0x54))));
                        clrprf();
                    }
                    prfmsg(ATTACKED,(*(WLD_RECORD far * near *)&abs_03_1add)->s0032,(*(WLD_RECORD far * near *)&abs_03_1ad9)->s0032,(*(WLD_RECORD far * near *)&abs_03_1add)->s005a,weapon);
                } else {
                    prfmsg(SHIELD,(*(WLD_RECORD far * near *)&abs_03_1ad9)->s001e,weapon,(*(WLD_RECORD far * near *)&abs_03_1ad9)->s001e);
                    outprf(imp_usrnum);
                    prfmsg(USHIELD,(*(WLD_RECORD far * near *)&abs_03_1add)->s0032,(*(WLD_RECORD far * near *)&abs_03_1add)->s005a,weapon);
                    outprf((*(int far *)((char far *)((*(WLD_RECORD far * near *)&abs_03_1ad9))+(0x54))));
                    clrprf();
                    prfmsg(SHIELDED,(*(WLD_RECORD far * near *)&abs_03_1add)->s0032,(*(WLD_RECORD far * near *)&abs_03_1ad9)->s0032,(*(WLD_RECORD far * near *)&abs_03_1add)->s005a,weapon,(*(WLD_RECORD far * near *)&abs_03_1ad9)->s0032);
                }
                wld_02_d16a((*(WLD_RECORD far * near *)&abs_03_1ad9));
            } else {
                prfmsg(NOTHERE,wld_02_e7ae(imp_margv[1]));
                outprf(imp_usrnum);
            }
        }
    }
}
/* Roll the requested dice and return their sum. */
int far _loadds wld_02_4411(int sides, int count)
{
 int roll, seed;
 register int i, total;
 total=0;
 if(sides<1) return 0;
 seed=wld_02_eb03();
 srand(seed);
 i=0;
 if(i<count) do {
  roll=rand()%sides+1;
  total+=roll;
  i++;
 } while(i<count);
 return total;
}
extern RECORD04 far * near abs_03_1add_b;
/* Add healing to the character's current hit points. */
void far _loadds wld_02_45f1(int amount)
{
 (*(int far *)((char far *)((*(RECORD04 far * near *)&abs_03_1add_b))+(0x62)))=(amount+(*(int far *)((char far *)((*(RECORD04 far * near *)&abs_03_1add_b))+(0x62)))>(*(RECORD04 far * near *)&abs_03_1add_b)->maxhp)?(*(RECORD04 far * near *)&abs_03_1add_b)->maxhp:(*(int far *)((char far *)((*(RECORD04 far * near *)&abs_03_1add_b))+(0x62)))+amount;
}
extern char near abs_03_1db8[];  /* Data segment 3 at +0x1DB8 */
extern char near abs_03_1e41[];  /* Data segment 3 at +0x1E41 */
/* Respond when the player pulls the book from the shelf. */
int far _loadds wld_02_6127(void)
{
 if(imp_margc==2 && sameas(imp_margv[0],((char far *)((void _seg *)_DS + (void near *)(abs_03_1db8)))) && sameto(imp_margv[1],((char far *)((void _seg *)_DS + (void near *)(abs_03_1e41))))) {
  prfmsg(PBOOK); outprf(imp_usrnum);
  wld_02_d492((*(RECORD04 far * near *)&abs_03_1add_b),getmsg(LEAST));
  wld_02_d52a((*(RECORD04 far * near *)&abs_03_1add_b),((void (far *)(void))cb_04_be1e),getmsg(EWEST));
  return 0;
 }
 return 1;
}
/* Acknowledge the save command without writing a record here. */
int far _loadds wld_02_61d9(void)
{
 prfmsg(OKSAVED); outprf(imp_usrnum);
 return 0;
}
/* Check class and cooldown before adding food to the pack. */
int far _loadds wld_02_61fc(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==1) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
   wld_02_a9b6(15); prfmsg(FINDFOO); outprf(imp_usrnum);
   prfmsg(FORAGE,(char far *)(*(RECORD04 far * near *)&abs_03_1add_b)+0x1e);
   wld_02_e231((*(RECORD04 far * near *)&abs_03_1add_b),string_03_17ad); wld_02_d09e();
  } else { prfmsg(NODONOW); outprf(imp_usrnum); }
 } else { prfmsg(NOTABL); outprf(imp_usrnum); }
 return 0;
}
extern char near abs_03_1e46[];  /* Data segment 3 at +0x1E46 */
/* Check class, level and cooldown before casting halastrom. */
int far _loadds wld_02_628f(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==5) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=5) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(30); wld_02_20bd(15,((char far *)((void _seg *)_DS + (void near *)(abs_03_1e46))));
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
extern char near abs_03_1e52[];  /* Data segment 3 at +0x1E52 */
/* Check class, level and cooldown before casting raetem. */
int far _loadds wld_02_62f8(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==3) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=4) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(30); wld_02_20bd(15,((char far *)((void _seg *)_DS + (void near *)(abs_03_1e52))));
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
extern char near abs_03_1e5b[];  /* Data segment 3 at +0x1E5B */
/* Check class, level and cooldown before casting kadasim. */
int far _loadds wld_02_6361(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==3) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=9) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(30); wld_02_20bd(25,((char far *)((void _seg *)_DS + (void near *)(abs_03_1e5b))));
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
extern char near abs_03_1e68[];  /* Data segment 3 at +0x1E68 */
/* Check class, level and cooldown before casting taverse. */
int far _loadds wld_02_63ca(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==6) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=5) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(30); wld_02_20bd(15,((char far *)((void _seg *)_DS + (void near *)(abs_03_1e68))));
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
/* Apply the healing spell selected by "dienve". */
int far _loadds wld_02_6433(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==6) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=5) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(30); wld_02_6521(20+wld_02_4411((*(RECORD04 far * near *)&abs_03_1add_b)->level,1));
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
/* Apply the healing spell selected by "dothyel". */
int far _loadds wld_02_64aa(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==5) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=2) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(35); wld_02_6521(30+wld_02_4411((*(RECORD04 far * near *)&abs_03_1add_b)->level,1));
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
extern RECORD04 far * near abs_03_1ad9_b;
/* Cast healing spell. */
int far _loadds wld_02_6521(register int amount)
{
 int cap1,cap2;
 /* Keep the two caps in their original stack slots. */
 (void)&cap1; (void)&cap2;
 if(imp_margc==1) {
  {
   register int sum;
   sum=(*(RECORD04 far * near *)&abs_03_1add_b)->hp+amount;
   if((cap1=(*(RECORD04 far * near *)&abs_03_1add_b)->maxhp)<sum) {
    /* Materialize the cap before evaluating the far destination. */
    ((unsigned far *)(*(RECORD04 far * near *)&abs_03_1add_b))[0x31]=(cap1+=0);
   } else (*(RECORD04 far * near *)&abs_03_1add_b)->hp=sum;
  }
  prfmsg(YERHEAL); outprf(imp_usrnum);
 }
 if(imp_margc==2) {
  if(((*(RECORD04 far * near *)&abs_03_1ad9_b)=wld_02_e398(imp_margv[1]))!=0) {
   {
    register int sum;
    sum=(*(RECORD04 far * near *)&abs_03_1ad9_b)->hp+amount;
    if((cap2=(*(RECORD04 far * near *)&abs_03_1ad9_b)->maxhp)<sum) {
     /* Materialize the cap before evaluating the far destination. */
     ((unsigned far *)(*(RECORD04 far * near *)&abs_03_1ad9_b))[0x31]=(cap2+=0);
    } else (*(RECORD04 far * near *)&abs_03_1ad9_b)->hp=sum;
   }
   prfmsg(HEALED,(char far *)(*(RECORD04 far * near *)&abs_03_1ad9_b)+0x1e); outprf(imp_usrnum);
   prfmsg(HEALU,(char far *)(*(RECORD04 far * near *)&abs_03_1add_b)+0x1e); outprf((*(RECORD04 far * near *)&abs_03_1ad9_b)->channel);
  } else { prfmsg(NOTHERE,wld_02_e7ae(imp_margv[1])); outprf(imp_usrnum); }
 }
 return 0;
}
extern char near abs_03_1e78[];  /* Data segment 3 at +0x1E78 */
extern char near abs_03_1c63[];  /* Data segment 3 at +0x1C63 */
/* Handle the player command "besod". */
int far _loadds wld_02_6663(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==3) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=8) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    prfmsg(UGOINV1); outprf(imp_usrnum);
    prfmsg(GOINV1,(char far *)(*(RECORD04 far * near *)&abs_03_1add_b)+0x32); wld_02_d09e();
    wld_02_a9b6(60); (*(RECORD04 far * near *)&abs_03_1add_b)->timer68=120; (*(RECORD04 far * near *)&abs_03_1add_b)->flags|=4L;
    strcpy((char far *)(*(RECORD04 far * near *)&abs_03_1add_b)+0x32,((char far *)((void _seg *)_DS + (void near *)(abs_03_1e78))));
    strcpy((char far *)(*(RECORD04 far * near *)&abs_03_1add_b)+0x5a,((char far *)((void _seg *)_DS + (void near *)(abs_03_1c63))));
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
/* Handle the player command "uthvas". */
int far _loadds wld_02_6744(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==5) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=4) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(20); (*(RECORD04 far * near *)&abs_03_1add_b)->timer6c=200; (*(RECORD04 far * near *)&abs_03_1add_b)->flags|=0x200L;
    prfmsg(NOCURSE); outprf(imp_usrnum);
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
/* Handle the player command "nathrak". */
int far _loadds wld_02_67be(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==3) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=7) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    if(((*(RECORD04 far * near *)&abs_03_1ad9_b)=wld_02_e4a4(imp_margv[1]))!=0) {
     wld_02_a9b6(20); rstrin();
     prfmsg(TELEPA1,(char far *)(*(RECORD04 far * near *)&abs_03_1add_b)+0x1e,imp_margv[2]); outprf((*(RECORD04 far * near *)&abs_03_1ad9_b)->channel);
     prfmsg(CONTACT,(char far *)(*(RECORD04 far * near *)&abs_03_1ad9_b)+0x1e); outprf(imp_usrnum);
    } else { prfmsg(NOCONTA); outprf(imp_usrnum); }
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
/* Handle the player command "wubwah". */
int far _loadds wld_02_6898(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==6) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=2) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(15); (*(RECORD04 far * near *)&abs_03_1add_b)->timer6c=60; (*(RECORD04 far * near *)&abs_03_1add_b)->flags|=0x20L;
    prfmsg(PROFIRE); outprf(imp_usrnum);
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
/* Handle the player command "septu". */
int far _loadds wld_02_6911(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==6) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=4) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(15); (*(RECORD04 far * near *)&abs_03_1add_b)->timer6c=60; (*(RECORD04 far * near *)&abs_03_1add_b)->flags|=0x40L;
    prfmsg(PROICE); outprf(imp_usrnum);
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
/* Handle the player command "thoram". */
int far _loadds wld_02_698a(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==5) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=3) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(15); (*(RECORD04 far * near *)&abs_03_1add_b)->timer6c=60; (*(RECORD04 far * near *)&abs_03_1add_b)->flags|=0x80000L;
    prfmsg(THEFT1); outprf(imp_usrnum);
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
/* Handle the player command "kasha". */
int far _loadds wld_02_6a03(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==3) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=4) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(10);
    if((*(RECORD04 far * near *)&abs_03_1add_b)->location->flags&1) prfmsg(RMMGC);
    else if((*(RECORD04 far * near *)&abs_03_1add_b)->location->flags&4) prfmsg(GMJC);
    else if((*(RECORD04 far * near *)&abs_03_1add_b)->location->flags&2) prfmsg(EMJC);
    else prfmsg(NMGCR);
    outprf(imp_usrnum);
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
/* Handle the player command "panosal". */
int far _loadds wld_02_6aa7(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==3) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=2) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
    wld_02_a9b6(30); (*(RECORD04 far * near *)&abs_03_1add_b)->fieldf9=2; prfmsg(UPROT); outprf(imp_usrnum);
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
extern char near abs_03_1e90[];  /* Data segment 3 at +0x1E90 */
extern char near abs_03_1e97[];  /* Data segment 3 at +0x1E97 */
/* Handle the player command "eat". */
int far _loadds wld_02_6b11(void)
{
 if(sameas(imp_margv[1],((char far *)((void _seg *)_DS + (void near *)(abs_03_1e90)))) || sameas(imp_margv[1],((char far *)((void _seg *)_DS + (void near *)(abs_03_1e97))))) {
  if(wld_02_e01f((*(RECORD04 far * near *)&abs_03_1add_b),imp_margv[1])) {
   prfmsg(YUMMY); outprf(imp_usrnum);
   prfmsg(EAT,(char far *)(*(RECORD04 far * near *)&abs_03_1add_b)+0x32); wld_02_d09e();
   if(sameas(imp_margv[1],((char far *)((void _seg *)_DS + (void near *)(abs_03_1e90))))) wld_02_45f1(10);
   if(sameas(imp_margv[1],((char far *)((void _seg *)_DS + (void near *)(abs_03_1e97))))) wld_02_45f1(100);
  } else { prfmsg(NORATION); outprf(imp_usrnum); }
 } else { prfmsg(EATWHAT); outprf(imp_usrnum); }
 return 0;
}
extern char near abs_03_1ea3[];  /* Data segment 3 at +0x1EA3 */
/* Handle the player command "drink". */
int far _loadds wld_02_6c21(void)
{
 if(sameas(imp_margv[1],((char far *)((void _seg *)_DS + (void near *)(abs_03_1ea3))))) {
  if(wld_02_e01f((*(RECORD04 far * near *)&abs_03_1add_b),imp_margv[1])) {
   prfmsg(DRINKPOT); outprf(imp_usrnum);
   prfmsg(DRINKOTH,(char far *)(*(RECORD04 far * near *)&abs_03_1add_b)+0x1e); wld_02_d09e();
   (*(RECORD04 far * near *)&abs_03_1add_b)->stat72++; (*(RECORD04 far * near *)&abs_03_1add_b)->stat74++; (*(RECORD04 far * near *)&abs_03_1add_b)->stat76++;
   (*(RECORD04 far * near *)&abs_03_1add_b)->stat78++; (*(RECORD04 far * near *)&abs_03_1add_b)->stat7a++; (*(RECORD04 far * near *)&abs_03_1add_b)->stat7c++;
  } else { prfmsg(NOPOTION); outprf(imp_usrnum); }
 } else { prfmsg(DRNKWHT); outprf(imp_usrnum); }
 return 0;
}
/* Handle the player command "sotol". */
int far _loadds wld_02_6cf4(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->class101==3) {
  if((*(RECORD04 far * near *)&abs_03_1add_b)->level>=6) {
   if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0 && (*(RECORD04 far * near *)&abs_03_1add_b)->timer6e<=0) {
    wld_02_a9b6(30); (*(RECORD04 far * near *)&abs_03_1add_b)->timer6e=60; (*(RECORD04 far * near *)&abs_03_1add_b)->flags|=2L;
    prfmsg(UCINV); outprf(imp_usrnum);
   } else wld_02_a9cd();
  } else { prfmsg(NHLEV); outprf(imp_usrnum); }
 } else { prfmsg(CNTCAST); outprf(imp_usrnum); }
 return 0;
}
/* Announce "rest" to the room and send the actor a separate reply. */
int far _loadds wld_02_6d78(void)
{
 if((*(RECORD04 far * near *)&abs_03_1add_b)->cooldown<=0) {
  prfmsg(RESTED); outprf(imp_usrnum);
  prfmsg(RESTING,(char far *)(*(RECORD04 far * near *)&abs_03_1add_b)+0x32); wld_02_d09e();
  wld_02_45f1(5); wld_02_a9b6(30);
 } else { prfmsg(NOREST); outprf(imp_usrnum); }
 return 0;
}
extern char near abs_03_1eaf[];  /* Data segment 3 at +0x1EAF */
/* Handle the character's death and relocation on "commit suicide". */
int far _loadds wld_02_6dea(void)
{
 if(sameas(imp_margv[1],((char far *)((void _seg *)_DS + (void near *)(abs_03_1eaf))))) {
  prfmsg(SUICIDE); outprf(imp_usrnum);
  wld_02_d492((*(RECORD04 far * near *)&abs_03_1add_b),getmsg(PDIED));
  wld_02_d52a((*(RECORD04 far * near *)&abs_03_1add_b),((void (far *)(void))cb_04_b430),getmsg(ENTR7));
  prfmsg(HITENTR); outprf(imp_usrnum); imp_usrptr->substt=15;
 } else { prfmsg(COMMIT); outprf(imp_usrnum); }
 return 0;
}
