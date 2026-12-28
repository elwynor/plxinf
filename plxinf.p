/***************************************************************************
 *   PLXINF.P   V6.1.0                                     INFINITY COMPLEX *
 *   Function Prototypes                                                   *
 *                                                                         *
 *   Copyright (C) 2026 Elwynor Technologies. All Rights Reserved.         *
 *   Originally by Steve Neal, Parallax Development Corp.                  *
 *                                                                         *
 *   Description:    Infinity Complex is a role-playing game modeled after *
 *                   Brave New World and Logans Run. It's set in a         *
 *                   futuristic complex run by MASTER CONTROL, a lunatic   *
 *                   computer. The object is to survive and prosper.       *
 *                                                                         *
 *                                                       Steve Neal 8/8/88 *   
 *                   WG3.2+                        - R. Hadsall 02/25/2021 *
 *                   MBBS10+                       - R. Hadsall 04/18/2023 *
 ***************************************************************************/

/* plxinf.c */

VOID startall(VOID);
SHORT infinity(VOID);
VOID infstat(VOID);
VOID infhup(VOID);
VOID infday(VOID);
VOID infidel(CHAR *name);
VOID infdn(VOID);
SHORT initplyr(SHORT usrnum);
SHORT die(VOID);
SHORT teamcheck(VOID);
SHORT prepex(VOID);
SHORT prepent(VOID);
SHORT penalty(struct player *who);
SHORT register_inf(struct infmodule *mod);
SHORT inf_addmodule(struct infmodule *mod,SHORT modno);
VOID inf_eventhandler(SHORT modno,struct event *et,SHORT eventno);
VOID EXPORT endplxinf(VOID);

/* plxitim.c */

VOID EXPORT startplxitim(VOID);
SHORT initime(VOID);
VOID timehand(VOID);
SHORT addact(SHORT type,SHORT whowhere);
SHORT revact(SHORT type,SHORT whowhere);
SHORT delact(SHORT type);
SHORT queract(SHORT type);
SHORT delevent(SHORT what);
SHORT actdown(VOID);
SHORT expllist(SHORT roomno, SHORT strength, SHORT dir, USHORT plyrnum);
SHORT exserve(VOID);
SHORT time_event_add(SHORT owner,SHORT type,SHORT who,SHORT where,SHORT plyrnum,SHORT param,SHORT delay);
SHORT time_event_change(SHORT eventno,SHORT owner,SHORT type,SHORT who,SHORT where,SHORT plyrnum,SHORT param,SHORT delay);
SHORT time_event_who(SHORT eventno,SHORT who,SHORT where);
SHORT time_event_del(SHORT eventno);
VOID time_event_service(VOID);
SHORT time_eventhandler(struct event *ev,SHORT eventno);
VOID time_addsmoke(SHORT where,SHORT dur);
SHORT is_smoke(struct broom *where);
struct event *time_event_ask(SHORT eventno);
VOID EXPORT endplxitim(VOID);

/* plxirco.c */

VOID EXPORT startplxirco(VOID);
struct broom *roomshow(USHORT **loadpt,USHORT **rmar);
struct broom *qsrooms(SHORT errnum,SHORT roomno);
struct broom *qscoods(SHORT nc,SHORT ec,SHORT uc);
VOID load(struct broom *where);
struct broom *clrroom(VOID);
struct broom *findroom(SHORT groomno);
VOID preproom(VOID);
VOID saveroom(VOID);
struct broom *findcood(SHORT north,SHORT east,SHORT up);
VOID clrmisc(VOID);
SHORT plyrsee(struct player *who,struct broom *where);
SHORT plycount(struct broom *where);
SHORT plyrlist(struct broom *where,CHAR *desc); VOID seeplyrs(struct broom *where);
VOID seeplyrs(struct broom *where);
SHORT addarea(SHORT area,CHAR effect);
SHORT delarea(SHORT area,CHAR effect);
SHORT querarea(SHORT area,CHAR effect);
VOID reseteff(SHORT area);
VOID setroom(struct broom *where);
SHORT makeroom(SHORT xcood,SHORT ycood,SHORT ucood);
SHORT rpath(SHORT start,SHORT dir,SHORT dist);
struct broom *gethome(VOID);
SHORT etecount(struct broom *where);
VOID radarou(VOID);
VOID makecache(VOID);
struct broom *froom(VOID);
SHORT makecrc(SHORT index);
VOID rco_addsmoke(struct broom *where);
VOID rco_clearsmoke(VOID);
VOID crctest(VOID);
VOID EXPORT endplxirco(VOID);

/* plxicmd.c */

VOID EXPORT startplxicmd(VOID);
struct key *binary(CHAR *key,struct key table[],SHORT length);
VOID playinf(VOID);
SHORT isvowel(CHAR c);
VOID gerundm(SHORT word);
SHORT plyrtarg(SHORT word);
struct player *inf_plyrtarg(struct player *who,CHAR *targ);
CHAR *article(CHAR *word);
CHAR *capital(CHAR *word);
VOID suirou(VOID);
VOID EXPORT endplxicmd(VOID);

/* plxicmb.c */

VOID EXPORT startplxicmb(VOID);
VOID laserper(struct player *who,SHORT strength);
VOID hurtplyr(struct player *who,SHORT damage);
VOID shootrou(VOID);
SHORT explplyr(struct player *who,SHORT what);
VOID hurtrest(struct player *who,SHORT strength);
VOID hurtroom(struct broom *where,SHORT strength);
VOID hurtarea(struct broom *where,SHORT strength);
VOID explroom(struct broom *where,SHORT what);
VOID armrou(VOID);
VOID disrou(VOID);
SHORT grenact(SHORT which,SHORT offset);
VOID outexpl(struct broom *where,SHORT strength);
VOID wtcrou(VOID);
VOID kikrou(VOID);
VOID stunplyr(struct player *who,SHORT dam);
VOID attrou(VOID);
VOID clubrou(VOID);
VOID explo(struct broom *where,SHORT strength,SHORT dir);
SHORT damwall(struct broom *where,SHORT strength,SHORT dir);
VOID bomb(struct broom *where,SHORT set);
VOID explrock(struct broom *where,SHORT dir);
VOID minexpl(struct broom *where);
VOID comb_explroom(struct broom *where,SHORT which,SHORT param);
VOID comb_explplyr(struct player *who,SHORT which,SHORT param);
SHORT comb_collateral(struct broom *where,SHORT intensity);
VOID EXPORT endplxicmb(VOID);

/* plxicmp.c */

VOID EXPORT startplxicmp(VOID);
VOID prepteam(VOID);
VOID preteam(VOID);
VOID subteam(struct player *plyr);
VOID askrou(VOID);
VOID querou(VOID);
SHORT signsec(SHORT broomno);
CHAR *signreq(SHORT broomno);
VOID signmake(SHORT broomno,CHAR seclevel,CHAR *text);
SHORT formteam(SHORT plyrno,CHAR *name);
SHORT addteam(SHORT teamno,SHORT plyrno);
CHAR *teamreq(SHORT teamno);
SHORT teamcount(SHORT teamno);
VOID teamrost(SHORT teamno);
VOID delmember(SHORT teamno,SHORT plyrno);
VOID delteam(SHORT teamno);
VOID addscore(SHORT teamno,SHORT score);
LONG scorereq(SHORT teamno);
VOID gethigh(VOID);
VOID savehigh(VOID);
VOID highreq(VOID);
VOID clearteam(VOID);
VOID addpscore(struct player *who,SHORT score);
SHORT searchanum(SHORT areano);
VOID addanum(SHORT areano);
SHORT checkanum(SHORT areano);
VOID highanum(VOID);
VOID makearea(SHORT which,SHORT dir,SHORT areano);
SHORT createarea(SHORT roomno,SHORT dir);
VOID cleancorr(VOID);
VOID manuarea0(VOID);
SHORT comp_gethandle(CHAR *module);
SHORT comp_loaditems(VOID);
SHORT comp_saveitem(SHORT itemno,struct pitem *item);
SHORT comp_upditem(SHORT itemno,struct pitem *item);
SHORT getlib(struct libentry *buffer,VOID *key,SHORT keyno);
VOID dellib(VOID);
VOID updlib(struct libentry *buffer);
VOID EXPORT endplxicmp(VOID);

/* plxicom.c */

VOID EXPORT startplxicom(VOID);
VOID comroom(VOID);
struct broom *putpart(VOID);
VOID EXPORT endplxicom(VOID);

/* plxiinq.c */

VOID EXPORT startplxiinq(VOID);
VOID prepinq(VOID);
VOID movespinq(VOID);
VOID readywep(VOID);
VOID dospinq(VOID);
VOID outprbi(INT chan);
VOID outprb(SHORT chan); /* SCHAR chan */
VOID writesp(SHORT whom); /* CHAR whom */
SHORT chksht(VOID);
VOID unsht(struct player *who);
VOID addchar(struct player *who);
VOID subchar(struct player *who);
VOID movechar(struct player *who1,struct player *who2);
VOID muckdoor(struct player *who);
VOID inqtrack(struct player *who,struct broom *where);
VOID chktrack(VOID);
VOID blastem(struct player *blaster,struct player *blastee);
VOID reinforce(struct player *target);
VOID inqgren(VOID);
SHORT moved(struct player *who);
VOID addmoved(struct player *who);
VOID clearmoved(struct player *who);
VOID setdest(struct player *who,struct broom *where);
VOID setproj(VOID);
VOID inflog(CHAR *what);
VOID infcount(VOID);
VOID pickfight(VOID);
VOID EXPORT endplxiinq(VOID);

/* plxirou.c */

VOID EXPORT startplxirou(VOID);
SHORT visroom(struct broom *where);
VOID lokrou(VOID);
VOID sayrou(VOID);
VOID whsrou(VOID);
SHORT chekfall(struct player *who);
SHORT chekjet(struct player *who);
VOID glurou(VOID);
VOID statrou(VOID);
VOID descrou(VOID);
VOID helprou(VOID);
VOID whorou(VOID);
VOID itmrou(VOID);
VOID thwrou(VOID);
VOID reprou(VOID);
VOID reqrou(VOID);
SHORT reqgoof(VOID);
VOID formrou(VOID);
VOID recrou(VOID);
VOID accrou(VOID);
VOID rosrou(VOID);
VOID ejerou(VOID);
VOID resrou(VOID);
VOID disbrou(VOID);
VOID radrou(VOID);
VOID rptrou(VOID);
VOID paintrou(VOID);
VOID rocketrou(VOID);
VOID annourou(VOID);
VOID ablerou(VOID);
SHORT abable(SHORT cost);
VOID integrou(VOID);
VOID telerou(VOID);
VOID locaterou(VOID);
VOID directrou(VOID);
VOID warnrou(VOID);
VOID rechargerou(VOID);
CHAR *inf_parsename(SHORT begin);
VOID EXPORT endplxirou(VOID);

/* plxiatt.c */

VOID EXPORT startplxiatt(VOID);
SHORT dexchk(struct player *who,SHORT diff);
SHORT cmpatt(CHAR act,CHAR pas,SHORT diff); // CHAR diff
VOID EXPORT endplxiatt(VOID);

/* plxiout.c */

VOID EXPORT startplxiout(VOID);
VOID outnoise(SHORT dir);
VOID outdir(SHORT dir);
VOID outrest(struct player *who);
VOID outbut2(struct player *who);
VOID outnear(VOID);
VOID outdist(SHORT min,SHORT max,CHAR *text);
VOID clrprfd(VOID);
VOID outsee(struct broom *where);
VOID outsbut2(struct broom *where,struct player *who);
VOID outarea(SHORT area);
VOID outall(VOID);
VOID outroom(struct broom *where);
VOID outteam(SHORT teamno);
VOID EXPORT endplxiout(VOID);

/* plxidef.c */


/* plxiutl.c */

VOID EXPORT startplxiutl(VOID);
SHORT cantsee(struct broom *where);
SHORT isopen(struct broom *rmpt,SHORT dir);
SHORT isclos(struct broom *rmpt,SHORT dir);
SHORT samedir(SHORT word);
VOID pinvrou(VOID);
VOID pinvutl(struct player *who);
SHORT opendor(SHORT dir);
VOID opnrou(VOID);
VOID clsrou(VOID);
SHORT closdor(SHORT dir);
VOID unparse(SHORT word);
SHORT isnear(struct player *who);
struct player *findname(CHAR *name);
SHORT overlap(struct broom *where1,struct broom *where2);
SHORT seeable(struct broom *where);
VOID xitroom(struct player *who,CHAR *xitdesc);
VOID entroom(struct player *who,struct broom *where,CHAR *entdesc);
struct player *fndplyr(CHAR *name);
VOID bagprep(VOID);
VOID teleport(struct player *who);
VOID newcache(VOID);
VOID annocache(VOID);
VOID saynope(SHORT chan);
//CHAR *strrchr(const CHAR *stg,SHORT c);
VOID icfmt(CHAR *dest,INT size,const CHAR *fmt,...);
VOID iclower(CHAR *s);
SHORT icshort(LONG v);
SHORT icatoi(const CHAR *s);
CHAR icchar(INT v);
SCHAR icschar(INT v);
SHORT plyridx(struct player *who);
VOID EXPORT endplxiutl(VOID);

/* plxiut2.c */

VOID EXPORT startplxiut2(VOID);
VOID movrou(VOID);
VOID mrou(SHORT dir);
SHORT ispassi(struct broom *where,SHORT dir);
SHORT issee(struct broom *where,SHORT dir);
VOID fallplyr(struct player *who);
VOID fallitem(struct broom *where,SHORT which);
struct player *victim(struct broom *where);
USHORT distanci(struct broom *from,struct broom *to);
CHAR *directioi(struct broom *from,struct broom *to);
VOID EXPORT endplxiut2(VOID);

/* plxiico.c */

VOID EXPORT startplxiico(VOID);
struct pitem *pritems(SHORT item);
SHORT fritem(struct broom *where);
SHORT plaritm(SHORT what,SHORT stat); // CHAR stat
SHORT shokitem(SHORT what);
VOID itmfail(struct player *who,SHORT which);
VOID rmpitm(struct player *who,SHORT which);
VOID rdypitm(VOID);
VOID gekrou(VOID);
VOID getrou(VOID);
VOID drprou(VOID);
SHORT ico_name_fnditem(SHORT *ptr,CHAR *name);
SHORT fnditem(SHORT *ptr,SHORT what);
VOID rmritm(struct broom *where,SHORT which);
SHORT fndwhich(SHORT word);
struct pitem *newitm(SHORT proto);
VOID delitm(SHORT what);
VOID ico_prepitem(VOID);
VOID ico_resizeitem(VOID);
SHORT ico_additem(struct pitem *item);
SHORT notake(SHORT item);
SHORT ico_fnditem(CHAR *name);
VOID EXPORT endplxiico(VOID);

/* plxiset.c */

VOID EXPORT startplxiset(VOID);
VOID rs(VOID);
VOID crebar(VOID);
VOID xroom(VOID);
VOID buggy(VOID);
VOID coodset(VOID);
VOID roomcret(VOID);
VOID roommod(SHORT what);
VOID roomwall(VOID);
VOID actshow(VOID);
VOID exshow(VOID);
VOID stealadd(VOID);
/* USHORT APIENTRY stolenadd(CHAR *keyuid,CHAR *tckstg,SHORT real); */
VOID showlibbuf(VOID);
VOID EXPORT endplxiset(VOID);
