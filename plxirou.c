/***************************************************************************
 *   PLXIROU.C   V6.1.0                                  INFINITY COMPLEX *
 *   Major Player Routines                                                 *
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

#define YESNO ? "YES" : "NO"
#define ONOFF ? "ON" : "OFF"

extern DFAFILE *iplyr;

CHAR EXPORT namebuf[NAMEBUFSIZ];

VOID EXPORT startplxirou(VOID)
{
}

SHORT EXPORT visroom(struct broom *where)
{
  SHORT i,urr,dir,misc,dc=0,cc=0,ct=0,et=0,ot=0,str;
  struct barrier curr;
  SHORT close[6] = {0,0,0,0,0,0};
  SHORT exits[6] = {0,0,0,0,0,0};
  SHORT cont[6] = {0,0,0,0,0,0};
  SHORT open[6] = {0,0,0,0,0,0};
  SHORT ete[6] = {0,0,0,0,0,0};

  if ((misc = cantsee(where)) != 0) {

    switch (misc) {

    case TOODARK:
      prf("\rIt's too dark to see anything.\r");
      break;

    case TOOOPAQ:
      prf("\rIt's too smoky to see anything.\r");
      break;
    }
    return(0);
  }

  for (dir=0; dir < 6; dir++) {
    str = where->barrz[dir].barrstr;

    if (ispassi(where,dir)) {
      exits[dc++] = dir;
      if (str == 0) cont[ct++] = dir;
      else if (where->barrz[dir].opntype == DOOR && isopen(where,dir)) open[ot++] = dir;
    }
    else {
      if (str == 7) ete[et++] = dir;
      if (isclos(where,dir)) close[cc++] = dir;
    }
  }
  if (where == plyrpt->room) {
    prf("\rYou're in");
  }
  else {
    prf("\rYou're looking into");
  }
  prf(" %s %d",&rmtype[where->descript],where->broomno);
  if (plyrpt->flags.brief==0) {
    prfmsg(PARAROOM + (where->descript ? where->descript : -rand()%BOREDESC));
  }
  prf(".\rExits: ");
  prf(icconnect[dc],capital(directi[exits[0]]),directi[exits[1]],directi[exits[2]],
                directi[exits[3]],directi[exits[4]],directi[exits[5]]);
  if (plyrpt->flags.brief==0) {
    if (ct) {
      prf("\rThe area continues ");
      prf(icconnect[ct],directi[cont[0]],directi[cont[1]],directi[cont[2]],
                  directi[cont[3]],directi[cont[4]],directi[cont[5]]);
    }
    if (ot) {
      prf("\rOpen Doors: ");
      prf(icconnect[ot],capital(direct[open[0]]),direct[open[1]],direct[open[2]],
                  direct[open[3]],direct[open[4]],direct[open[5]]);
    }
    if (cc) {
      prf("\rClosed Doors: ");
      prf(icconnect[cc],capital(direct[close[0]]),direct[close[1]],direct[close[2]],
                  direct[close[3]],direct[close[4]],direct[close[5]]);
    }
    if (et) {
      prf("\r%s: ",hardbarr[where->region]);
      prf(icconnect[et],capital(direct[ete[0]]),direct[ete[1]],direct[ete[2]],
                  direct[ete[3]],direct[ete[4]],direct[ete[5]]);
    }
  }
  prf("\r");
  if (where->roomstat & LADDTYP) {
    prf("A ladder joins the ceiling and floor.\r");
  }
  for (i=0; i<6; i++) {
    curr = where->barrz[i];
    if (curr.damaged || curr.opntype > DOOR) {
      prf("%s : ",capital(direct[i]));
      if (curr.damaged) {
        prf("Damaged ");
        if (i < 4) prf("wall.  ");
        else if (i == 4) prf("ceiling.  ");
        else prf("floor.  ");
      }
      if (curr.opntype == WINDOW) {
        if (i == 4) prf("Skylight.");
        else prf("Window.");
      }
      if (curr.opntype == HOLE) prf("Hole.");
      prf("\r");
    }
  }
  if (*wherestr[where->region] != 'N' && where->barrz[5].barrstr) {
    prf(wherestr[where->region]);
    for (i=0; i < MAXITM; i++) {
      urr = where->bitems[i];
      prf("%d: %s  ",i ,pritems(urr)->name);
      if (i==2) prf("\r");
    }
  }
  for (i=0; i < MAXITM; i++) {
    if (where->features[i] != 0) {
      prf("\r%s",featstr[where->features[i]]);
      if (where->features[i]==SIGN && plyrpt->flags.brief==0) prf(": \"%s\"",signreq(where->broomno));
    }
  }
  /*prf("\rN: %d   E: %d   U: %d\r"
    ,where->ncood,where->ecood,where->ucood);
  prf("A1: %d  A2: %d\r",where->area[0],where->area[1]);*/
  prf("\r");
  seeplyrs(where);
  return(1);
}


VOID EXPORT lokrou(VOID)
{
  SHORT dir,lstate=plyrpt->flags.brief;

  plyrpt->flags.brief=0;

  /*commode = 6;*/
  if (margc !=1) {
    unparse(1);
  }
  if (margc==1) {
    visroom(plyrpt->room);
  }
  else if (sameas(margv[1],"sign")) {
    for (dir=0; dir < MAXITM && plyrpt->room->features[dir] != SIGN; dir++);
    if (dir==MAXITM) {
      prfmsg(NOSIGN);
    }
    else {
      prfmsg(SIGNSAYS,signreq(plyrpt->room->broomno));
    }
  }
  else if ((dir = samedir(1)) >= 0) {
    if (issee(plyrpt->room,dir)) {
      visroom(qsrooms(39,plyrpt->room->adjrm[dir]));
      outprb(plyrpt->channel);

      prf("%s is looking in from the %s!\r",plyrpt->plyrid,direct[opdir[dir]]);
      outroom(qsrooms(40,plyrpt->room->adjrm[dir]));
      plyrpt->flags.brief=lstate;
      return;
    }
    else {
      prf("You can't see that way.\r");
    }
  }
  else {
    rstrin();
    if ((plyr=inf_plyrtarg(plyrpt,margv[1])) != NULL) {
      if (isnear(plyr)) {
	prf("Team: %s\r",teamreq(plyr->team));
	prfmsg(plyr->desc,plyr->plyrid);
	pinvutl(plyr);
      }
      else {
	prf("%s is%sto the %s (%d).\r",plyr->plyrid
	 ,distanci(plyr->room,plyrpt->room) < 2 ? " ":" far "
	 ,directioi(plyrpt->room,plyr->room),plyr->room->broomno);
      }
    }
    else {
      prfmsg(NOSEEHIM,margv[1]);
    }
  }
  outprb(plyrpt->channel);
  plyrpt->flags.brief=lstate;
}


VOID EXPORT sayrou(VOID)
{
  if (margc==1) {
    if (!(commode&YELL)) {
      prfmsg(SILENCE);
      outprb(plyrpt->channel);
    }
    else if (commode&YELL) {
      prfmsg(LOUDENUF);
      outprb(plyrpt->channel);
      gerundm(0);
      prf("%s is %sing!\r",plyrpt->plyrid,margv[0]);
      outrest(plyrpt);
      icfmt(namebuf,NAMEBUFSIZ,"You hear someone %sing from",margv[0]);
      outdist(1,2,namebuf);
    }
  }
  else {
    rstrin();
    *margn[0] = '\0';
    prf("Well said.\r");
    outprb(plyrpt->channel);
    prf("%s %ss: \"%s\"\r",plyrpt->plyrid,margv[0],margv[1]);
    outrest(plyrpt);
    if (!(commode&YELL)) {
      outdist(1,1,"You hear voices from");
    }
    else if (commode&YELL) {
      icfmt(namebuf,NAMEBUFSIZ,"You hear someone %sing \"%s\" from",margv[0],margv[1]);
      outdist(1,1,namebuf);

      icfmt(namebuf,NAMEBUFSIZ,"You hear %sing from",margv[0]);
      outdist(2,2,namebuf);
    }
  }
}


VOID EXPORT whsrou(VOID)
{
  CHAR *pt;

  if (margc > 3 && sameto(margv[1],"to")) {
    /*strcpy(buf,margv[2]);
    for (i=3; i < margc-1; i++) {
      strcat(buf," ");
      strcat(buf,margv[i]);
    }
    strcat(buf," ");
    i=0;
    for (i=0; i < margc-3; i++) {
      pt = strrchr(buf,' ');
      *pt = '\0';
      if (fndplyr(buf)) {
	break;
      }
    }
    if (i == margc-3) {
      prfmsg(NEARBY,buf);
      outprb(plyrpt->channel);
    } */
    if ((pt=inf_parsename(2)) == NULL) {
      prfmsg(NEARBY,namebuf);
      outprb(plyrpt->channel);
    }
    else {
      /*plyr = fndplyr(buf);*/
      prfmsg(LISTENS,plyr->plyrid);
      outprb(plyrpt->channel);
      rstrin();
      prfmsg(WHISPERS,plyrpt->plyrid,/*margv[margc-1-i]*/pt);
      outprb(plyr->channel);
      prfmsg(WHISPERG,plyrpt->plyrid,plyr->plyrid);
      outbut2(plyr);
    }
    /*
    if ((plyr=fndplyr(margv[2])) != NULL) {
      unparse(3);
      prfmsg(LISTENS,plyr->plyrid);
      outprb(plyrpt->channel);
      prfmsg(WHISPERS,plyrpt->plyrid,margv[3]);
      outprb(plyr->channel);
      prfmsg(WHISPERG,plyrpt->plyrid,plyr->plyrid);
      outbut2(plyr);
    }
    else {
      prfmsg(NEARBY,margv[2]);
      outprb(plyrpt->channel);
    } */
  }
  else {
    prfmsg(WHSFMT);
    outprb(plyrpt->channel);
  }
}


SHORT EXPORT chekfall(struct player *who)
{
  if (chekjet(who) == 1) {
    return(0);
  }
  if (who->room->barrz[5].barrstr == 0 && (who->room->roomstat & LADDTYP) == 0) {
    return(1);
  }
  else {
    return(0);
  }
}

SHORT EXPORT chekjet(struct player *who)
{
  SHORT i;

  for (i=0; i < MAXITM && pritems(who->bitems[i])->mode != -5; i++);
  if (i == MAXITM) {
    return(0);
  }
  else {
    return(1);
  }
}


VOID EXPORT glurou(VOID)
{
  SHORT which,dir;
  struct broom *there;

  if ((which = ico_name_fnditem(plyrpt->bitems,"pack of glue")) < 0) {
    prfmsg(NOGLUE);
    outprb(plyrpt->channel);
  }
  else if ((dir = samedir(1)) < 0) {
    prfmsg(GLUWHERE);
    outprb(plyrpt->channel);
  }
  else if (plyrpt->room->barrz[dir].opntype != DOOR) {
    prfmsg(NODOOR);
    outprb(plyrpt->channel);
  }
  else {
    plyrpt->room->barrz[dir].stuck = 1;
    there = qsrooms(41,plyrpt->room->adjrm[dir]);
    there->barrz[opdir[dir]].stuck = 1;
    prfmsg(ITSGLUED,plyrpt->room->barrz[dir].opnclos ? "open" : "shut");
    outprb(plyrpt->channel);
    prfmsg(THEYGLUE,plyrpt->plyrid,direct[dir],plyrpt->room->barrz[dir].opnclos ? "open" : "shut");
    outrest(plyrpt);
    rmpitm(plyrpt,which);
  }
}


VOID EXPORT statrou(VOID)
{
  SHORT i;
  SHORT fuel;
  extern struct event *event;

  if (margc==1) {
    prfmsg(STATSTRN,plyrpt->hits,plyrpt->hmax,plyrpt->con,plyrpt->str,
      plyrpt->dex,plyrpt->seclevel,plyrpt->req,plyrpt->score,plyrpt->sdelay,
      pritems(plyrpt->bitems[0])->name,
      plyrpt->watch == NULL ? "Nobody" : plyrpt->watch->plyrid,
      plyrpt->flags.brief ONOFF);
    plyrpt->team >= 0 ? prfmsg(TEAMSTRN,teamreq(plyrpt->team),plyrpt->flags.captain ? "(Captain)" : "",ltoa(scorereq(plyrpt->team)))
      : prfmsg(RECRSTRN,teamreq(-plyrpt->team));
    if (plyrpt->flags.claims) {
      prf("Your private room %d is N: %d E: %d U: %d from here.\r",
       plyrpt->lroomno,plyrpt->cood[0] - plyrpt->room->ncood,
		       plyrpt->cood[1] - plyrpt->room->ecood,
		       plyrpt->cood[2] - plyrpt->room->ucood);
    }
    pinvutl(plyrpt);
    prfmsg(ABSTRING,plyrpt->abcount,plyrpt->ability.shield,plyrpt->ability.telerupt YESNO,
      plyrpt->ability.teleon ONOFF,plyrpt->ability.paint YESNO,
      plyrpt->ability.warn YESNO,plyrpt->ability.integratea YESNO,
      plyrpt->ability.integrateb YESNO,plyrpt->ability.integrater YESNO,
      plyrpt->ability.locate YESNO,plyrpt->ability.direct YESNO,
      plyrpt->ability.announce YESNO,plyrpt->ability.radar YESNO);
    }
  else if (margc==2 && isdigit(*margv[1])) {
    i = icatoi(margv[1]);
    if ((i < 0) || (i > 5)) {
      i=0;
    }
    if (plyrpt->bitems[i] == 0) {
      prf(nope);
    }
    else {
      switch (pritems(plyrpt->bitems[i])->mode) {

      case 1:
	prfmsg(SHOTLEFT,plyrpt->itmstat[i]/pritems(plyrpt->bitems[i])->FPU);
        break;
      /*case 4:
	prfmsg(SHOTLEFT,plyrpt->itmstat[i]/pritems(plyrpt->bitems[i])->FPU);
	break;*/
      case 5:
	fuel=plyrpt->itmstat[i];
	if (fuel < 0) fuel=0;
	if (fuel > 3276) fuel=3276;
	prfmsg(FUELLEFT,fuel*10);
        break;
      case -5:
	fuel=event[plyrpt->itmstat[i]].param;
	if (fuel < 0) fuel=0;
	if (fuel > 3276) fuel=3276;
	prfmsg(FUELLEFT,fuel*10);
        break;
      case 10:
        prfmsg(ROCKSTAT,(plyrpt->itmstat[i]&15),
          (plyrpt->itmstat[i]&112)==112 ? 999 : (plyrpt->itmstat[i]&112)>>4,
          plyrpt->itmstat[i]&128 ? "Burst" : "Single shot");
        break;
      default:
        prfmsg(NOSTAT);
      }
    }
  }
  else {
   prf("Huh?\r");
  }
  outprb(plyrpt->channel);
}


VOID EXPORT descrou(VOID)
{
  if (sameas(margv[0],"short")) {
    plyrpt->flags.brief=1;
  }
  else {
    plyrpt->flags.brief = 0;
  }
  prfmsg(LENGDESC,plyrpt->flags.brief ? "ON" : "OFF");
  outprb(plyrpt->channel);
}


VOID EXPORT helprou(VOID)
{
  if (margc == 1) {
    prfmsg(HELP);
  }
  else {
    if (sameto(margv[1],"background")) {
      prfmsg(HELPB);
    }
    else if (sameto(margv[1],"general")) {
      prfmsg(HELPG);
    }
    else if (sameto(margv[1],"hints")) {
      prfmsg(HELPH);
    }
    else if (sameto(margv[1],"talk")) {
      prfmsg(HELPT);
    }
    else if (sameto(margv[1],"move")) {
      prfmsg(HELPM);
    }
    else if (sameto(margv[1],"quit")) {
      prfmsg(HELPQ);
    }
    else if (sameto(margv[1],"combat")) {
      prfmsg(HELPC);
    }
    else if (sameto(margv[1],"requests")) {
      prfmsg(HELPREQ);
    }
    else if (sameto(margv[1],"teams")) {
      prfmsg(HELPTEAM);
    }
    else if (sameto(margv[1],"summary")) {
      prfmsg(HELPSUM);
    }
    else if (sameto(margv[1],"scoring")) {
      prfmsg(HELPREPO);
    }
    else if (sameto(margv[1],"abilities")) {
      prfmsg(HELPABLE);
    }
    else if (sameto(margv[1],"rocket")) {
      prfmsg(HELPROCK);
    }
    else if (sameto(margv[1],"shield")) {
      prfmsg(HELPSHIE);
    }
    else if (sameto(margv[1],"warn")) {
      prfmsg(ABWARN);
    }
    else if (sameto(margv[1],"announce")) {
      prfmsg(ABANNO);
    }
    else if (sameto(margv[1],"paint")) {
      prfmsg(ABPAIN);
    }
    else if (sameto(margv[1],"locate")) {
      prfmsg(ABLOCA);
    }
    else if (sameto(margv[1],"radar")) {
      prfmsg(ABRADA);
    }
    else if (sameto(margv[1],"integrate")) {
      prfmsg(HELPINTE);
    }
    else if (sameto(margv[1],"direct")) {
      prfmsg(ABDIRE);
    }
    else if (sameto(margv[1],"telerupt")) {
      prfmsg(ABTELE);
    }
    else if (sameto(margv[1],"basics")) {
      prfmsg(HELPBAS);
    }
    else if (sameto(margv[1],"items")) {
      prfmsg(HELPITEM);
    }
    else {
      prfmsg(HELP);
    }
  }
  outprb(plyrpt->channel);
}


VOID EXPORT whorou(VOID)
{
  if (seeable(plyrpt->room)) {
    seeplyrs(plyrpt->room);
    outprb(plyrpt->channel);
  }
  else {
    prfmsg(CANTSEE);
    outprb(plyrpt->channel);
  }
}


VOID EXPORT itmrou(VOID)
{
  SHORT i,urr;

  if (seeable(plyrpt->room)) {
    if (*wherestr[plyrpt->room->region] != 'N' && plyrpt->room->barrz[5].barrstr) {
      prf(wherestr[plyrpt->room->region]);
      for (i=0; i < MAXITM; i++) {
        urr = plyrpt->room->bitems[i];
        prf("%d: %s  ",i ,pritems(urr)->name);
        if (i==2 || i==5) prf("\r");
      }
      outprb(plyrpt->channel);
    }
    else {
      prfmsg(NOTHERE);
      outprb(plyrpt->channel);
    }
  }
  else {
    prfmsg(CANTSEE);
    outprb(plyrpt->channel);
  }
}


VOID EXPORT thwrou(VOID)
{
  SHORT i,what,stat,seep,seej,mode;
  struct broom *junk;
  struct pitem *itm;

  hurtin=plyrpt->plyrnum;

  i = samedir(1);
  if (margc < 2 || i < 0 || ispassi(plyrpt->room,i)==0 || plyrpt->bitems[0]==0) {
    saynope(plyrpt->channel);
    return;
  }
  itm=pritems(plyrpt->bitems[0]);
  what=plyrpt->bitems[0];
  stat=plyrpt->itmstat[0];
  plyrpt->bitems[0]=0;

  seep = seeable(plyrpt->room);

  prfmsg(THROW,itm->name,directi[i]);
  outprb(plyrpt->channel);
  if (seep) {
    prfmsg(THREW,plyrpt->plyrid,article(itm->name),direct[i]);
    outrest(plyrpt);
  }

  junk=qsrooms(42,plyrpt->room->adjrm[i]);
  seej = seeable(junk);

  if (seej) {
    prfmsg(THROWN,capital(article(itm->name)),direct[opdir[i]]);
    outroom(junk);
  }
  if (junk->barrz[5].barrstr==0) {
    junk->bitems[0]=what;
    junk->itmstat[0]=stat;
    if (itm->mode < 0 && itm->mode != -11) {
      revact(itm->number,junk->broomno);
      if (!time_event_who(stat,0,junk->broomno)) {
	junk->bitems[0] = 10; /* BAD */
      }
    }
    fallitem(junk,0);
  }
  else if ((i=fritem(junk)) >= 0) {
    junk->bitems[i]=what;
    junk->itmstat[i]=stat;
    if (itm->mode < 0 && itm->mode != -11)  { /* BAD */
      revact(itm->number,junk->broomno);
      if (!time_event_who(stat,0,junk->broomno)) {
	junk->bitems[i] = 10; /* BAD */
      }
    }
    if (sameas(infitems[junk->bitems[i]].name,"smoke bomb")) {
      time_addsmoke(junk->broomno,30);
      rmritm(junk,i);
    }
  }
  else {
    do {
      i=rand()%7;
    } while (i != 6 && notake(junk->bitems[i]));
    if (i < 6) {
      plyrpt->bitems[0]=junk->bitems[i];
      plyrpt->itmstat[0]=junk->itmstat[i];
      if ((mode=pritems(plyrpt->bitems[0])->mode) < 0 && mode != -11) { /* BAD */
	revact(plyrpt->bitems[0],icshort(-usrnum));
	if (!time_event_who(plyrpt->itmstat[0],icshort(usrnum),0)) {
	  plyrpt->bitems[0] = 10; /* BAD */
	}
      }
      junk->bitems[i]=what;
      junk->itmstat[i]=stat;
      if (sameas(infitems[junk->bitems[i]].name,"smoke bomb")) {
	time_addsmoke(junk->broomno,30);
	rmritm(junk,i);
      }
      if (pritems(what)->mode < 0 && pritems(what)->mode != -11) { /* BAD */
	revact(what,junk->broomno);
	if (!time_event_who(stat,0,junk->broomno)) {
	  junk->bitems[i] = 10; /* BAD */
	}
      }
      what=plyrpt->bitems[0];
    }
    else {
      plyrpt->bitems[0]=what;
    }
    prfmsg(BOUNCE,seep ? capital(article(pritems(what)->name)) : "Something");
    outprb(plyrpt->channel);
    if (seej) {
      prfmsg(BOUNCED,capital(article(pritems(what)->name)));
      outroom(junk);
    }
  }
  if (chekfall(plyrpt)) {
    fallplyr(plyrpt);
  }
}


VOID EXPORT reprou(VOID)
{
  SHORT i,which;
  struct barrier wallptr;
  struct broom *junk;

  i=samedir(1);

  if (margc < 2
   || i < 0
   || (which = ico_name_fnditem(plyrpt->bitems,"repair kit")) < 0) {
    saynope(plyrpt->channel);
    return;
  }
  if (plyrpt->room->barrz[i].barrstr
      && plyrpt->room->barrz[i].barrstr < 7
      && (plyrpt->room->barrz[i].damaged || plyrpt->room->barrz[i].opntype==HOLE)) {
    wallptr=plyrpt->room->barrz[i];
    if (wallptr.damaged) {
      wallptr.barrstr++;
      wallptr.damaged=0;
    }
    if (wallptr.opntype==HOLE) {
      if (rand()%2) wallptr.opntype=DOOR;
      else wallptr.opntype=NONE;
      wallptr.stuck=0;
      wallptr.locked=0;
      wallptr.opnclos=CLOSED;
    }
    plyrpt->room->barrz[i]=wallptr;

    if (plyrpt->room->adjrm[i] && (junk=qsrooms(43,plyrpt->room->adjrm[i])) != NULL) {
      junk->barrz[opdir[i]]=wallptr;
      if (seeable(junk)) {
        prfmsg(BEENFIXD,direct[opdir[i]],i > 3 ? " " : " wall ");
        outroom(junk);
	/*setsroom(junk);*/
      }
    }
    prfmsg(WALLFIX);
    outprb(plyrpt->channel);
    /*setsroom(plyrpt->room);*/
    addpscore(plyrpt,1);
    plyrpt->bitems[which]=0;
    if (seeable(plyrpt->room)) {
      prfmsg(HASFIXD,plyrpt->plyrid,direct[i],i > 3 ? "." : " wall.");
      outrest(plyrpt);
    }
  }
  else {
    prfmsg(NOPROB);
    outprb(plyrpt->channel);
  }
}


VOID EXPORT reqrou(VOID)
{
  SHORT i,dir,attrib=0,*att1=NULL;
  struct broom *where;
  struct pitem *item;
  SHORT facility=MEDICAL,cost=0,max=25;
  CHAR *service="",*att2=NULL;
  if (margc < 2) {
    prfmsg(TYPEHELP);
    outprb(plyrpt->channel);
    return;
  }
  if (sameas(margv[1],"heal")) {
    if (plyrpt->room->features[0]==MEDICAL
        && plyrpt->req >= HEALREQ
        && plyrpt->hits < plyrpt->hmax) {
      plyrpt->hits += 5;
      if (plyrpt->hits > plyrpt->hmax) plyrpt->hits = plyrpt->hmax;
      plyrpt->req-=HEALREQ;
      prfmsg(HEALED);
      outprb(plyrpt->channel);
      return;
    }
    else {
      reqgoof();
      return;
    }
  }
  else if (sameas(margv[1],"recharge")) {
    if (plyrpt->bitems[0]
        && (item=pritems(plyrpt->bitems[0]))->mode==1) {
      if (margc==3) {
        if (*margv[2]=='f' || *margv[2]=='F') {
	  i=127-(127%item->FPU)-plyrpt->itmstat[0];
        }
        else {
	  i=icshort(atol(margv[2])*item->FPU);
         }
      }
      else {
	i=item->FPU;
      }

      if (i > 0
          && plyrpt->req >= (cost=i/5)
          && plyrpt->itmstat[0]+i < 127) {
        plyrpt->itmstat[0]+=i;
	plyrpt->req-=cost;
	prfmsg(RECHCOMP);
	outprb(plyrpt->channel);
	return;
      }
    }
    reqgoof();
    return;
  }
  else if (sameas(margv[1],"reinforce")) {
    if (margc==4
        && plyrpt->room->features[0]==TERMINAL
        && plyrpt->req >= REINREQ
        && (i=icatoi(margv[2])) != 0
        && i <= highroom
        && (where=qsrooms(44,i)) != NULL
        && (dir=samedir(3)) >= 0
        && where->barrz[dir].barrstr > 0
        && where->barrz[dir].barrstr < 6) {
      i=++where->barrz[dir].barrstr;
      where=qsrooms(45,where->adjrm[dir]);
      where->barrz[opdir[dir]].barrstr=i;
      plyrpt->req-=REINREQ;
      prfmsg(REINFORC);
      outprb(plyrpt->channel);
      return;
    }
    else {
      reqgoof();
      return;
    }
  }
  else if (sameas(margv[1],"unlock") || sameas(margv[1],"unclaim")) {
    if ((plyrpt->room->descript==26 || plyrpt->room->descript==27)
         && plyrpt->req >= UNCLAIMREQ
         && plyrpt->flags.claims) {
      plyrpt->room->descript=0;
      plyrpt->req-=UNCLAIMREQ;
      plyrpt->flags.claims=0;
      prfmsg(UNLOCK);
      outprb(plyrpt->channel);
    }
    else {
      reqgoof();
      return;
    }
  }
  else if (sameas(margv[1],"claim") || sameas(margv[1],"lock")) {
    for (i=0; i < NAREA && plyrpt->room->area[i]==0; i++);
    if (plyrpt->room->barrz[4].barrstr
        && plyrpt->room->barrz[5].barrstr
        && i==NAREA
        && plyrpt->flags.claims==0
        && plyrpt->room->descript==0
        && plyrpt->req >= CLAIMREQ
        && plyrpt->room->broomno != baseroom
        && ((*margv[1]=='l' || *margv[1]=='L') || plyrpt->team > 0)) {
      if (*margv[1]=='l' || *margv[1]=='L') {
        plyrpt->room->claim=plyrpt->plyrnum;
        plyrpt->room->descript=26;
      }
      else {
        plyrpt->room->claim=plyrpt->team;
        plyrpt->room->descript=27;
      }
      plyrpt->room->claimer=plyrpt->plyrnum;
      plyrpt->lroomno = plyrpt->room->broomno;
      plyrpt->cood[0] = plyrpt->room->ncood;
      plyrpt->cood[1] = plyrpt->room->ecood;
      plyrpt->cood[2] = plyrpt->room->ucood;
      plyrpt->req-=CLAIMREQ;
      /*plyrpt->room->rminfo.claimday=(day ? day-1 : 3);*/
      plyrpt->flags.claims=1;
      prfmsg(CLAIMED);
      outprb(plyrpt->channel);
      return;
    }
    else {
      reqgoof();
      return;
    }
  }
  else {
    switch (tolower(*margv[1])) {

    case 'h':
      max=125;
      cost=HITSREQ;
      service="Health";
      attrib=plyrpt->hmax;
      att1 = &plyrpt->hmax;
      break;
    case 's':
      cost=STRREQ;
      attrib=plyrpt->str;
      att2 = &plyrpt->str;
      service="Strength";
      break;
    case 'd':
      cost=DEXREQ;
      attrib=plyrpt->dex;
      att2 = &plyrpt->dex;
      service="Dexterity";
      break;
    case 'c':
      cost=CONREQ;
      attrib=plyrpt->con;
      att2 = &plyrpt->con;
      service="Constitution";
      break;
    }
    if (cost && attrib < max && plyrpt->req >= cost && plyrpt->room->features[0]==facility) {
      if (att1 != NULL) {
	(*att1)++;
      }
      else if (att2 != NULL) {
	(*att2)++;
      }
      plyrpt->req-=cost;
      prfmsg(UPGRADE,service);
      outprb(plyrpt->channel);
    }
    else {
      reqgoof();
    }
  }
}


SHORT EXPORT reqgoof(VOID)
{
  prfmsg(TYPEHELP);
  outprb(plyrpt->channel);
  return(1);
}


VOID EXPORT formrou(VOID)
{
  if (margc > 1 && plyrpt->team == 0) {
    unparse(1);
    if (formteam(plyrpt->plyrnum,margv[1])) {
      plyrpt->team=plyrpt->plyrnum;
      plyrpt->flags.captain=1;
      prfmsg(TEAMFORM,margv[1]);
      outprb(plyrpt->channel);
      return;
    }
    prfmsg(TEAMNAME);
    outprb(plyrpt->channel);
  }
  prfmsg(TEAMHELP);
  outprb(plyrpt->channel);
}


VOID EXPORT recrou(VOID)
{
  struct player *who;

  if (plyrpt->flags.captain) {
    rstrin();
    if ((who=findname(margv[1])) != NULL && who->team==0 && who->flags.shtlist==0) {
      who->team=-plyrpt->team;
      prfmsg(NOTIFY,who->plyrid);
      outprb(plyrpt->channel);
      prfmsg(RECRUIT,plyrpt->plyrid,teamreq(plyrpt->team),poss[plyrpt->flags.sex]);
      outprb(who->channel);
    }
    else {
      prfmsg(CANTRECR,margv[1]);
      outprb(plyrpt->channel);
    }
  }
  else {
    prfmsg(ONLYCAPT);
    outprb(plyrpt->channel);
  }
}


VOID EXPORT accrou(VOID)
{
  SHORT join=1;

  if (plyrpt->team >= 0) {
    prfmsg(NOOFFER);
    outprb(plyrpt->channel);
    return;
  }
  if (sameas(margv[0],"accept") && (join=addteam(-plyrpt->team,plyrpt->plyrnum)) != 0) {
    prfmsg(ACCEPT,teamreq(-plyrpt->team));
    outprb(plyrpt->channel);
    prfmsg(RECRUITD,plyrpt->plyrid);
    outteam(-plyrpt->team);
    plyrpt->team=-plyrpt->team;
    return;
  }
  else {
    if (join) {
      prfmsg(REJECT,teamreq(-plyrpt->team));
      outprb(plyrpt->channel);
      prfmsg(REJECTD,plyrpt->plyrid);
      outteam(-plyrpt->team);
      plyrpt->team=0;
      return;
    }
    prfmsg(NOROOM);
    outprb(plyrpt->channel);
    plyrpt->team=0;
  }
}


VOID EXPORT rosrou(VOID)
{
  if (plyrpt->team > 0) {
    teamrost(plyrpt->team);
  }
  else {
    prfmsg(BEMEMBER);
    outprb(plyrpt->channel);
  }
}


VOID EXPORT ejerou(VOID)
{
  struct player *who;//=NULL;
  struct broom *where;

  if (plyrpt->team > 0) {
    if (plyrpt->flags.captain) {
      dfaSetBlk(iplyr);
      unparse(1);
      if (sameto(margv[1],plyrpt->plyrid)) {
	prfmsg(ONLYDISB);
	outprb(plyrpt->channel);
	return;
      }
      if ((who=findname(margv[1])) != NULL && who->team==plyrpt->team) {
        prfmsg(EJECT,teamreq(plyrpt->team));
        outprb(who->channel);
      }
      else if (dfaAcqEQ(&miscplyr,capital(margv[1]),0) && plyrpt->team==miscplyr.team) {
        who=&miscplyr;
      }
      else {
        who=NULL;
      }
      if (who != NULL) {
        who->team=0;
        who->flags.captain=0;
        prfmsg(EJECTD,who->plyrid);
	outteam(plyrpt->team);
	if (who->flags.claims) {
	  if (who->lroomno && (where=qsrooms(0,who->lroomno)) != NULL) {
	    if (where->descript == 27) {
	      where->descript = 26;
	      where->claim = who->plyrnum;
	    }
	  }
	}
	dfaSetBlk(iplyr);
	if (who==&miscplyr) {
	  dfaUpdate(&miscplyr);
	}
        delmember(plyrpt->team,who->plyrnum);
	return;
      }
    }
  }
  prfmsg(CANTEJEC);
  outprb(plyrpt->channel);
}


VOID EXPORT resrou(VOID)
{
  SHORT i;
  struct broom *where;

  if (plyrpt->team > 0 && plyrpt->flags.captain==0) {
    delmember(plyrpt->team,plyrpt->plyrnum);
    i=plyrpt->team;
    plyrpt->team=0;
    if (plyrpt->flags.claims) {
      if (plyrpt->lroomno && (where=qsrooms(0,plyrpt->lroomno)) != NULL) {
	if (where->descript == 27) {
	  where->descript = 26;
	  where->claim = plyrpt->plyrnum;
	}
      }
    }
    prfmsg(RESIGND,plyrpt->plyrid);
    outteam(i);
    prfmsg(RESIGN,teamreq(i));
    outprb(plyrpt->channel);
    return;
  }
  prfmsg(NORESIGN);
  outprb(plyrpt->channel);
}


VOID EXPORT disbrou(VOID)
{
  SHORT i,team;
  struct broom *where;

  if (plyrpt->team > 0 && plyrpt->flags.captain) {
    if (teamcount(plyrpt->team) > 1) {
      prfmsg(DISCOUNT);
      outprb(plyrpt->channel);
      return;
    }
    team=plyrpt->team;
    prfmsg(DISBAND);
    for (i=0; i < pterms; i++) {
      if (player[i].flags.para && player[i].team==team) {
        player[i].team=0;
        player[i].flags.captain=0;
        outprb(player[i].channel);
      }
    }
    delteam(team);
    if (plyrpt->flags.claims
     && plyrpt->lroomno
     && (where=qsrooms(0,plyrpt->lroomno)) != NULL && where->descript == 27) {
      where->descript = 26;
      where->claim = plyrpt->plyrnum;
    }
    return;
  }
  prfmsg(NODISB);
  outprb(plyrpt->channel);
}


VOID EXPORT radrou(VOID)
{
  unparse(1);
  if (plyrpt->team > 0) {
    prf("RADIO FROM %s: %s\r",plyrpt->plyrid,margv[1]);
    plyrpt->team=-plyrpt->team;
    outteam(-plyrpt->team);
    plyrpt->team=-plyrpt->team;
    prf("Message sent.\r");
    outprb(plyrpt->channel);
    return;
  }
  prfmsg(NOXMIT);
  outprb(plyrpt->channel);
}


VOID EXPORT rptrou(VOID)
{
  SHORT i;

  for (i=0; i < MAXITM && plyrpt->bitems[i] != 21; i++);

  if (i==MAXITM) {
    prfmsg(NOPARTS);
    outprb(plyrpt->channel);
  }
  else {
    rmpitm(plyrpt,i);
    addpscore(plyrpt,10);
    prfmsg(SERVICE);
    outprb(plyrpt->channel);
  }
}


VOID EXPORT paintrou(VOID)
{
  SHORT i;
  for (i=0; i < MAXITM && plyrpt->room->features[i] && plyrpt->room->features[i] != SIGN; i++);
  if (margc > 1
      && i < MAXITM
      && plyrpt->ability.paint
      && signsec(plyrpt->room->broomno) < plyrpt->seclevel) {
    unparse(1);
    plyrpt->room->features[i]=SIGN;
    signmake(plyrpt->room->broomno,plyrpt->seclevel,margv[1]);
    prfmsg(SIGNDONE);
    outprb(plyrpt->channel);
    return;
  }
  saynope(plyrpt->channel);
}


VOID EXPORT rocketrou(VOID)
{
  SHORT dir,site,i,j=1,shots;

  hurtin=plyrpt->plyrnum;

  if (margc > 1 && plyrpt->bitems[0]==22) {
    shots=plyrpt->itmstat[0]&15;
    if ((dir=samedir(1)) >= 0 && shots) {
      if (plyrpt->itmstat[0]&128) {
        j=shots;
      }
      prf("Rockets away!\r");
      outprb(plyrpt->channel);
      for (i=0; i < j; i++) {
        site=rpath(plyrpt->room->broomno,dir,(plyrpt->itmstat[0]&112)==112 ? 999 : ((plyrpt->itmstat[0]&112) >> 4));
        explrock(qsrooms(46,site),dir);
        shots--;
      }
      plyrpt->itmstat[0]=(plyrpt->itmstat[0]&240) | (CHAR)shots;
      return;
    }
    else if (sameas(margv[1],"reload") && shots < 15 && (i=ico_name_fnditem(plyrpt->bitems,"rocket ammo")) >= 0) {
      shots+=5;
      if (shots > 15) shots=15;
      plyrpt->bitems[i]=0;
      plyrpt->itmstat[0]=(plyrpt->itmstat[0]&240) | (CHAR)shots;
      prfmsg(RELOADD);
      outprb(plyrpt->channel);
      return;
    }
    else if (sameas(margv[1],"mode")) {
      plyrpt->itmstat[0]^=128;
      if (plyrpt->itmstat[0]&128) {
	prfmsg(MODEBURS);
	outprb(plyrpt->channel);
      }
      else {
	prfmsg(MODESING);
	outprb(plyrpt->channel);
      }
      return;
    }
    else if (sameas(margv[1],"range") && margc==3) {
      if (*margv[2]=='f') {
	plyrpt->itmstat[0] |= 112;
	prfmsg(RANGEMAX);
	outprb(plyrpt->channel);
	return;
      }
      else if ((j=icatoi(margv[2])) < 7 && j >= 0) {
        plyrpt->itmstat[0]=(plyrpt->itmstat[0]&143) | (CHAR)(j << 4);
        prfmsg(RANGESET,(plyrpt->itmstat[0]&112) >> 4);
        outprb(plyrpt->channel);
	return;
      }
    }
  }
  prfmsg(TYPEROCK);
  outprb(plyrpt->channel);
}


VOID EXPORT annourou(VOID)
{
  if (margc > 1 && plyrpt->ability.announce && plyrpt->ability.annready==0) {
    unparse(1);
    prf("***\rMASTER CONTROL: %s\r",margv[1]);
    outall();
    plyrpt->ability.annready=1;
  }
  else {
    saynope(plyrpt->channel);
  }
}


VOID EXPORT ablerou(VOID)
{
  SHORT cost=0,go=0,st1=0,st2=1;

  if (sameas(margv[0],"disable")) {
    if (plyrpt->abcount) {
      st1=1;
      st2=0;
    }
    else {
      prfmsg(NODISAB);
      outprb(plyrpt->channel);
      return;
    }
  }
  if (margc==1) {
    prfmsg(ABILITY,integlevel);
    outprb(plyrpt->channel);
    return;
  }
  else if (plyrpt->abcount < plyrpt->seclevel || st1) {

    if (margc==3
        && sameto(margv[1],"integrate")
        && (st1 || plyrpt->req >= 600)
        && plyrpt->seclevel >= integlevel) {

      switch (tolower(*margv[2])) {

      case 'r':
        if (plyrpt->ability.integrater==st1) {
          plyrpt->ability.integrater=st2;
          prfmsg(INTEGR);
          go=1;
        }
        break;
      case 'a':
        if (plyrpt->ability.integratea==st1) {
          plyrpt->ability.integratea=st2;
          prfmsg(INTEGA);
          go=1;
        }
        break;
      case 'b':
        if (plyrpt->ability.integrateb==st1) {
          plyrpt->ability.integrateb=st2;
          prfmsg(INTEGB);
	  go=1;
        }
        break;
      case 'p':
	if (plyrpt->flags.integp==st1) {
	  plyrpt->flags.integp=st2;
	  prfmsg(INTEGP);
	  go=1;
	}
	break;
      default:
	prfmsg(NOINTEG);
	outprb(plyrpt->channel);
	return;
      }
      if (go) {
        plyrpt->req -= (st2 ? 600 : 0);
        plyrpt->abcount += (st2 ? 1 : -1);
        if (st1) {
	  /*clrprf();*/
	  prfptr = prfbuf;
	  prfmsg(ABCLEAR);
        }
      }
      else {
        prfmsg(NOTABLE);
      }
      outprb(plyrpt->channel);
      return;
    }
    else {
      switch (tolower(*margv[1])) {

      case 'a':
        cost=100*st2;
        if (plyrpt->ability.announce==st1 && abable(cost)) {
          plyrpt->ability.announce=st2;
          prfmsg(ABANNO);
          go=1;
        }
	else {
	  go=-1;
	}
        break;
      case 'd':
        cost=300*st2;
        if (plyrpt->ability.direct==st1 && abable(cost)) {
          plyrpt->ability.direct=st2;
          prfmsg(ABDIRE);
          go=1;
        }
        else go=-1;
        break;
      case 'l':
        cost=600*st2;
        if (plyrpt->ability.locate==st1 && abable(cost)) {
          plyrpt->ability.locate=st2;
          prfmsg(ABLOCA);
          go=1;
        }
        else go=-1;
        break;
      case 'p':
        cost=100*st2;
        if (plyrpt->ability.paint==st1 && abable(cost)) {
          plyrpt->ability.paint=st2;
          prfmsg(ABPAIN);
          go=1;
        }
        else go=-1;
        break;
      case 'r':
        cost=300*st2;
        if (plyrpt->ability.radar==st1 && abable(cost)) {
          plyrpt->ability.radar=st2;
          prfmsg(ABRADA);
          go=1;
        }
        else go=-1;
        break;
      case 's':
        cost=100*(plyrpt->ability.shield+1)*(plyrpt->ability.shield+1)*st2;
        if (plyrpt->ability.shield < (15+st1)
          && plyrpt->req >= cost &&
          ((st1 && plyrpt->ability.shield) || (st2 && plyrpt->seclevel > plyrpt->ability.shield))) {
          plyrpt->ability.shield += (st2 ? 1 : -1);
          prfmsg(ABSHIE,plyrpt->ability.shield);
          go=1;
        }
        else go=-1;
        break;
      case 't':
        cost=200*st2;
        if (plyrpt->ability.telerupt==st1 && abable(cost)) {
          plyrpt->ability.telerupt=st2;
          plyrpt->ability.teleon=st2;
          prfmsg(ABTELE);
          go=1;
        }
        else go=-1;
        break;
      case 'w':
        cost=300*st2;
        if (plyrpt->ability.warn==st1 && abable(cost)) {
          plyrpt->ability.warn=st2;
          plyrpt->warnno=0;
          prfmsg(ABWARN);
          go=1;
        }
        else go=-1;
        break;
      default:
	prfmsg(TYPEAB);
	outprb(plyrpt->channel);
	return;
      }
    }
  }
  else {
    prfmsg(COUNTABL);
    outprb(plyrpt->channel);
    go=0;
  }
  if (go==1) {
    plyrpt->req -= cost;
    plyrpt->abcount+= (st2 ? 1 : -1);
    if (st1) {
      /*clrprf();*/
      prfptr = prfbuf;
      prfmsg(ABCLEAR);
    }
    outprb(plyrpt->channel);
    return;
  }
  else if (go==-1) {
    prfmsg(NOABLE);
    outprb(plyrpt->channel);
  }
  prfmsg(TYPEAB);
  outprb(plyrpt->channel);
}


SHORT EXPORT abable(SHORT cost)
{
  if (plyrpt->req >= cost && plyrpt->seclevel >= (cost/100-1)) {
    return(1);
  }
  return(0);
}


VOID EXPORT integrou(VOID)
{
  SHORT i;
  CHAR c;

  for (i=0; i < MAXITM && plyrpt->room->bitems[i]==21; i++);
  if (i==MAXITM && margc==2 &&
     ( ( (c=icchar(tolower(*margv[1])))=='a' && plyrpt->ability.integratea)
       || (c=='b' && plyrpt->ability.integrateb)
       || (c=='r' && plyrpt->ability.integrater)
       || (c=='p' && plyrpt->flags.integp))) {

    for (i=0; i < MAXITM; plyrpt->room->bitems[i]=0, i++);

    switch (c) {

    case 'a':
      plyrpt->room->bitems[0]=ico_fnditem("rocket ammo");
      break;
    case 'b':
      plyrpt->room->bitems[0]=ico_fnditem("bomb");
      break;
    case 'r':
      plyrpt->room->bitems[0]=ico_fnditem("rocket rifle");
      break;
    case 'p':
      plyrpt->room->bitems[0]=ico_fnditem("plastic explosive");
      break;
    }
    plyrpt->room->itmstat[0]=0;
    prfmsg(INTGDONE);
    outprb(plyrpt->channel);
  }
  else {
    prfmsg(INTGHOW);
    outprb(plyrpt->channel);
  }
}


VOID EXPORT telerou(VOID)
{
  if (plyrpt->ability.telerupt) {
    plyrpt->ability.teleon = !plyrpt->ability.teleon;
    prf("Telerupt %s\r",plyrpt->ability.teleon ? "ON" : "OFF");
    outprb(plyrpt->channel);
  }
  else {
    prfmsg(NOTABLE);
    outprb(plyrpt->channel);
  }
}


VOID EXPORT locaterou(VOID)
{
  struct player *who;

  if (plyrpt->ability.locate) {
    if (margc > 1) {
      unparse(1);
      if ((who=findname(margv[1])) != NULL) {
	prf("%s is in Room %d at a distance of N: %d E: %d U: %d\r",
	  who->plyrid,who->room->broomno,who->room->ncood-plyrpt->room->ncood,
	  who->room->ecood-plyrpt->room->ecood,who->room->ucood-plyrpt->room->ucood);
	outprb(plyrpt->channel);
	return;
      }
    }
    saynope(plyrpt->channel);
  }
  else {
    prfmsg(NOTABLE);
    outprb(plyrpt->channel);
  }
}


VOID EXPORT directrou(VOID)
{
  struct event *ev;
  SHORT dir;

  if (plyrpt->ability.direct) {
    if (plyrpt->bitems[0]
     && sameas(pritems(plyrpt->bitems[0])->name,"armed bomb")
     && (ev=time_event_ask(plyrpt->itmstat[0])) != NULL) {
      if (margc==1) {
	prf("DIRECTION: %s\r",
	 (ev->param >= 0 && ev->param < 6) ? directi[ev->param] : "Not Set");
	outprb(plyrpt->channel);
	return;
      }
      else if ((dir=samedir(1)) >= 0) {
	ev->param=dir;
        prf("DIRECTION: Now set to %s\r",directi[dir]);
	outprb(plyrpt->channel);
	return;
      }
    }
    saynope(plyrpt->channel);
    return;
  }
  prfmsg(NOTABLE);
  outprb(plyrpt->channel);
}


VOID EXPORT warnrou(VOID)
{
  SHORT i=0,exists;
  struct player *who;//=NULL;

  dfaSetBlk(iplyr);
  if (plyrpt->ability.warn) {
    if (margc==1) {
      if (plyrpt->warnno==0) {
	    prfmsg(NOWARND);
	    outprb(plyrpt->channel);
	    return;
      }
      else {
        exists=dfaAcqEQ(&miscplyr,&plyrpt->warnno,1);
        if (exists) {
          prfmsg(WARNPLYR,miscplyr.plyrid,plyrpt->warndist);
	      outprb(plyrpt->channel);
	      return;
        }
      }
    }
    else if (margc==2 && sameto(margv[1],"off")) {
      plyrpt->warnno=0;
      prfmsg(WARNOFF);
      outprb(plyrpt->channel);
      return;
    }
    else {
      if ((who=findname(margv[1])) == NULL) {
        exists=dfaAcqEQ(&miscplyr,capital(margv[1]),0);
        if (exists) who=&miscplyr;
      }
      if (who==NULL || who->plyrnum==0) {
	    prfmsg(CANTWARN);
	    outprb(plyrpt->channel);
	    return;
      }
      if (margc==3) {
        i=icatoi(margv[2]);
      }
      if (margc==2 || i > 255 || i < 0) {
        i=5;
      }
      plyrpt->warndist=i;
      plyrpt->warnno=who->plyrnum;
      prfmsg(OKWARN,who->plyrid,plyrpt->warndist);
      outprb(plyrpt->channel);
      return;
    }
  }
  prfmsg(NOTABLE);
  outprb(plyrpt->channel);
}


VOID EXPORT rechargerou(VOID)
{
  struct pitem *item;
  SHORT i,cost;//=0;

  if (plyrpt->bitems[0] && (item=pritems(plyrpt->bitems[0]))->mode==1) {
    if (margc==2) {
      if (toupper(*margv[1]) =='F') {
	i=127-(127%item->FPU)-plyrpt->itmstat[0];
      }
      else {
	i=icshort(atol(margv[1])*item->FPU);
      }
    }
    else {
      i=item->FPU;
    }

    if (i > 0 && plyrpt->req >= (cost=i/5) && plyrpt->itmstat[0]+i < 127) {
      plyrpt->itmstat[0]+=i;
      plyrpt->req-=cost;
      prfmsg(RECHCOMP);
      outprb(plyrpt->channel);
      return;
    }
  }
  reqgoof();
  return;
}


CHAR * EXPORT inf_parsename(SHORT begin)
{
  SHORT i;
  CHAR *pt;

  stlcpy(namebuf,margv[begin],NAMEBUFSIZ);
  for (i=begin+1; i < margc-1; i++) {
    stlcat(namebuf," ",NAMEBUFSIZ);
    stlcat(namebuf,margv[i],NAMEBUFSIZ);
  }
  stlcat(namebuf," ",NAMEBUFSIZ);

  for (i=begin; i < margc-1; i++) {
    pt = strrchr(namebuf,' ');
    *pt = '\0';
    if (fndplyr(namebuf)) {
      break;
    }
  }
  if (i >= margc-1) {
    return(NULL);
  }
  plyr = fndplyr(namebuf);
  return(margv[margc-1-i+begin]);
}


VOID EXPORT endplxirou(VOID)
{
}

