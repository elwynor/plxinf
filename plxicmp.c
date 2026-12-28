/***************************************************************************
 *   PLXICMP.C   V6.1.0                                  INFINITY COMPLEX *
 *   MASTER CONTROL handler and library interface                          *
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

#include "gcomm.h"
#include "majorbbs.h"
/* V10 keeps string literals read-only: DFA keys must be in writable memory. */
static CHAR litkey_[64];
static CHAR blanksign[81];
#include "plxiglb.h"
#include "plxidef.h"
#include "plxinf.h"

extern SCHAR roll,rd;

DFAFILE *libfile=NULL;
extern DFAFILE *iplyr,*rmfile;

static struct libentry entry;

#define LIBBUFSIZE 10
/*static*/ struct libentry libbuf[LIBBUFSIZE];

static CHAR keyp[25]=" SIGN     \0\0\0\0\0\0\0\0\0\0\0\0\0\0";
static CHAR keyn[25]=" NAME     \0\0\0\0\0\0\0\0\0\0\0\0\0\0";
static CHAR keyt[25]=" TEAM     \0\0\0\0\0\0\0\0\0\0\0\0\0\0";

static struct score {
  SHORT teamno;
  SHORT pad;
  LONG score;
  } highscore[10];

static struct iscore {
  USHORT plyrnum;
  SHORT pad;
  LONG score;
} hiscore[10];

static SHORT toparea=30;


//CHAR *itoa(SHORT value, CHAR *string,SHORT radix);

static struct tscore {
  SHORT teamno;
  ULONG score;
} *tscores;


//CHAR *itoa(SHORT value, CHAR *string,SHORT radix);

VOID EXPORT startplxicmp(VOID)
{
}


VOID EXPORT prepteam(VOID)
{
  tscores = (struct tscore *)alcmem(pterms*sizeof(struct tscore));
}


VOID EXPORT preteam(VOID)
{
  SHORT i;

  if (plyrpt->team) {                                           /* T MOD */
    for (i=0; i < pterms; i++) {
      if (tscores[i].teamno == plyrpt->team) {
	return;
      }
    }
    for (i=0; i < pterms; i++) {
      if (tscores[i].teamno == 0) {
	break;
      }
    }
    if (i < pterms) {
      tscores[i].score = scorereq(plyrpt->team);
      tscores[i].teamno = plyrpt->team;
    }
  }
}


VOID EXPORT subteam(struct player *plyr2)
{
  SHORT i;
  LONG *teamscore=(LONG *)entry.info;

  if (plyr2->team) {
    for (i=0; i < pterms; i++) {
      if (plyr2->team == player[i].team && plyr2 != &player[i] ) {
	return;
      }
    }
    for (i=0; i < pterms; i++) {
      if (tscores[i].teamno == plyr2->team) {
	break;
      }
    }
    if (i < pterms) {
      stlcpy(&keyn[5],spr("%d",plyr2->team),sizeof(keyn)-5);
      dfaSetBlk(libfile);
      /*if (acqbtv(&entry,keyn,0)) {*/
      if (getlib(&entry,keyn,0)) {
	*teamscore=tscores[i].score;
	/*updbtv(&entry);*/
	updlib(&entry);
      }
      tscores[i].teamno = 0;
      tscores[i].score = 0L;
      dfaRstBlk();
    }
  }
}


VOID EXPORT askrou(VOID)
{
  dfaSetBlk(libfile);

  unparse(1);
  iclower(margv[1]);
  /*if (acqbtv(&entry,margv[1],0)) {*/
  if (getlib(&entry,margv[1],0)) {
    if (entry.seclevel > plyrpt->seclevel) {
      prfmsg(UNAVAIL);
      outprb(plyrpt->channel);
    }
    else {
      prf("\r%s: %s\r",capital(entry.key),entry.info);
      outprb(plyrpt->channel);
    }
  }
  else {
    prfmsg(NOINFO);
    outprb(plyrpt->channel);
  }
}


VOID EXPORT querou(VOID)
{
  SHORT i;

  for (i=0; i < MAXITM && plyrpt->room->features[i] != TERMINAL; i++);
  if (i==MAXITM) {
    prfmsg(NOTERM);
    outprb(plyrpt->channel);
  }
  else {
    askrou();
  }
}


SHORT EXPORT signsec(SHORT broomno)
{
  dfaSetBlk(libfile);
  stlcpy(&keyp[5],spr("%d",broomno),sizeof(keyp)-5);
  /*if (acqbtv(&entry,keyp,0)) {*/
  if (getlib(&entry,keyp,0)) {
    return(entry.seclevel);
  }
  else {
    return(-1);
  }
}


CHAR * EXPORT signreq(SHORT broomno)
{
  dfaSetBlk(libfile);
  stlcpy(&keyp[5],spr("%d",broomno),sizeof(keyp)-5);
  if (getlib(&entry,keyp,0)) {
  /*if (acqbtv(&entry,keyp,0)) {*/
    return(entry.info);
  }
  else {
    stlcpy(blanksign,getmsg(BLANK),sizeof(blanksign));
    return(blanksign);
  }
}


VOID EXPORT signmake(SHORT broomno,CHAR seclevel,CHAR *text)
{
  CHAR *strcpy();

  dfaSetBlk(libfile);
  stlcpy(&keyp[5],spr("%d",broomno),sizeof(keyp)-5);
  entry.seclevel=seclevel;
  strcpy(entry.key,keyp);
  strcpy(entry.info,text);
  if (dfaAcqEQ(NULL,keyp,0)) {
    /*updbtv(&entry);*/
    updlib(&entry);
  }
  else {
    dfaInsert(&entry);
  }
}


SHORT EXPORT formteam(SHORT plyrno,CHAR *name)
{
  LONG *teamscore=(LONG *)entry.info;
  SHORT *plyn=(SHORT *)entry.info;
  SHORT i;

  dfaSetBlk(libfile);

  if (dfaQueryEQ(name,2)) {
    return(0);
  }

  for (i=0; i < pterms; i++) {                /* T MOD */
    if (tscores[i].teamno==0) {                /* T MOD */
      tscores[i].teamno = plyrno;              /* T MOD */
      tscores[i].score = 0L;                   /* T MOD */
      break;                                  /* T MOD */
    }                                         /* T MOD */
  }                                           /* T MOD */

  stlcpy(&keyn[5],spr("%d",plyrno),sizeof(keyn)-5);
  *teamscore=0L;
  stlcpy(entry.key,keyn,sizeof(entry.key));
  entry.seclevel=1;
  stlcpy(&entry.info[sizeof(LONG)],name,sizeof(entry.info)-sizeof(LONG));
  stlcpy(&entry.info[strlen(name)+sizeof(LONG)+1],plyrpt->plyrid,
         sizeof(entry.info)-(strlen(name)+sizeof(LONG)+1));
  dfaInsert(&entry);

  stlcpy(&keyt[5],spr("%d",plyrno),sizeof(keyt)-5);
  stlcpy(entry.key,keyt,sizeof(entry.key));
  /*strncpy(entry.info,plyn,2);*/
  *plyn=plyrno;
  dfaInsert(&entry);
  return(1);
}


SHORT EXPORT addteam(SHORT teamno,SHORT plyrno)
{
  SHORT *plyn=(SHORT *)entry.info;

  dfaSetBlk(libfile);

  stlcpy(&keyt[5],spr("%d",teamno),sizeof(keyt)-5);
/*  if (acqbtv(&entry,keyt,0)) { */
  if (getlib(&entry,keyt,0)) {
    if (entry.seclevel < teamsize) {
      *(plyn+entry.seclevel++)=plyrno;
      /*updbtv(&entry);*/
      updlib(&entry);
      return(1);
    }
  }
  return(0);
}


CHAR * EXPORT teamreq(SHORT teamno)
{
  dfaSetBlk(libfile);

  stlcpy(&keyn[5],spr("%d",teamno),sizeof(keyn)-5);
/*  if (acqbtv(&entry,keyn,0)) {*/
  if (getlib(&entry,keyn,0)) {
    return(&entry.info[sizeof(LONG)]);
  }
  else {
    return(" None");
  }
}


SHORT EXPORT teamcount(SHORT teamno)
{
  dfaSetBlk(libfile);

  stlcpy(&keyt[5],spr("%d",teamno),sizeof(keyt)-5);
  if (getlib(&entry,keyt,0)) {
    return(entry.seclevel);
  }
  else {
    return(0);
  }
}


VOID EXPORT teamrost(SHORT teamno)
{
  SHORT i;
  SHORT *plyno=(SHORT *)entry.info;

  dfaSetBlk(libfile);

  stlcpy(&keyt[5],spr("%d",teamno),sizeof(keyt)-5);

/*  if (acqbtv(&entry,keyt,0)) {*/
  if (getlib(&entry,keyt,0)) {
    dfaSetBlk(iplyr);
    for (i=0; i < entry.seclevel; i++) {
       if (dfaAcqEQ(&miscplyr,plyno+i,1)) {
         prf("Citizen %s",miscplyr.plyrid);
         if (miscplyr.plyrnum==teamno) prf(" (Captain)");
         prf("\r");
       }
    }
    outprb(plyrpt->channel);
    dfaRstBlk();
  }
  dfaRstBlk();
}


VOID EXPORT delmember(SHORT teamno,SHORT plyrno)
{
  SHORT *plyno=(SHORT *)entry.info;
  SHORT i;

  dfaSetBlk(libfile);

  stlcpy(&keyt[5],spr("%d",teamno),sizeof(keyt)-5);

/*  if (acqbtv(&entry,keyt,0)) {*/
  if (getlib(&entry,keyt,0)) {
    for (i=0; i < entry.seclevel; i++) {
      if (*(plyno+i)==plyrno) {
        movmem(plyno+i+1,plyno+i,(entry.seclevel-i-1)*sizeof(SHORT));
        entry.seclevel--;
	/*updbtv(&entry);*/
	updlib(&entry);
      }
    }
  }
}


VOID EXPORT delteam(SHORT teamno)
{
  SHORT i;

  dfaSetBlk(libfile);

  for (i=0; i < pterms; i++) {          /* T MOD */
    if (tscores[i].teamno == teamno) {  /* T MOD */
      tscores[i].teamno = 0;            /* T MOD */
      tscores[i].score = 0L;            /* T MOD */
    }                                   /* T MOD */
  }                                     /* T MOD */

  stlcpy(&keyt[5],spr("%d",teamno),sizeof(keyt)-5);
  stlcpy(&keyn[5],spr("%d",teamno),sizeof(keyn)-5);

  if (dfaAcqEQ(NULL,keyt,0)) {
    dellib();
    dfaDelete();
  }
  if (dfaAcqEQ(NULL,keyn,0)) {
    dellib();
    dfaDelete();
  }
  for (i=0; i < 10; i++) {
    if (highscore[i].teamno==teamno) {
      if (i==9) {
	setmem(&highscore[i],sizeof(struct score),0);
      }
      else {
	movmem(&highscore[i+1],&highscore[i],sizeof(struct score)*(10-i-1));
	setmem(&highscore[9],sizeof(struct score),0);
      }
      i--;
    }
  }
}


VOID EXPORT addscore(SHORT teamno,SHORT score)
{
  SHORT i;//=0;
  LONG *teamscore=(LONG *)entry.info;

  for (i=0; i < pterms; i++) {           /* T MOD */
    if (tscores[i].teamno == teamno) {   /* T MOD */
      tscores[i].score += score;         /* T MOD */
      *teamscore = tscores[i].score;     /* T MOD */
      break;                             /* T MOD */
    }                                    /* T MOD */
  }                                      /* T MOD */
  if (i==pterms) {                       /* T MOD */
    stlcpy(&keyn[5],spr("%d",teamno),sizeof(keyn)-5);
    dfaSetBlk(libfile);
/*    if (acqbtv(&entry,keyn,0)) {*/
    if (getlib(&entry,keyn,0)) {
      *teamscore+=score;
      /*updbtv(&entry);*/
      updlib(&entry);
    }
  }                                      /* T MOD */
  if (*teamscore > highscore[9].score) {
    for (i=0; i < 10 && highscore[i].teamno != teamno; i++);
    if (i < 10) {
      if (i < 9) {
	movmem(&highscore[i+1],&highscore[i],(9-i)*sizeof(struct score));
      }
      setmem(&highscore[9],sizeof(struct score),0);
    }
    for (i=0; highscore[i].score > *teamscore; i++);
    movmem(&highscore[i],&highscore[i+1],sizeof(struct score)*(9-i));
    highscore[i].teamno=teamno;
    highscore[i].score=*teamscore;
  }
}


LONG EXPORT scorereq(SHORT teamno)
{
  LONG *teamscore=(LONG *)entry.info;
  SHORT i;

  if (!teamno) {
    return(0L);
  }

  for (i=0; i < pterms; i++) {              /* T MOD */
    if (tscores[i].teamno == teamno) {      /* T MOD */
      return(tscores[i].score);             /* T MOD */
    }                                       /* T MOD */
  }                                         /* T MOD */

  stlcpy(&keyn[5],spr("%d",teamno),sizeof(keyn)-5);
  dfaSetBlk(libfile);
/*  if (acqbtv(&entry,keyn,0)) {*/
  if (getlib(&entry,keyn,0)) {
    return(*teamscore);
  }
  return(0L);
}


VOID EXPORT gethigh(VOID)
{
  dfaSetBlk(libfile);

  setmem(&entry,sizeof(struct libentry),0);
  stlcpy(entry.key," SCORE",sizeof(entry.key));
  if (dfaAcqEQ(&entry,entry.key,0)) {
    movmem(entry.info,highscore,sizeof(struct score)*10);
  }
  else {
    setmem(highscore,sizeof(struct score)*10,0);
  }
  setmem(&entry,sizeof(struct libentry),0);
  stlcpy(entry.key," ISCORE",sizeof(entry.key));
  if (dfaAcqEQ(&entry,entry.key,0)) {
    movmem(entry.info,hiscore,sizeof(struct iscore)*10);
  }
  else {
    setmem(hiscore,sizeof(struct iscore)*10,0);
  }
}


VOID EXPORT savehigh(VOID)
{
  dfaSetBlk(libfile);

  setmem(&entry,sizeof(struct libentry),0);
  stlcpy(entry.key," SCORE",sizeof(entry.key));
  movmem(highscore,entry.info,sizeof(struct score)*10);
  if (dfaAcqEQ(NULL,entry.key,0)) {
    /*updbtv(&entry);*/
    updlib(&entry);
  }
  else {
    dfaInsert(&entry);
  }
  setmem(&entry,sizeof(struct libentry),0);
  stlcpy(entry.key," ISCORE",sizeof(entry.key));
  movmem(hiscore,entry.info,sizeof(struct iscore)*10);
  if (dfaAcqEQ(NULL,entry.key,0)) {
    /*updbtv(&entry);*/
    updlib(&entry);
  }
  else {
    dfaInsert(&entry);
  }
}


VOID EXPORT highreq(VOID)
{
  SHORT i,j;
  struct player *who;

  prf("\rTeam/Score\r");
  for (i=0; i < 10; i++) {
    if (sameas(teamreq(highscore[i].teamno)," None")) {
      if (i==9) {
	setmem(&highscore[i],sizeof(struct score),0);
      }
      else {
	movmem(&highscore[i+1],&highscore[i],sizeof(struct score)*(10-i-1));
	setmem(&highscore[9],sizeof(struct score),0);
      }
    }
    if (highscore[i].score != 0L) {
      prf("%s %s\r",teamreq(highscore[i].teamno),ltoa(highscore[i].score));
    }
  }
  prf("\rPlayer/Score\r");
  dfaSetBlk(iplyr);
  for (i=0; i < 10; i++) {
    if (hiscore[i].score != 0L) {
      who=&miscplyr;
      for (j=0; j < pterms; j++) {
	if (player[j].plyrnum==hiscore[i].plyrnum) {
	  who=&player[j];
	  break;
	}
      }
      if (who==&miscplyr) {
	dfaAcqEQ(&miscplyr,&hiscore[i].plyrnum,1);
      }
      prf("%s %s %s",RANK(who),who->plyrid,ltoa(hiscore[i].score));
      if (i==0) {
	prf(" --- The Big Enchilada");
      }
      prf("\r");
    }
  }
  outprf(usrnum); /* OUTPRF because user may be at main menu */
}


VOID EXPORT clearteam(VOID)
{
  dfaSetBlk(libfile);

  while (dfaAcqEQ(NULL,stlcpy(litkey_,"TEAM",sizeof(litkey_)),1)) {
    dfaDelete();
  }
  while (dfaAcqEQ(NULL,stlcpy(litkey_,"NAME",sizeof(litkey_)),1)) {
    dfaDelete();
  }
  prfmsg(TEAMGONE);
  outprb(plyrpt->channel);
}


VOID EXPORT addpscore(struct player *who,SHORT score)
{
  SHORT i=0;
  LONG bigscore;

  bigscore=who->score+score;

  if ((ULONG)who->req + (ULONG)score / 5UL + 1UL < 64000UL) {
    who->req += score / 5 + 1;
  }
  else {
    who->req = 64000U;
  }
  if (bigscore > 10000L) {
    who->seclevel++;
    prfmsg(CONGRATS,RANK(who));
    bigscore-=10000L;
    outprb(who->channel);
    prfmsg(CONGRATD,RANK(who),who->plyrid,poss[who->flags.sex]);
    outall();
  }
  who->score=bigscore;
  bigscore+=who->seclevel*10000L;
  if (bigscore > hiscore[9].score) {
    while (i < 10 && hiscore[i].plyrnum != who->plyrnum) {
      i++;
    }
    if (i < 10) {
      movmem(&hiscore[i+1],&hiscore[i],(9-i)*sizeof(struct iscore));
    }
    i=0;
    while (hiscore[i].score > bigscore) {
      i++;
    }
    movmem(&hiscore[i],&hiscore[i+1],sizeof(struct iscore)*(9-i));
    hiscore[i].plyrnum=who->plyrnum;
    hiscore[i].score=bigscore;
  }
}


SHORT EXPORT searchanum(SHORT areano)
{
  SHORT i;
  SHORT *ptr=(SHORT *)entry.info;

  for (i=0; i < entry.seclevel; i++) {
    if (*(ptr+i)==areano) {
      return(1);
    }
  }
  return(0);
}


VOID EXPORT addanum(SHORT areano)
{
  SHORT i;
  SHORT *ptr=(SHORT *)entry.info;

  dfaSetBlk(libfile);

  if (entry.seclevel < 60) { /* BUG SJN BAD */
    *(ptr+entry.seclevel)=areano;
    entry.seclevel++;
    dfaAcqEQ(NULL,entry.key,0);
    /*updbtv(&entry);*/
    updlib(&entry);
  }
  else {
    i=icatoi(&entry.key[5]);
    i++;
    stlcpy(&entry.key[5],spr("%d",i),sizeof(entry.key)-5);
    entry.seclevel=1;
    *ptr=areano;
    dfaInsert(&entry);
  }
}


SHORT EXPORT checkanum(SHORT areano)
{
  SHORT i=0;
  CHAR tag[25]=" AREA0    \0\0\0\0\0\0\0\0\0\0\0\0\0\0";

  dfaSetBlk(libfile);

  while (dfaAcqEQ(&entry,&tag,0)) {
    if (areano==0) {
      highanum();
    }
    else if (searchanum(areano)) {
      return(1);
    }
    stlcpy(&tag[5],spr("%d",++i),sizeof(tag)-5);
  }
  stlcpy(&tag[5],spr("%d",--i),sizeof(tag)-5);
  return(0);
}


VOID EXPORT highanum(VOID)
{
  SHORT *ptr=(SHORT *)entry.info;
  SHORT i;

  for (i=0; i < entry.seclevel; i++) {
    if (*(ptr+i) > toparea) {
      toparea=*(ptr+i)+1;
    }
  }
}


VOID EXPORT makearea(SHORT which,SHORT dir,SHORT areano)
{
  struct broom *there;
  struct barrier nobarr;

  nobarr.barrstr=0;
  nobarr.opntype=NONE;
  nobarr.opnclos=CLOSED;
  nobarr.damaged=0;
  nobarr.stuck=0;
  nobarr.locked=0;
  nobarr.loktype=0;
  nobarr.rest=0;

  there=qsrooms(50,which);

  if ((there->area[0] && there->area[1])
    || there->descript > 3
    || there->broomno < 524
    || there->barrz[dir].barrstr==0
  || there->broomno==baseroom) {
    return;
  }
  if (there->area[0]) {
    there->area[1]=areano;
  }
  else {
    there->area[0]=areano;
  }
  there->barrz[opdir[dir]]=nobarr;
  there->descript= icchar(there->descript ? 14 : dir/2+1);
  there=qsrooms(51,there->adjrm[opdir[dir]]);
  there->barrz[dir]=nobarr;
  there=qsrooms(52,there->adjrm[dir]);
  if (there->adjrm[dir]) {
    makearea(there->adjrm[dir],dir,areano);
  }
}


SHORT EXPORT createarea(SHORT roomno,SHORT dir)
{
  struct broom *there;
  SHORT areano;//=toparea;

  there=qsrooms(53,roomno);

  if (there->adjrm[dir] && (there->area[0]==0 || there->area[1]==0) && there->descript==0 && there->broomno != baseroom) {
    if (dir==4) {
      areano=-there->broomno;
    }
    else {
      areano=toparea++;
    }
    if (checkanum(areano)==0) {
      if (((there=qsrooms(55,there->adjrm[dir]))->area[0]==0 || there->area[1]==0)
        && there->descript < 4
        && there->broomno > 523
        && there->barrz[dir].barrstr != 0
      && there->broomno != baseroom) {
        there=qsrooms(54,roomno);
        if (there->area[0]) {
          there->area[1]=areano;
        }
        else {
          there->area[0]=areano;
        }
        addanum(areano);
        there->descript=icchar(dir/2+1);
        makearea(there->adjrm[dir],dir,areano);
        return(1);
      }
    }
  }
  return(0);
}


VOID EXPORT cleancorr(VOID)
{
  SHORT i,nc,ec,uc,j=0,hi;
  struct broom *there;

  dfaSetBlk(rmfile);

  dfaGetHI(&miscroom,0);
  hi=miscroom.broomno;
  if (hi < 524) {
    return;
  }

  do {
    i=524+rand()%(hi-523);
    /*prf("%d ",i);*/
    dfaAcqEQ(&miscroom,&i,0);
    j++;
    nc=miscroom.ncood-miscroom.ncood%2;
    ec=miscroom.ecood-miscroom.ecood%2;
    uc=miscroom.ucood;
    /*uc=miscroom.ucood-miscroom.ucood%5;*/
  } while (((there=qscoods(nc,ec,uc))==NULL || createarea(there->broomno,rand()%5)==0) && j < 50);
/*  if (j < 50) {
    prf("Area Base %d\r",qscoods(nc,ec,uc)->broomno);
    outall();
  }
  else {
    prf("No base.\r");
    outall();
  }*/
}


VOID EXPORT manuarea0(VOID)
{
  SHORT yuk[]={1,2,3,-31,5,6,7,8,-4,10,11,12,13,-98,15,-124,-174,18,19,20,21,22,
             -512,24,25,26};
  dfaSetBlk(libfile);

  if (dfaAcqEQ(NULL,(CHAR *)memcpy(litkey_," AREA0    \0\0\0\0\0\0\0\0\0\0\0\0\0\0",25),0)==0) {
    stlcpy(entry.key," AREA0    ",sizeof(entry.key));
    entry.seclevel=26;
    movmem(yuk,entry.info,52);
    dfaInsert(&entry);
  }
}



SHORT EXPORT comp_gethandle(CHAR *modnm)
{
  SHORT modno=0,off=7;

  dfaSetBlk(libfile);
  setmem(&entry,sizeof(entry),0);
  stlcpy(entry.key," MODULE00",sizeof(entry.key));
  while (dfaAcqGT(&entry,entry.key,0)) {
    if (sameto(" MODULE",entry.key)) {
      if (sameas(entry.info,modnm)) {
	dfaRstBlk();
	return(icatoi(entry.key+off));
      }
      else {
	modno = icatoi(entry.key+off);
      }
    }
    else {
      break;
    }
  }
  setmem(&entry,sizeof(entry),0);
  icfmt(entry.key,sizeof(entry.key)," MODULE%d",++modno);
  stlcpy(entry.info,modnm,sizeof(entry.info));
  dfaInsert(&entry);
  dfaRstBlk();
  return(modno);
}


SHORT EXPORT comp_loaditems(VOID)
{
  SHORT off=5,keyno;

  dfaSetBlk(libfile);
  setmem(&entry,sizeof(entry),0);
  stlcpy(entry.key," ITEM00",sizeof(entry.key));
  while (dfaAcqGT(&entry,entry.key,0)) {
    if (sameto(" ITEM",entry.key)) {
      if ((keyno=icatoi(entry.key+off)) >= sprotoitem) {
	      ico_resizeitem();
      }
      movmem(entry.info,&infitems[keyno],sizeof(struct pitem));
      if (keyno >= nprotoitem) {
	      nprotoitem = keyno+1;
      }
    }
    else {
      break;
    }
  }
  dfaRstBlk();
  return(1);
}


SHORT EXPORT comp_upditem(SHORT itemno,struct pitem *item)
{
  setmem(&entry,sizeof(entry),0);
  icfmt(entry.key,sizeof(entry.key)," ITEM%3.3d",itemno);
  movmem(item,entry.info,sizeof(struct pitem));
  dfaSetBlk(libfile);
  if (dfaAcqEQ(NULL,entry.key,0)) {
    dfaUpdate(&entry);
  }
  dfaRstBlk();
  return(1);
}

SHORT EXPORT comp_saveitem(SHORT itemno,struct pitem *item)
{
  setmem(&entry,sizeof(entry),0);
  icfmt(entry.key,sizeof(entry.key)," ITEM%3.3d",itemno);
  movmem(item,entry.info,sizeof(struct pitem));
  dfaSetBlk(libfile);
  dfaInsert(&entry);
  dfaRstBlk();
  return(1);
}

SHORT EXPORT getlib(struct libentry *buffer,VOID *key,SHORT keyno)
{
  SHORT i,stat=-1;
  LONG *pt;

  if (keyno==0) {
    for (i=0; i < LIBBUFSIZE; i++) {
      if (strncmp(key,libbuf[i].key,25)==0) { /* BAD */
	stat=i;
	break;
      }
    }
  }
  else if (keyno==1) {
    pt = (LONG *)key;
    for (i=0; i < LIBBUFSIZE; i++) {
      if (*pt == *((LONG *)(entry.key+1))) {
	stat=i;
	break;
      }
    }
  }
  else if (keyno==2) {
    for (i=0; i < LIBBUFSIZE; i++) {
      if (strncmp(key,entry.info+4,50)==0) {
	stat=i;
	break;
      }
    }
  }
  if (stat != -1) {
    movmem(&libbuf[stat],buffer,sizeof(struct libentry));
    movmem(&libbuf[stat+1],&libbuf[stat],(LIBBUFSIZE-1-stat)*sizeof(struct libentry));
    movmem(buffer,&libbuf[LIBBUFSIZE-1],sizeof(struct libentry));
    return(1);
  }
  dfaSetBlk(libfile);
  if (dfaAcqEQ(buffer,key,keyno)) {
    movmem(&libbuf[1],libbuf,(LIBBUFSIZE-1)*sizeof(struct libentry));
    movmem(buffer,&libbuf[LIBBUFSIZE-1],sizeof(struct libentry));
    dfaRstBlk();
    return(1);
  }
  dfaRstBlk();
  return(0);
}

VOID EXPORT dellib(VOID)
{
  SHORT i;

  for (i=0; i < LIBBUFSIZE; i++) {
    if (strncmp(libbuf[i].key,libfile->data,25)==0) {
      if (i < LIBBUFSIZE-1) {
	      movmem(&libbuf[i+1],&libbuf[i],(LIBBUFSIZE-i-1)*sizeof(struct libentry));
      }
      setmem(&libbuf[LIBBUFSIZE-1],sizeof(struct libentry),0);
      break;
    }
  }
}


VOID EXPORT updlib(struct libentry *buffer)
{
  SHORT i;

  for (i=0; i < LIBBUFSIZE; i++) {
    if (strncmp(libbuf[i].key,buffer->key,sizeof(entry.key))==0) {
      movmem(buffer,&libbuf[i],sizeof(struct libentry));
      break;
    }
  }
  dfaGetEQ(NULL,buffer->key,0);
  dfaUpdate(buffer);
}


VOID EXPORT endplxicmp(VOID)
{
}
