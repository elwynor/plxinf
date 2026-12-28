/***************************************************************************
 *   PLXIUTL.C   V6.1.0                                  INFINITY COMPLEX *
 *   Utilities                                                             *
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
#include "plxiglb.h"

VOID EXPORT startplxiutl(VOID)
{
}


SHORT EXPORT cantsee(struct broom *where)
{
  SHORT rmst;

  rmst = where->roomstat;
  if (rmst & DARKFLG) {
    return(TOODARK);
  }
  if (rmst & SMOKFLG) {
    return(TOOOPAQ);
  }
  return(0);
} 


SHORT EXPORT isopen(struct broom *rmpt,SHORT dir)
{
  if (rmpt->barrz[dir].opnclos == 1) return(1);
   /*  if ((rmpt->barrs[dir] & OPENDOR) || (rmpt->barrs[dir] & DORDEST)) return(1);*/
  else return(0);
}


SHORT EXPORT isclos(struct broom *rmpt,SHORT dir)
{

  if (rmpt->barrz[dir].opntype == DOOR && rmpt->barrz[dir].opnclos == CLOSED) return(1);
  /*if (rmpt->barrs[dir]&DOOR && (rmpt->barrs[dir]&OPENDOR)==0) return(1);*/
  else return(0);
}


SHORT EXPORT samedir(SHORT word)
{
  if (sameas(margv[word],"n") || sameas(margv[word],direct[0])) {
       return(0);
  }
  else if (sameas(margv[word],"s") || sameas(margv[word],direct[1])) {
    return(1);
  }
  else if (sameas(margv[word],"e") || sameas(margv[word],direct[2])) {
    return(2);
  }
  else if (sameas(margv[word],"w") || sameas(margv[word],direct[3])) {
    return(3);
  }
  else if (sameas(margv[word],"u")
          || sameas(margv[word],"up")
          || sameto(margv[word],direct[4])) {
    return(4);
  }
  else if (sameas(margv[word],"d") 
         || sameas(margv[word],"down")
         || sameto(margv[word],direct[5])) {
    return(5);
  }
  else return(-1);
}



VOID EXPORT pinvrou(VOID)
{
  SHORT i;

  prf("You are carrying:\r");
  for (i=0; i < MAXITM; i++) {
    prf("%d: %s  ",i ,pritems(plyrpt->bitems[i])->name);
  }
  prf("\r");
  outprb(plyrpt->channel);
}


VOID EXPORT pinvutl(struct player *who)
{
  SHORT i;

  for (i=0; i < MAXITM; i++) {
    prf("%d: %s  ",i ,pritems(who->bitems[i])->name);
  }
  prf("\r");
}


SHORT EXPORT opendor(SHORT dir)
{
  struct broom *junk;

  if (isopen(plyrpt->room,dir)) {
    prf("The door is already open.\r");
  }
  else if (plyrpt->room->barrz[dir].locked) {
    prfmsg(DOORLOCK);
  }
  else if (plyrpt->room->barrz[dir].stuck) {
    prfmsg(ITSTUCK);
  }
  else {
    plyrpt->room->barrz[dir].opnclos = OPEN;
    junk=qsrooms(14,plyrpt->room->adjrm[dir]);
    junk->barrz[opdir[dir]].opnclos = OPEN;
    prf("OK, the door is now open.\r");
    outprb(plyrpt->channel);
    if (seeable(plyrpt->room)) {
      prf("%s has just opened the %s door!\r",plyrpt->plyrid,direct[dir]);
      outrest(plyrpt);
    }
    if (seeable(junk)) {
      prf("The %s door just opened!\r",direct[opdir[dir]]);
      outroom(junk);
    }
    /*setsroom(plyrpt->room);
    setsroom(junk);*/
    return(1);
  }
  outprb(plyrpt->channel);
  outnoise(dir);
  return(0);
}


VOID EXPORT opnrou(VOID)
{
  SHORT i;

  i = samedir(1);
  if (i < 0) {
    saynope(plyrpt->channel);
    return;
  }
  if (plyrpt->room->barrz[i].opntype == DOOR) {
    opendor(i);
    return;
  }
  else {
    prfmsg(WHATDOOR);
    outprb(plyrpt->channel);
    return;
  }
}


VOID EXPORT clsrou(VOID)
{
  SHORT i;

  i = samedir(1);
  if (i < 0) {
    saynope(plyrpt->channel);
    return;
  }
  if (plyrpt->room->barrz[i].opntype == DOOR) {
    closdor(i);
  }
  else {
    prfmsg(WHATDOOR);
    outprb(plyrpt->channel);
  }
}


SHORT EXPORT closdor(SHORT dir)
{
  struct broom *junk;

  if (isclos(plyrpt->room,dir)) {
    prfmsg(ALRDCLOS);
  }
  else if (plyrpt->room->barrz[dir].stuck) {
    prfmsg(ITSTUCK);
  }
  else {
    plyrpt->room->barrz[dir].opnclos = CLOSED;
    if (seeable(plyrpt->room)) {
       prf("%s has just closed the %s door.\r",plyrpt->plyrid,direct[dir]);
       outrest(plyrpt);
    }
    prf("OK, the door is now closed.\r");
    outprb(plyrpt->channel);
    if (plyrpt->room->adjrm[dir]) {
      junk=qsrooms(15,plyrpt->room->adjrm[dir]);
      junk->barrz[opdir[dir]].opnclos = CLOSED;
      if (seeable(junk)) {
	prf("The %s door just closed!\r",direct[opdir[dir]]);
	outroom(junk);
      }
    }
    return(1);
  }
  outprb(plyrpt->channel);
  outnoise(dir);
  return(0);
}


VOID EXPORT unparse(SHORT word)
{
  SHORT i;

  for (i=word; i < margc-1; *margn[i]=' ',i++);
}


SHORT EXPORT isnear(struct player *who)
{
/*
  struct player *pp;

  for (pp=plyrpt->room->roomhdr; pp != NULL; pp=pp->plink) {
    if (pp == who) {
      return(1);
    }
  }
  return(0);*/
  if (who->room == plyrpt->room) {
    return(1);
  }
  else {
    return(0);
  }
}


struct player * EXPORT findname(CHAR *name)
{
  SHORT i;
  for (i=0; i < pterms && !sameas(name,player[i].plyrid); i++);
  if (i==pterms) {
    for (i=0; i < pterms && sameto(name,player[i].plyrid)==0; i++);
    if (i==pterms) {
      return(NULL);
    }
  }
  return(&player[i]);
}


SHORT EXPORT overlap(struct broom *where1,struct broom *where2)
{
  SHORT i,j;

  if (where1 == where2) {
    return(1);
  }

  for (i=0; i < NAREA; i++) {
    for (j=0; j < NAREA;j++) {
      if ( where1->area[i]-where2->area[j] ==0 && where1->area[i] != 0) {
	return(1);
      }
    }
  }
  return(0);
}


SHORT EXPORT seeable(struct broom *where)
{
  if (where->roomstat&(SMOKFLG + DARKFLG)) {
    return(0);
  }
  return(1);
}


VOID EXPORT xitroom(struct player *who,CHAR *xitdesc)
{
  struct player **whopt;

  if (pterms <= (who->room->roomhdr-player) || (who->room->roomhdr-player) < 0) {
    catastro("BAD ROOMHEADER!\n");
  }

  if (seeable(who->room)) {
    prf("%s has just %s!\r",who->plyrid,xitdesc);
    outrest(who);
  }
  for (whopt=&who->room->roomhdr; *whopt != who; whopt=&(*whopt)->plink);
  *whopt=who->plink;
}


VOID EXPORT entroom(struct player *who,struct broom *where,CHAR *entdesc)
{
  who->plink=where->roomhdr;
  where->roomhdr=who;
  who->room=where;
  if (seeable(where)) {
    prf("%s has just %s!\r",who->plyrid,entdesc);
    outrest(who);
  }
  if (chekfall(who)) {
    fallplyr(who);
  }
  visroom(who->room); /* SJN */
  /*setsee(who);*/
  outprb(who->channel);
  if (who->room->broomno==cacherm) {
    newcache();
  }

  if (where->descript==26 || where->descript==27 || where->descript==28) {
    if ((where->descript==28 && who->flags.commie == 0)
	|| (where->descript==26 && who->plyrnum != where->claim)
	|| (where->descript==27 && who->team != where->claim)) {
      prfmsg(PRIVATE);
      outprb(who->channel);
      teleport(who);
    }
  }
  while (ico_name_fnditem(who->room->bitems,"mine") >= 0 && !chekjet(who)) {
    hurtin=who->plyrnum;
    minexpl(who->room);
  }
}


struct player * EXPORT fndplyr(CHAR *name)
{
  struct player *who;

  for (who=plyrpt->room->roomhdr ; who != NULL ; who=who->plink) {
    if (sameto(name,who->plyrid)) {
      return(who);
    }
  }
  return(NULL);
}


VOID EXPORT bagprep(VOID)
{
  SHORT i;

  for (i=0 ; i < margc-1 ; i++) {
    if (sameas(margv[i],"at")
	|| sameas(margv[i],"to")
	|| sameas(margv[i],"of")) {
      unparse(0);
      stlcpy(margv[i],margv[i+1],INPSIZ);
      parsin();
    }
  }
}


VOID EXPORT teleport(struct player *who)
{
  SHORT i,dest=0;

  prfmsg(ENGAGED);
  outprb(who->channel);
  xitroom(who,getmsg(DISAPPR));
  if ((who->ability.telerupt && who->ability.teleon) || who->flags.commie) {
    if ((i=samedir(0)) >= 0 || (i=samedir(1)) >= 0) {
      dest=who->room->adjrm[opdir[i]];
    }
  }
  if (dest==0) {
    do {
      dest=rand()%highroom+1;
    } while ((dest > 173 && dest < 424) || (dest > 95 && dest < 118));
  }
  entroom(who,qsrooms(16,dest),getmsg(APPEAR));
}


VOID EXPORT newcache(VOID)
{
  makecache();
  annocache();
}


VOID EXPORT annocache(VOID)
{
  SHORT i;

  for (i=0; i < pterms; i++) {
    if (player[i].flags.para && player[i].flags.shtlist==0) {
      prf("ATTENTION: Parts shipment made to Room %d, located N: %d E: %d U: %d"
	  " relative to your present position.\r",cacherm,
	  cachecood[0]-player[i].room->ncood,
	  cachecood[1]-player[i].room->ecood,
	  cachecood[2]-player[i].room->ucood);
      outprb(player[i].channel);
    }
  }
}


VOID EXPORT saynope(SHORT chan)
{
  prf(nope);
  outprb(chan);
}

/*
CHAR EXPORT *strrchr(const CHAR *stg,SHORT c)
{
  CHAR *pt;

  pt = (CHAR *)(stg+strlen(stg));
  do {
    if (*pt == c) {
      return(pt);
    }
    else {
      pt--;
    }
  } while (pt >= stg);
  return(NULL);
} */

/* icfmt - format into a buffer of known size, truncating to fit */
VOID
icfmt(CHAR *dest,INT size,const CHAR *fmt,...)
{
  static CHAR tmp[1024];
  va_list ap;

  va_start(ap,fmt);
#ifdef __BUILDV10MODULE
  _vsnprintf_s(tmp,sizeof(tmp),_TRUNCATE,fmt,ap);
#else
  vsprintf(tmp,fmt,ap);
#endif
  va_end(ap);
  stlcpy(dest,tmp,size);
}

/* iclower - convert a string to lower case in place */
VOID
iclower(CHAR *s)
{
  for ( ; *s != '\0'; s++) {
    *s = icchar(tolower(*s));
  }
}

/* icshort - a value limited to the SHORT range */
SHORT
icshort(LONG v)
{
  if (v > 32767L) {
    v=32767L;
  }
  else if (v < -32768L) {
    v=-32768L;
  }
  return((SHORT)v);
}

/* icatoi - atoi() limited to the SHORT range */
SHORT
icatoi(const CHAR *s)
{
  return(icshort(atol(s)));
}

/* icchar - a value limited to the CHAR range (0-255) */
CHAR
icchar(INT v)
{
  if (v > 255) {
    v=255;
  }
  else if (v < 0) {
    v=0;
  }
  return((CHAR)v);
}

/* icschar - a value limited to the SCHAR range (-128 to 127) */
SCHAR
icschar(INT v)
{
  if (v > 127) {
    v=127;
  }
  else if (v < -128) {
    v=-128;
  }
  return((SCHAR)v);
}

/* plyridx - slot number of an entry in the player array */
SHORT
plyridx(struct player *who)
{
  return(icshort(who-player));
}

VOID EXPORT endplxiutl(VOID)
{
}

