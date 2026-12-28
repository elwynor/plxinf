/***************************************************************************
 *   PLXIUT2.C   V6.1.0                                  INFINITY COMPLEX *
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
 *                                                         Steve Neal 1988 *    
 *                   WG3.2+                        - R. Hadsall 02/25/2021 *
 *                   MBBS10+                       - R. Hadsall 04/18/2023 *
 ***************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "plxiglb.h"

//CHAR *spr(),*strcat();

VOID EXPORT startplxiut2(VOID)
{
}

VOID EXPORT movrou(VOID)
{
  SHORT dirword=0,dir;

  if (margc > 1 && (sameas(margv[0],"go") || sameas(margv[0],"move"))) {
    dirword=1;
  }
  if ((dir=samedir(dirword)) >= 0) {
    mrou(dir);
  }
  else {
    saynope(plyrpt->channel);
  }
}


VOID EXPORT mrou(SHORT dir)
{
  CHAR *xprep;

  if (plyrpt->room->adjrm[dir] && (ispassi(plyrpt->room,dir))) {
    if (dir==4 && (plyrpt->room->roomstat & LADDTYP)==0 && chekjet(plyrpt)==0) {
      saynope(plyrpt->channel);
    }
    else {
      if (dir < 4) {
	xprep = "to";
      }
      else {
	xprep = "through";
      }
      xitroom(plyrpt,spr("exited %s the %s",xprep,direct[dir]));

      if (dir < 4) {
	xprep = "from";
      }
      else {
	xprep = "through";
      }
      entroom(plyrpt,qsrooms(10,plyrpt->room->adjrm[dir]),spr("entered %s the %s"
        ,xprep,direct[opdir[dir]]));
    }
  }
  else {
    saynope(plyrpt->channel);
  }
}


SHORT EXPORT ispassi(struct broom *where,SHORT dir)
{
  struct barrier barr = where->barrz[dir];

  if (barr.barrstr == 0 || (barr.opnclos == OPEN && barr.opntype%2 == 1)) {
    return(1);
  }
  else {
    return(0);
  }
}


SHORT EXPORT issee(struct broom *where,SHORT dir)
{
  if (ispassi(where,dir) || where->barrz[dir].opntype == WINDOW) {
    return(1);
  }
  else {
    return(0);
  }
}


VOID EXPORT fallplyr(struct player *who)
{
  SHORT i,nc,ec,uc,uc1,levels;
  struct broom *bottom,*junk;
  struct player *unlucky;

  hurtin=who->plyrnum;

  prfmsg(YOUFALL);
  outprb(who->channel);
  xitroom(who,"fallen!");
  clrprfd();
  who->flags.prflag=1;

  for (i=0; i < NAREA && who->room->area[i] >= 0; i++);
  if (i==NAREA) {
    if (who->room->adjrm[5]) {
      entroom(who,qsrooms(11,who->room->adjrm[5]),"fell from above");
    }
    return;
  }
  nc = who->room->ncood;
  ec = who->room->ecood;
  uc1 = who->room->ucood;
  bottom = qsrooms(12,-who->room->area[i]);
  uc = bottom->ucood;
  prfmsg(FELLPAST,who->plyrid);
  for (i=uc1-1; i > uc; i--) {
    if ((junk = findcood(nc,ec,i)) != NULL) {
      outroom(junk);
    }
  }
  /*clrprf();*/
  prfptr = prfbuf;
  levels = uc1 - uc;
  who->room = qscoods(nc,ec,uc);
  if (rand()%100 < 25 && (unlucky = victim(who->room)) != NULL) {
    prfmsg(LANDONER,unlucky->plyrid);
    outprb(who->channel);
    hurtplyr(who,levels);
    prfmsg(LANDONEE,who->plyrid);
    outprb(unlucky->channel);
    hurtplyr(unlucky,levels);
    prfmsg(LANDONNG,who->plyrid,unlucky->plyrid);
    outrest(unlucky);
  }
  else {
    prfmsg(HITTHUD);
    outprb(who->channel);
    hurtplyr(who,levels*2);
    prfmsg(FELLFROM,who->plyrid);
    outroom(who->room);
  }
  unlucky = plyrpt;
  plyrpt = who;
  outdist(1,2,"You hear a heavy thud from");
  plyrpt = unlucky;
  who->plink = who->room->roomhdr;
  who->room->roomhdr = who;
}


VOID EXPORT fallitem(struct broom *where,SHORT which)
{
  SHORT i,nc,ec,uc,uc1,what,stat;
  struct broom *bottom,*junk;
  struct player *unlucky;
  CHAR *capname;


  what = where->bitems[which];
  stat = where->itmstat[which];
  capname = capital(article(pritems(what)->name));
  where->bitems[which] = 0;
  if (seeable(where)) {
    prfmsg(ITSFALLG,capname);
    outroom(where);
  }
  for (i=0; where->area[i] > 0 && i < NAREA; i++);
  if (i==NAREA) {
    return;
  }
  nc = where->ncood;
  ec = where->ecood;
  uc1 = where->ucood;
  bottom = qsrooms(13,-where->area[i]);
  uc = bottom->ucood;
  prfmsg(FELLPAST,capname);
  for (i=uc1-1; i > uc; i--) {
    if ((junk = findcood(nc,ec,i)) != NULL && seeable(junk)) {
      outroom(junk);
    }
  }
  /*clrprf();*/
  prfptr = prfbuf;
  where = qscoods(nc,ec,uc);
  if (seeable(where)==0) {
    capname="Something";
  }
  if (pritems(what)->mode < 0 && pritems(what)->mode != -11) { /* BAD */
    revact(what,where->broomno);
    if (!time_event_who(stat,0,where->broomno)) {
      what = 10; /* BAD */
    }
  }
  if (rand()%100 < 25 && (unlucky = victim(where)) != NULL) {
    prfmsg(LANDONEE,capname);
    outprb(unlucky->channel);
    hurtplyr(unlucky,1);
    prfmsg(LANDONNG,capname,unlucky->plyrid);
    outrest(unlucky);
  }
  else {
    prfmsg(FELLFROM,capname);
    outroom(where);
  }
  unlucky = plyrpt;
  plyrpt = &miscplyr;
  miscplyr.room = where;
  outdist(1,2,"You hear a crash from");

  what = shokitem(what);
  if (plaritm(what,stat) == -1) {
    if (seeable(where)) {
      prfmsg(DISINT,pritems(what)->name);
      outroom(where);
    }
    if (pritems(what)->mode < 0) {
      /*delevent(what);*/
      time_event_del(stat);
    }
  }
  plyrpt = unlucky;
}


struct player * EXPORT victim(struct broom *where)
{
  SHORT i,plyrno;
  struct player *who;

  //i = plycount(where);
  if ((i = plycount(where)) == 0) {
    return(NULL);
  }
  else {
    plyrno = rand()%i;
    for (who=where->roomhdr,i=0; i != plyrno; who=who->plink,i++);
    return(who);
  }
}

USHORT EXPORT distanci(struct broom *from,struct broom *to)
{
  LONG ndiff,ediff,udiff;
  LONG dist;
  ULONG trial=0;

  ndiff = from->ncood - to->ncood;
  ediff = from->ecood - to->ecood;
  udiff = from->ucood - to->ucood;
  dist = ndiff * ndiff + ediff * ediff + udiff * udiff;
  while (trial*trial < (ULONG)dist) {
    trial++;
  }
  if (trial*trial > (ULONG)dist) {
    trial--;
  }
  if (trial > 65534L) {
    trial = 65534L;
  }
  return((USHORT)trial);
}

CHAR * EXPORT directioi(struct broom *from,struct broom *to)
{
  static CHAR stg[20];
  SHORT ndiff,ediff,udiff;

  ndiff = from->ncood - to->ncood;
  ediff = from->ecood - to->ecood;
  udiff = from->ucood - to->ucood;
  if (ndiff || ediff || udiff) {
    stg[0] = '\0';
    if (ndiff < 0) stlcat(stg,direct[0],sizeof(stg));
    else if (ndiff > 0) stlcat(stg,direct[1],sizeof(stg));
    if (ediff < 0) stlcat(stg,direct[2],sizeof(stg));
    else if (ediff > 0) stlcat(stg,direct[3],sizeof(stg));
    if (udiff) {
      if (ndiff || ediff) stlcat(stg," and ",sizeof(stg));
      if (udiff > 0) stlcat(stg,"below",sizeof(stg));
      else stlcat(stg,"above",sizeof(stg));
    }
    return(stg);
  }
  else return("here");
}

VOID EXPORT endplxiut2(VOID)
{
}
