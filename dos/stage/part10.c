
/* WilderLands I, NE 2:af74..d0f9. Address-based analyst names.
 * All 22 routines are structured C. See build/part10/REPORT.md for
 * comparison scope and optimizer settings.
 * Imported data is far; module globals and strings reside in DGROUP.
 * This file is an OMF reconstruction and does not provide a complete DLL.
 */
#pragma option -k-
#pragma option -Oe
#pragma option -Og
typedef struct { char pad[8]; int substt; } W10User;
extern int far margc;
extern int far usrnum;
extern char far * far margv[];
extern char far * far margn[];
extern W10User far * far usrptr;
extern void far prfmsg(int,...);
extern void far outprf(int);
extern void far clrprf(void);
extern char far * far getmsg(int);
extern int far sameas(char far *,char far *);
/* Address-based layouts describe only fields used by this shard. */
typedef struct W10Room W10Room;
typedef struct W10Actor W10Actor;
struct W10Room {
    char far *name; int message; char pad06[6]; W10Actor far *head;
    int count; char pad12[6]; unsigned slot[7]; unsigned char creature_id[6]; int creature_hp[6];
};
struct W10Actor {
    char pad00[50]; char name[30];
    W10Actor far *next; int user;
    char pad56[4]; char label[4]; W10Room far *room;
    char pad62[6]; int state; char pad6a[6]; int level;
    char pad72[24]; char far * far *equipped; char pad8e[44]; unsigned long flags; char padbe[67]; int mode; char pad103[12]; int pending;
};
typedef char w10_int16[(sizeof(int)==2)?1:-1];
typedef char w10_long32[(sizeof(long)==4)?1:-1];
typedef char w10_far32[(sizeof(void far *)==4)?1:-1];
typedef char w10_actor_room_offset[((unsigned)&((W10Actor near *)0)->room==0x5e)?1:-1];
typedef char w10_actor_pending_offset[((unsigned)&((W10Actor near *)0)->pending==0x10f)?1:-1];
extern W10Actor far * near w10_current;
extern char near w10_s2008[];
extern char near w10_s2024[];
extern char near w10_s2048[];
extern char near w10_s206d[];
extern char near w10_s2087[];
extern char near w10_s20a8[];
extern char near w10_s20c2[];
extern char near w10_s20e6[];
extern char near w10_s20fe[];
extern char near w10_s2125[];
extern char near w10_s2174[];
extern void far wld_02_e807(int);
extern void far wld_02_e505(void);
extern void far wld_02_d492(W10Actor far *,char far *);
extern void far wld_02_d52a(W10Actor far *,void far *,char far *);
extern int far wld_02_afee(char far *,char far *,char far *,char far *,char far *);
extern int far wld_02_b4fe(char far *,char far *);
extern void far wld_02_d09e(void);
extern void far * far wld_02_e0c1(W10Room far *,char far *);
extern void far wld_02_e271(W10Room far *,void far *);
extern void far wld_02_e231(W10Actor far *,void far *);
typedef struct { char bytes[62]; } W10Item;
extern W10Item far w10_items[];
extern W10Actor far * near w10_target;
extern void far wld_02_e60d(void);
extern W10Actor far * far wld_02_e398(char far *);
extern void far wld_02_d16a(W10Actor far *);
extern char near w10_s21e9[], w10_s21f8[];
extern char far * far spr(char far *,...);
extern int far sameto(char far *,char far *);
extern int far wld_02_bdc7(char far *);
extern int far wld_02_ba86(char far *,char far *);
extern int far wld_02_cbd2(char far *,char far *,W10Item far *,unsigned);
extern char near w10_s2177[], w10_s217a[];
extern char near w10_s1fea[], w10_s1ff0[], w10_s1ff6[], w10_s1ffb[];
extern char near w10_s21c3[], w10_s21cd[], w10_s21d7[], w10_s21e0[];
typedef struct { char far *name; char pad04[18]; int kind; char pad18[6]; } W10Command;
extern W10Command far w10_commands[48];
extern char far * far wld_02_e01f(W10Actor far *,char far *);
extern char far * far wld_02_e7ae(char far *);
extern char far * far wld_02_dc18(char far *);
extern unsigned far wld_02_eb03(void);
extern void far prf(char far *,...);
extern void far btuxmt(int,char far *);
extern char near w10_s2149[],w10_s214e[],w10_s1e87[],w10_s2152[],w10_s215c[],w10_s2163[],w10_s216c[];
typedef struct { char far *name; int message; char pad06[24]; int hp; unsigned id; } W10Creature;
extern W10Creature far * far wld_02_e41e(W10Room far *,char far *);
extern char far * far strcpy(char far *,char far *);
extern double near w10_d219b;
extern char near w10_s217f[],w10_s218a[],w10_s21a3[],w10_s2193[],w10_s21b6[],w10_s21bd[];
extern void far wld_02_dadb(W10Actor far *);
extern void far wld_02_d8e1(W10Actor far *);
extern void far wld_02_dd82(W10Actor far *);
extern void far wld_02_dc91(W10Actor far *);
extern void far wld_02_d81c(void);
int far _loadds wld_02_af74(void)
{
    wld_02_e807(0x49f);
    prfmsg(0x45e,w10_current->name);
    wld_02_d09e();
    return 0;
}
int far _loadds wld_02_afa2(void)
{
    wld_02_afee(w10_s2008,w10_s2024,w10_s2048,w10_s206d,w10_s2087);
    return 0;
}
int far _loadds wld_02_afc8(void)
{
    wld_02_afee(w10_s20a8,w10_s20c2,w10_s20e6,w10_s20fe,w10_s2125);
    return 0;
}
int far _loadds wld_02_afee(char far *a,char far *b,char far *c,char far *d,char far *e)
{
    char far * far *item;
    wld_02_e505();
    wld_02_e60d();
    if (margc == 1) {
        prfmsg(0x449,wld_02_e7ae(margv[0]),wld_02_e7ae(margv[0]));
        outprf(usrnum);
        prf(a,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    if ((item = wld_02_e0c1(w10_current->room,margv[1])) != 0) {
        wld_02_e271(w10_current->room,item);
        prfmsg(0x45f,w10_current->name,margv[0],*item);
        wld_02_d09e();
        prf(b,*item);
        outprf(usrnum);
        return 0;
    }
    if ((item = (char far * far *)wld_02_e01f(w10_current,margv[1])) != 0) {
        wld_02_e231(w10_current,item);
        prfmsg(0x460,w10_current->name,margv[0],w10_current->label,*item);
        wld_02_d09e();
        prf(c,*item);
        outprf(usrnum);
        return 0;
    }
    if ((w10_target = wld_02_e398(margv[1])) != 0) {
        if (sameas(margv[0],w10_s2149) || sameas(margv[0],w10_s214e)) {
            prfmsg(0x461,w10_current->name,margv[0]);
            outprf(w10_target->user);
            prfmsg(0x462,w10_current->name,w10_target->name,margv[0]);
            wld_02_d16a(w10_target);
            wld_02_e807(0x4a0);
            return 0;
        }
        prfmsg(0x463,w10_current->name,w10_current->label,margv[0]);
        outprf(w10_target->user);
        prfmsg(0x464,w10_current->name,w10_current->label,margv[0],w10_target->name);
        wld_02_d16a(w10_target);
        btuxmt(usrnum,d);
        return 0;
    }
    if ((margc >= 2 && sameas(margv[1],w10_s1e87)) || sameas(margv[1],w10_s2152) || sameas(margv[1],w10_s215c) || sameas(margv[1],w10_s2163) || sameas(margv[1],w10_s216c)) {
        wld_02_e807(0x4a1);
        prfmsg(0x465,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    prf(e,w10_current->name);
    wld_02_d09e();
    prfmsg(0x448,wld_02_e7ae(margv[1]));
    outprf(usrnum);
    return 0;
}
int far _loadds wld_02_b44a(void)
{
    wld_02_e505();
    if (margc == 3) {
        wld_02_b4fe(margv[1],margv[2]);
    } else if (margc == 4 && sameas(margv[2],w10_s2174)) {
        wld_02_b4fe(margv[3],margv[1]);
    } else {
        wld_02_e807(0x4a2);
        prfmsg(0x466,w10_current->name);
        wld_02_d09e();
    }
    return 0;
}
int far _loadds wld_02_b4fe(char far *person,char far *thing)
{
    char far * far *item;
    char far * far *other;
    int i;
    int allowed;
    allowed = 1;
    if ((item = (char far * far *)wld_02_e01f(w10_current,thing)) != 0) {
        wld_02_e231(w10_current,item);
        for (i=0;i<48;i++) {
            if (sameto(*item,w10_commands[i].name)) {
                if (w10_commands[i].kind == 1) {
                    if (!sameto(*item,((char far *)w10_current)+0x113)) continue;
                    prfmsg(0x5d6);
                    outprf(usrnum);
                    allowed = 0;
                } else if (w10_commands[i].kind == 2) {
                    if (!sameto(*item,((char far *)w10_current)+0x127)) continue;
                    prfmsg(0x5d7);
                    outprf(usrnum);
                    allowed = 0;
                }
            }
        }
    }
    if (!allowed) return 0;
    if ((w10_target = wld_02_e398(person)) == 0) {
        prfmsg(0x448,wld_02_e7ae(person));
        outprf(usrnum);
        prfmsg(0x467,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    if ((item = (char far * far *)wld_02_e01f(w10_current,thing)) == 0) {
        prfmsg(0x44b,wld_02_dc18(thing));
        outprf(usrnum);
        prfmsg(0x468,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    if (w10_target->level >= 12) {
        if (w10_current->room->count >= 12) {
            wld_02_e231(w10_current,item);
            wld_02_e807(0x4a3);
            prfmsg(0x469,w10_current->name);
            wld_02_d09e();
            return 0;
        }
        if (wld_02_eb03() & 1) {
            wld_02_e271(w10_current->room,item);
            prfmsg(0x46a,w10_current->name,w10_current->label,*item);
            wld_02_d09e();
            wld_02_e807(0x4a4);
            return 0;
        }
        other = (char far * far *)wld_02_e01f(w10_target,*w10_target->equipped);
        wld_02_e271(w10_current->room,other);
        wld_02_e231(w10_target,item);
        prfmsg(0x46b,w10_current->name,wld_02_dc18(*item),*other);
        outprf(w10_target->user);
        prfmsg(0x46c,w10_current->name,w10_target->name,wld_02_dc18(*item),w10_target->name,w10_target->label,*other);
        wld_02_d16a(w10_target);
        prfmsg(0x44f,w10_target->name,w10_target->label,*other);
        outprf(usrnum);
        return 0;
    }
    wld_02_e231(w10_target,item);
    prfmsg(0x46d,w10_current->name,wld_02_dc18(*item));
    outprf(w10_target->user);
    prfmsg(0x46e,w10_current->name,w10_target->name,wld_02_dc18(*item));
    wld_02_d16a(w10_target);
    wld_02_e807(0x4a5);
    return 0;
}
int far _loadds wld_02_b950(void)
{
    wld_02_e505();
    if (margc == 2) {
        wld_02_bdc7(margv[1]);
        return 0;
    }
    if (w10_current->mode == 2) {
        if (margc == 3 && sameas(margn[1]-2,w10_s2177)) {
            margn[1][-2] = 0;
            wld_02_ba86(margv[1],margv[2]);
            return 0;
        }
        if (margc == 4 && sameto(margv[2],w10_s217a)) {
            wld_02_ba86(margv[3],margv[1]);
            return 0;
        }
        wld_02_e807(0x4a6);
        prfmsg(0x471,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    prfmsg(0x3cf);
    outprf(usrnum);
    return 0;
}
int far _loadds wld_02_ba86(char far *person,char far *thing)
{
    char far * far *item;
    if ((w10_target = wld_02_e398(person)) == 0) {
        prfmsg(0x448,wld_02_e7ae(person));
        outprf(usrnum);
        prfmsg(0x472,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    if ((item = (char far * far *)wld_02_e01f(w10_target,thing)) == 0) {
        prfmsg(0x44e,w10_target->name,wld_02_dc18(thing));
        outprf(usrnum);
        prfmsg(0x473,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    if (w10_current->level >= 12) {
        wld_02_e231(w10_target,item);
        wld_02_e807(0x4a7);
        prfmsg(0x474,w10_current->name,w10_current->label);
        wld_02_d09e();
        return 0;
    }
    if (w10_target->flags & 0x80000L) {
        wld_02_e231(w10_target,item);
        wld_02_e807(0x4a8);
        prfmsg(0x475,w10_current->name);
        outprf(w10_target->user);
        prfmsg(0x476,w10_target->name,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    if (sameas(*item,((char far *)w10_current)+0x113) || sameas(*item,((char far *)w10_current)+0x127)) {
        wld_02_e231(w10_target,item);
        if (*(int far *)((char far *)item+22) == 1) prfmsg(0x46f);
        else prfmsg(0x470);
        outprf(usrnum);
        prfmsg(0x473,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    if (wld_02_eb03() & 14) {
        wld_02_e231(w10_target,item);
        prfmsg(0x477,w10_current->name,*item);
        outprf(w10_target->user);
        prfmsg(0x478,w10_current->name,w10_target->name,*item);
        wld_02_d16a(w10_target);
        wld_02_e807(0x4a9);
        if (w10_current->state <= 0) return 0;
        w10_current->state = 1;
        return 0;
    }
    wld_02_e231(w10_current,item);
    prfmsg(0x479,w10_current->name,*item);
    outprf(w10_target->user);
    prfmsg(0x47a,w10_current->name,w10_target->name,*item);
    wld_02_d16a(w10_target);
    wld_02_e807(0x4aa);
    return 0;
}
int far _loadds wld_02_bdc7(char far *s)
{
    char far * far *item;
    if ((item = wld_02_e0c1(w10_current->room,s)) == 0) {
        wld_02_e807(0x4ab);
        prfmsg(0x47b,w10_current->name);
    } else if (w10_current->level >= 12) {
        wld_02_e271(w10_current->room,item);
        wld_02_e807(0x4ac);
        prfmsg(0x47c,w10_current->name,w10_current->label);
    } else {
        wld_02_e231(w10_current,item);
        wld_02_e807(0x4ad);
        prfmsg(0x47d,w10_current->name,*item);
    }
    wld_02_d09e();
    return 0;
}
int far _loadds wld_02_bea9(void)
{
    if (w10_current->room->slot[0] > 0x7fffU) {
        prfmsg(0x444);
        outprf(usrnum);
        w10_current->pending = w10_current->room->slot[3] - 0x7fff;
        usrptr->substt = 10;
    } else if (w10_current->room->slot[0] != 255) {
        wld_02_d492(w10_current,getmsg(0x555));
        wld_02_d52a(w10_current,&w10_items[w10_current->room->slot[0]],getmsg(0x54d));
    } else {
        prfmsg(0x47e,w10_current->name);
        wld_02_d09e();
        wld_02_e807(0x4ae);
    }
    return 0;
}
int far _loadds wld_02_bf89(void)
{
    if (w10_current->room->slot[1] > 0x7fffU) {
        prfmsg(0x444);
        outprf(usrnum);
        w10_current->pending = w10_current->room->slot[3] - 0x7fff;
        usrptr->substt = 10;
    } else if (w10_current->room->slot[1] != 255) {
        wld_02_d492(w10_current,getmsg(0x556));
        wld_02_d52a(w10_current,&w10_items[w10_current->room->slot[1]],getmsg(0x54e));
    } else {
        prfmsg(0x47e,w10_current->name);
        wld_02_d09e();
        wld_02_e807(0x4af);
    }
    return 0;
}
int far _loadds wld_02_c069(void)
{
    if (w10_current->room->slot[2] > 0x7fffU) {
        prfmsg(0x444);
        outprf(usrnum);
        w10_current->pending = w10_current->room->slot[3] - 0x7fff;
        usrptr->substt = 10;
    } else if (w10_current->room->slot[2] != 255) {
        wld_02_d492(w10_current,getmsg(0x557));
        wld_02_d52a(w10_current,&w10_items[w10_current->room->slot[2]],getmsg(0x54f));
    } else {
        prfmsg(0x47e,w10_current->name);
        wld_02_d09e();
        wld_02_e807(0x4b0);
    }
    return 0;
}
int far _loadds wld_02_c149(void)
{
    if (w10_current->room->slot[3] > 0x7fffU) {
        prfmsg(0x444);
        outprf(usrnum);
        w10_current->pending = w10_current->room->slot[3] - 0x7fff;
        usrptr->substt = 10;
    } else if (w10_current->room->slot[3] != 255) {
        wld_02_d492(w10_current,getmsg(0x558));
        wld_02_d52a(w10_current,&w10_items[w10_current->room->slot[3]],getmsg(0x550));
    } else {
        prfmsg(0x47e,w10_current->name);
        wld_02_d09e();
        wld_02_e807(0x4b1);
    }
    return 0;
}
int far _loadds wld_02_c229(void)
{
    if (w10_current->room->slot[4] > 0x7fffU) {
        prfmsg(0x444);
        outprf(usrnum);
        w10_current->pending = w10_current->room->slot[3] - 0x7fff;
        usrptr->substt = 10;
    } else if (w10_current->room->slot[4] != 255) {
        wld_02_d492(w10_current,getmsg(0x552));
        wld_02_d52a(w10_current,&w10_items[w10_current->room->slot[4]],getmsg(0x55b));
    } else {
        prfmsg(0x47e,w10_current->name);
        wld_02_d09e();
        wld_02_e807(0x4b2);
    }
    return 0;
}
int far _loadds wld_02_c309(void)
{
    if (w10_current->room->slot[5] > 0x7fffU) {
        prfmsg(0x444);
        outprf(usrnum);
        w10_current->pending = w10_current->room->slot[3] - 0x7fff;
        usrptr->substt = 10;
    } else if (w10_current->room->slot[5] != 255) {
        wld_02_d492(w10_current,getmsg(0x553));
        wld_02_d52a(w10_current,&w10_items[w10_current->room->slot[5]],getmsg(0x55c));
    } else {
        prfmsg(0x47e,w10_current->name);
        wld_02_d09e();
        wld_02_e807(0x4b3);
    }
    return 0;
}
int far _loadds wld_02_c3e9(void)
{
    register int hp,slot,i;
    char far * far *item;
    W10Creature far *creature;
    char text[20];
    wld_02_e505();
    wld_02_e60d();
    if (margc >= 2 && (creature = wld_02_e41e(w10_current->room,margv[1])) != 0) {
        prfmsg(creature->message);
        i=0;
        do {
            if (w10_current->room->creature_id[i] == creature->id) {
                slot=i;
                break;
            }
            i++;
        } while (i<6);
        if (w10_current->room->creature_hp[slot] < (hp=creature->hp)/4) strcpy(text,w10_s217f);
        else if (w10_current->room->creature_hp[slot] < hp/2) strcpy(text,w10_s218a);
        else if (w10_current->room->creature_hp[slot] < hp/w10_d219b) strcpy(text,w10_s21a3);
        else if (w10_current->room->creature_hp[slot] < creature->hp) strcpy(text,w10_s2193);
        else strcpy(text,w10_s21b6);
        prfmsg(0x660,creature->name,text);
        outprf(usrnum);
        return 0;
    }
    if (margc >= 2 && (item = wld_02_e0c1(w10_current->room,margv[1])) != 0) {
        wld_02_e271(w10_current->room,item);
        prfmsg(*(int far *)((char far *)item+4));
        outprf(usrnum);
        prfmsg(0x47f,w10_current->name,*item);
        wld_02_d09e();
        return 0;
    }
    if (margc >= 2 && (item = (char far * far *)wld_02_e01f(w10_current,margv[1])) != 0) {
        wld_02_e231(w10_current,item);
        prfmsg(*(int far *)((char far *)item+4));
        outprf(usrnum);
        prfmsg(0x480,w10_current->name,w10_current->label,*item);
        wld_02_d09e();
        return 0;
    }
    if (margc >= 2 && (w10_target = wld_02_e398(margv[1])) != 0) {
        prfmsg(*(int far *)((char far *)w10_target+0x58),((char far *)w10_target)+30);
        prfmsg(0x3a3,((char far *)w10_target)+30,((char far *)w10_target)+0xc2,((char far *)w10_target)+0xda);
        prfmsg(0x548,wld_02_e7ae(w10_target->label));
        wld_02_dadb(w10_target);
        outprf(usrnum);
        prfmsg(0x481,w10_current->name);
        outprf(w10_target->user);
        prfmsg(0x482,w10_current->name,w10_target->name);
        wld_02_d16a(w10_target);
        return 0;
    }
    if (margc >= 2 && sameto(margv[1],w10_s21bd)) {
        prfmsg(50);
        prfmsg(0x549,w10_current->room->name);
        prfmsg(52);
        wld_02_d8e1(w10_current);
        wld_02_dd82(w10_current);
        wld_02_dc91(w10_current);
        outprf(usrnum);
        prfmsg(0x485,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    if ((margc >= 2 && sameas(margv[1],w10_s1e87)) || sameas(margv[1],w10_s2152) || sameas(margv[1],w10_s215c) || sameas(margv[1],w10_s2163) || sameas(margv[1],w10_s216c)) {
        wld_02_e807(0x4b4);
        prfmsg(0x486,((char far *)w10_current)+30);
        wld_02_d09e();
        return 0;
    }
    prfmsg(50);
    prfmsg(w10_current->room->message);
    prfmsg(52);
    wld_02_d81c();
    wld_02_d8e1(w10_current);
    wld_02_dd82(w10_current);
    wld_02_dc91(w10_current);
    outprf(usrnum);
    prfmsg(0x487,w10_current->name);
    wld_02_d09e();
    return 0;
}
int far _loadds wld_02_c990(void)
{
    wld_02_e60d();
    wld_02_e505();
    if (margc == 3) {
        if ((w10_target = wld_02_e398(margv[1])) != 0) {
            if (sameto(margv[2],w10_s1fea) && wld_02_cbd2(w10_s21c3,w10_s1fea,&w10_items[w10_current->room->slot[0]],w10_current->room->slot[0])) return 0;
            if (sameto(margv[2],w10_s1ff0) && wld_02_cbd2(w10_s21cd,w10_s1ff0,&w10_items[w10_current->room->slot[1]],w10_current->room->slot[1])) return 0;
            if (sameto(margv[2],w10_s1ff6) && wld_02_cbd2(w10_s21d7,w10_s1ff6,&w10_items[w10_current->room->slot[2]],w10_current->room->slot[2])) return 0;
            if (sameto(margv[2],w10_s1ffb) && wld_02_cbd2(w10_s21e0,w10_s1ffb,&w10_items[w10_current->room->slot[3]],w10_current->room->slot[3])) return 0;
            prfmsg(0x488,w10_current->name);
            wld_02_d09e();
            prfmsg(0x44c,margv[2]);
            outprf(usrnum);
            return 0;
        }
        {
            prfmsg(0x472,w10_current->name);
            wld_02_d09e();
            prfmsg(0x448,margv[1]);
            outprf(usrnum);
            return 0;
        }
    }
    {
        prfmsg(0x489,w10_current->name);
        wld_02_d09e();
        wld_02_e807(0x4b5);
    }
    return 0;
}
int far _loadds wld_02_cbd2(char far *a,char far *b,W10Item far *item,unsigned v)
{
    if (item == &w10_items[255] || v > 30000U) return 0;
    prfmsg(0x44d,((char far *)w10_target)+30);
    outprf(usrnum);
    wld_02_d492(w10_target,spr(w10_s21e9,b));
    prfmsg(0x48a,w10_current->name,b);
    outprf(w10_target->user);
    wld_02_d52a(w10_target,item,spr(w10_s21f8,a));
    return 1;
}
int far _loadds wld_02_cc99(void)
{
    char far * far *item;
    int i;
    int allowed;
    wld_02_e505();
    wld_02_e60d();
    allowed = 1;
    if ((item = (char far * far *)wld_02_e01f(w10_current,margv[1])) != 0) {
        wld_02_e231(w10_current,item);
        for (i=0;i<48;i++) {
            if (sameto(*item,w10_commands[i].name)) {
                if (w10_commands[i].kind == 1) {
                    if (!sameto(*item,((char far *)w10_current)+0x113)) continue;
                    prfmsg(0x5d6);
                    outprf(usrnum);
                    allowed = 0;
                } else if (w10_commands[i].kind == 2) {
                    if (!sameto(*item,((char far *)w10_current)+0x127)) continue;
                    prfmsg(0x5d7);
                    outprf(usrnum);
                    allowed = 0;
                }
            }
        }
    }
    if (!allowed) return 0;
    if (margc >= 2) {
        if ((item = (char far * far *)wld_02_e01f(w10_current,margv[1])) != 0) {
            if (w10_current->room->count >= 6) {
                wld_02_e231(w10_current,item);
                wld_02_e807(0x4b6);
                prfmsg(0x48b,w10_current->name);
                wld_02_d09e();
                return 0;
            }
            wld_02_e271(w10_current->room,item);
            wld_02_e807(0x4b7);
            prfmsg(0x48c,w10_current->name,w10_current->label,*item);
            wld_02_d09e();
            return 0;
        }
        wld_02_e807(0x4b8);
        prfmsg(0x48d,w10_current->name);
        wld_02_d09e();
        return 0;
    }
    wld_02_e807(0x4b9);
    prfmsg(0x48e,w10_current->name);
    wld_02_d09e();
    return 0;
}
int far _loadds wld_02_cecc(void)
{
    wld_02_e60d();
    wld_02_e505();
    if (margc == 1) {
        prfmsg(0x54a);
        outprf(usrnum);
        prfmsg(0x48f,w10_current->name);
        wld_02_d09e();
    } else if ((w10_target = wld_02_e398(margv[1])) != 0) {
        wld_02_e807(0x4ba);
        prfmsg(0x490,w10_current->name);
        outprf(w10_target->user);
        prfmsg(0x491,w10_current->name,w10_target->name);
        wld_02_d16a(w10_target);
    } else {
        wld_02_e807(0x4bb);
        prfmsg(0x492,w10_current->name);
        wld_02_d09e();
    }
    return 0;
}
int far _loadds wld_02_cfbd(void)
{
    wld_02_e60d();
    wld_02_e505();
    if (margc == 1) {
        wld_02_e807(0x4bc);
        prfmsg(0x493,w10_current->name);
        wld_02_d09e();
    } else if ((w10_target = wld_02_e398(margv[1])) != 0) {
        wld_02_e807(0x4bd);
        prfmsg(0x494,w10_current->name);
        outprf(w10_target->user);
        prfmsg(0x495,w10_current->name,w10_target->name);
        wld_02_d16a(w10_target);
    } else {
        wld_02_e807(0x4be);
        prfmsg(0x496,w10_current->name);
        wld_02_d09e();
    }
    return 0;
}
void far _loadds wld_02_d09e(void)
{
    W10Actor far *p;
    for (p=w10_current->room->head; p; p=p->next) {
        if (p != w10_current) outprf(p->user);
    }
    clrprf();
}
