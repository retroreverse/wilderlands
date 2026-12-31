#include "gcomm.h"
#include "majorbbs.h"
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
#pragma option -k-
void far wld_02_d81c(void);
extern char near str_0x2233[],str_0x2240[],str_0x224e[];
extern int far shard_nterms;
extern int far shard_usrnum;
/* Address-based layouts local to this shard; offsets follow the instructions. */
typedef struct R R;
int far wld_02_de7b(R far *);
typedef struct L L;
struct L { char far *name; char pad04[8]; R far *head; int count; unsigned char items[6]; int exits[6]; int kind; unsigned char skills[18]; int skill_count; char pad3a[4]; };
struct R { char pad00[0x1e]; char name[0x32]; R far *next; int terminal; unsigned flags; char pad58[6]; L far *location; char pad62[14]; int count; char pad72[0x18]; L far *inventory[12]; long mask; char padbe[0x3b]; int defense; char padfb[0x40]; };
typedef char part11_record_extent[(sizeof(R)==0x13b)?1:-1];
typedef char part11_location_extent[(sizeof(L)==0x3e)?1:-1];
extern R far * near current_record;
extern R far * near record_base;
extern L far * near seen_records[17];
extern int near seen_count;
extern char near str_0x83[];
extern char near str_0x5b[];
extern char near str_0x3d[];
extern char near str_0x2260[];
extern char near str_0x225c[];
extern char near str_0x2230[];
extern char near str_0x222d[];
extern char near str_0x222a[];
extern char near str_0x2227[];
extern char near str_0x2224[];
extern char near str_0x2221[];
extern char near str_0x220c[];
extern char near str_0x2022[];
void far wld_02_d31f(L far *);
typedef struct { char bytes[30]; } ITEMNAME;
extern ITEMNAME far item_names[];
char far * far wld_02_dbd0(void far *);
typedef struct { char bytes[34]; } SKILLNAME;
extern SKILLNAME far skill_names[];
char far * far wld_02_de44(void far *);
extern L far locations[];
int far wld_02_d3bc(L far *,unsigned);
void far wld_02_d8e1(R far *);
void far wld_02_dd82(R far *);
void far wld_02_dc91(R far *);
int far wld_02_4411(int,int);
void far wld_02_2710(int);
typedef struct { char far *name; int unused04; int strength; int half; char pad0a[2]; int special; int msg; char far *desc; int bonus; char pad16[12]; } SKILL;
typedef char part11_skill_extent[(sizeof(SKILL)==0x22)?1:-1];
extern SKILL far skills[];
char far * far wld_02_da47(int);
void far wld_02_dadb(R far *);
void far wld_02_deed(R far *);
char far * far wld_02_df0f(R far *);
char far * far wld_02_de23(int);
/* Complete caller context, following the helper-copy convention in part04.
 * These two original functions are outside part11 coverage. Defining them
 * before d52a lets BCC emit its four-byte same-unit far calls. */
int far wld_02_eb03(void);
void far wld_02_d492(R far *,char far *);
void far wld_02_d52a(R far *,L far *,char far *);
/* Roll the requested dice and return their sum. */
int far _loadds wld_02_4411(int sides,int count) {
 int seed,die,i,total;
 total=0;
 if(sides<1) return 0;
 seed=wld_02_eb03();srand(seed);
 i=0;
 while(i<count) { die=rand()%sides+1;total+=die;i++; }
 return total;
}
/* Apply incoming damage to the acting character. */
void far _loadds wld_02_2710(int damage) {
 if(((*(int far *)((char far *)(current_record)+(98)))-=damage)<=0) {
  prfmsg(DIED);outprf(shard_usrnum);
  (*(int far *)((char far *)(current_record)+(126)))=(*(int far *)((char far *)(current_record)+(128)))=0;
  (*(int far *)((char far *)(current_record)+(100)))=(*(int far *)((char far *)(current_record)+(100)))-wld_02_4411(5,1);
  (*(int far *)((char far *)(current_record)+(98)))=(*(int far *)((char far *)(current_record)+(100)))/2;
  wld_02_d492(current_record,getmsg(PDIED));
  wld_02_d52a(current_record,&locations[23],getmsg(BORNAG));
 }
}
/* Send to other occupants whose flags match the audience mask. */
void far _loadds wld_02_d0fa(R far *r, long mask) {
 R far *p;
 for (p=r->location->head; p; p=p->next)
  if(p!=r && (p->mask & mask)) outprf(p->terminal);
 clrprf();
}
/* Exclude both the actor and the named player from the room message. */
void far _loadds wld_02_d16a(R far *r) {
 R far *p;
 for(p=current_record->location->head;p;p=p->next)
  if(p!=current_record && p!=r) outprf(p->terminal);
 clrprf();
}
/* Send the output buffer to every occupant and clear it. */
void far _loadds wld_02_d1d6(L far *l) {
 R far *p;
 for(p=l->head;p;p=p->next) outprf(p->terminal);
 clrprf();
}
/* Send the output buffer to every active player and clear it. */
void far _loadds wld_02_d21b(void) {
 int i; R far *p;
 for(i=0,p=record_base;i<shard_nterms;i++,p++) if(p->flags&2) outprf(p->terminal);
 clrprf();
}
/* Start a nearby broadcast with the actor's room already visited. */
void far _loadds wld_02_d26a(void) {
 seen_count=1; seen_records[0]=current_record->location; wld_02_d31f(current_record->location);
}
/* Extend the broadcast search through adjacent rooms. */
void far _loadds wld_02_d29f(void) {
 wld_02_d31f(&locations[current_record->location->exits[0]]);
 wld_02_d31f(&locations[current_record->location->exits[1]]);
 wld_02_d31f(&locations[current_record->location->exits[2]]);
 wld_02_d31f(&locations[current_record->location->exits[3]]);
}
/* Visit the exits of a room unless it is the unused room slot. */
void far _loadds wld_02_d31f(L far *l) {
 if(l!=&locations[255]) {
  wld_02_d3bc(&locations[l->exits[0]],l->exits[0]);
  wld_02_d3bc(&locations[l->exits[1]],l->exits[1]);
  wld_02_d3bc(&locations[l->exits[2]],l->exits[2]);
  wld_02_d3bc(&locations[l->exits[3]],l->exits[3]);
 }
}
/* Local register allocation, loop and dead-code optimization. */
#pragma option -Oe -Ol -Ob
/* Record a valid unseen room and broadcast to it once. */
int far _loadds wld_02_d3bc(L far *l,unsigned n) {
 int i; L far * far *p;
 if(l!=&locations[255] && n<=30000) {
  i=0;p=seen_records;
  while(i<seen_count) { if(*p==l) return 0; i++;p++; }
  *p=l; seen_count++; wld_02_d1d6(l);
 }
 return 0;
}
#pragma option -O-bel
/* Translate character flags into the mask observers must match. */
long far _loadds wld_02_d430(long flags) {
 long mask;
 if(flags&0x800L) mask=0L;
 else if(flags&0x400L) mask=0x1000L;
 else if(flags&4L) mask=0x1002L;
 else mask=16L;
 return mask;
}
/* Unlink the character from the room and announce the departure. */
void far _loadds wld_02_d492(R far *r, char far *s) {
 R far * far *p;
 prf(str_0x220c,r->name,s);
 wld_02_d0fa(r,wld_02_d430(r->mask));
 for(p=&r->location->head;*p!=r;p=&(*p)->next) ;
 *p=r->next;
}
/* Link the character into the destination and announce arrival. */
void far _loadds wld_02_d52a(R far *r,L far *l,char far *s) {
 int i,j;
 r->next=l->head;l->head=r;r->location=l;
 prf(str_0x220c,r->name,s);wld_02_d0fa(r,wld_02_d430(r->mask));
 if(r->flags&1) { prfmsg(COLOR1); prfmsg(YOUR,r->location->name); }
 else { prfmsg(COLOR1);prfmsg(*(int far *)((char far *)r->location+4)); }
 prfmsg(COLOROFF);wld_02_d81c();wld_02_d8e1(r);wld_02_dd82(r);wld_02_dc91(r);
 if((current_record->location->kind!=1 || current_record->location->kind!=2 || current_record->location->kind!=21)
    && current_record->location->skill_count>0 && wld_02_4411(4,1)==1) {
  i=wld_02_4411(current_record->location->skill_count,1)-1;
  if(skills[current_record->location->skills[i]].strength>2) {
   j=wld_02_4411(5,1)+skills[current_record->location->skills[i]].bonus+skills[current_record->location->skills[i]].half/2-current_record->defense;
   if(j>0) {prfmsg(MSTRATTK,skills[current_record->location->skills[i]].name,skills[current_record->location->skills[i]].desc,j);wld_02_2710(j);}
   else prfmsg(MSTMISS,skills[current_record->location->skills[i]].name);
  }
 }
 if(current_record->location->skill_count>0 && skills[current_record->location->skills[0]].special==1 && wld_02_4411(3,1)==1)
  prfmsg(skills[current_record->location->skills[0]].msg);
 outprf(r->terminal);
}
/* List the available directions out of the current room. */
void far _loadds wld_02_d81c(void) {
 prfmsg(EXITS);
 if(current_record->location->exits[0]!=255) prf(str_0x2221);
 if(current_record->location->exits[1]!=255) prf(str_0x2224);
 if(current_record->location->exits[2]!=255) prf(str_0x2227);
 if(current_record->location->exits[3]!=255) prf(str_0x222a);
 if(current_record->location->exits[4]!=255) prf(str_0x222d);
 if(current_record->location->exits[5]!=255) prf(str_0x2230);
 prf(str_0x2022);
}
/* List other characters visible to the observer. */
void far _loadds wld_02_d8e1(R far *r) {
 unsigned char far *p; char text[16]; int i,n;
 if(r->mask&8L) {
  if(r->location->kind==1 || r->location->kind==9 || r->location->kind==10) strcpy(text,str_0x2233);
  else if(r->location->kind==21) strcpy(text,str_0x2240);
  else strcpy(text,str_0x224e);
  p=r->location->items;
  n=r->location->count;
  switch(n) {
  case 0: prfmsg(ITMLST1,text);break;
  case 1: prfmsg(ITMLST2,wld_02_da47(p[0]),text);break;
  case 2: prfmsg(ITMLST3,wld_02_da47(p[0]));prfmsg(ITMLST4,wld_02_da47(p[1]),text);break;
  default: prfmsg(ITMLST5);for(i=0;i<n-1;i++) prfmsg(ITMLST6,wld_02_da47(p[i]));
   prfmsg(ITMLST7,wld_02_da47(p[n-1]),text);break;
  }
 }
}
/* Look up the item by index and prepend its indefinite article. */
char far * far _loadds wld_02_da47(int n) {
 return wld_02_dbd0(&item_names[n]);
}
/* Show the items the player is carrying. */
int far _loadds wld_02_da68(void) {
 prfmsg(INVPRT1);wld_02_dadb(current_record);outprf(shard_usrnum);
 if(current_record->flags&2) { prfmsg(INVPRT2,(char far *)current_record+0x32,(char far *)current_record+0x5a);wld_02_d0fa(current_record,16L); }
 return 0;
}
/* List the items carried by the selected character. */
void far _loadds wld_02_dadb(R far *r) {
 L far * far *p; int n,last; int i;
 p=r->inventory;
 switch(n=r->count) {
 case 0:prfmsg(INVUTL1);break;
 case 1:prfmsg(INVUTL2,wld_02_dbd0(p[0]));break;
 case 2:prfmsg(INVUTL3,wld_02_dbd0(p[0]));prfmsg(INVUTL4,wld_02_dbd0(p[1]));break;
 default:for(i=0;i<(last=n-1);i++) prfmsg(INVUTL5,wld_02_dbd0(p[i]));
  prfmsg(INVUTL6,wld_02_dbd0(p[last]));break;
 }
}
/* Format an item name with its indefinite article. */
char far * far _loadds wld_02_dbd0(void far *v) {
 if((*(unsigned far *)((char far *)((L far *)v)+0x12))&16) strcpy(str_0x3d,str_0x225c); else strcpy(str_0x3d,str_0x2260);
 strcat(str_0x3d,((L far *)v)->name); return str_0x3d;
}
/* Choose "a" or "an" from the first letter and build the phrase. */
char far * far _loadds wld_02_dc18(char far *s) {
 switch(tolower(*(unsigned char far *)s)) {
 case 'a': case 'e': case 'i': case 'o': case 'u': strcpy(str_0x5b,str_0x225c);break;
 default: strcpy(str_0x5b,str_0x2260);break;
 }
 strcat(str_0x5b,s);return str_0x5b;
}
/* List the items lying in the character's room. */
void far _loadds wld_02_dc91(R far *r) {
 int n,i;
 if(r->mask&16L) {
  wld_02_deed(r);
  switch(n=wld_02_de7b(r)) {
  case 1:prfmsg(SEEP1,wld_02_df0f(r)+30);break;
  case 2:prfmsg(SEEP2,wld_02_df0f(r)+30,wld_02_df0f(r)+30);break;
  default:prfmsg(SEEP3);for(i=0;i<n-1;i++) prfmsg(SEEP4,wld_02_df0f(r)+30);
   prfmsg(SEEP5,wld_02_df0f(r)+50);break;
  case 0:;
  }
 }
}
/* Fold the switch dispatch directly into its two live cases. */
#pragma option -Ob
/* List the monsters in the character's room. */
void far _loadds wld_02_dd82(R far *r) {
 unsigned char far *p; int i,n;
 p=r->location->skills;n=r->location->skill_count;
 switch(n) {
 case 1:prfmsg(MON1,wld_02_de23(p[0]));break;
 default:prfmsg(ITMLST5);for(i=0;i<n-1;i++) prfmsg(MON3,wld_02_de23(p[i]));
  prfmsg(MON4,wld_02_de23(p[n-1]));break;
 case 0:;
 }
}
#pragma option -O-b
/* Look up the display name for a monster type. */
char far * far _loadds wld_02_de23(int n) {
 return wld_02_de44(&skill_names[n]);
}
/* Build the possessive form of an item name. */
char far * far _loadds wld_02_de44(void far *v) {
 strcpy(str_0x83,str_0x2260);strcat(str_0x83,((L far *)v)->name);return str_0x83;
}
/* Count occupants visible to the selected character. */
int far _loadds wld_02_de7b(R far *r) {
 R far *p; int n;
 p=r->location->head;
 for(n=0;p;p=p->next) if(p!=r && (!(p->mask&4L) || (r->mask&2L))) n++;
 return n;
}
