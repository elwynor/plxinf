/***************************************************************************
 *   PLXIICO.C   V6.1.0                                  INFINITY COMPLEX *
 *   Item Handler                                                          *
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
#include "plxidef.h"
#include "plxinf.h"

struct pitem *infitems=NULL;
SHORT sprotoitem,nprotoitem;

//CHAR *strcpy();

static SHORT itmcount = PROTOITM;


struct pitem * EXPORT pritems(SHORT item)
{
  return(&infitems[item]);
}


SHORT EXPORT fritem(struct broom *where)
{
  SHORT i;

  for (i=0; (where->bitems[i]) && (i < MAXITM); i++);
  if (i == MAXITM) {
    return(-1);
  }
  else {
    return(i);
  }
}


SHORT EXPORT plaritm(SHORT what,SHORT stat) // CHAR stat
{
  SHORT i;

  if ((i = fritem(plyrpt->room)) < 0) {
    return(-1);
  }
  else {
    plyrpt->room->bitems[i] = what;
    plyrpt->room->itmstat[i] = stat;
    return(i);
  }
}


SHORT EXPORT shokitem(SHORT what)
{
  if (rand()%100 < pritems(what)->SUSCEP[0]) {
    return(what+1);
  }
  else {
    return(what);
  }
}


VOID EXPORT itmfail(struct player *who,SHORT which)
{
  SHORT laser;
  CHAR *andl="arms and legs";
  struct pitem *blk=pritems(who->bitems[which]);
  laser = (blk->mode==1 || blk->mode==4);

  prfmsg(MACGOOF,laser ? blk->name : andl);
  outprb(who->channel);
  prfmsg(MACGOOFD,who->plyrid,laser ? blk->name : andl);
  outrest(who);

  hurtin=who->plyrnum;
  hurtplyr(who,who->shots);
  if (laser) {
    rmpitm(who,which);
  }
}


VOID EXPORT rmpitm(struct player *who,SHORT which)
{
  who->bitems[which] = 0;
}


VOID EXPORT rdypitm(VOID)
{
  SHORT which;
  SHORT stat;

  if (margc == 1) {
    if (plyrpt->ready == 0) {
      prfmsg(NOREADY);
      outprb(plyrpt->channel);
      return;
    }
    else {
      for (which = 0; (which < MAXITM) && (plyrpt->bitems[which] != plyrpt->ready); which++);
      if (which == MAXITM) {
	prfmsg(DONTHAVE);
	outprb(plyrpt->channel);
	return;
      }
    }
  }
  else {
    which = fndwhich(1);
    plyrpt->ready = plyrpt->bitems[which];
  }
  stat = plyrpt->itmstat[which];
  plyrpt->bitems[which] = plyrpt->bitems[0];
  plyrpt->itmstat[which] = plyrpt->itmstat[0];
  plyrpt->bitems[0] = plyrpt->ready;
  plyrpt->itmstat[0] = stat;
  prfmsg(REDTOGO,pritems(plyrpt->ready)->name);
  outprb(plyrpt->channel);
  if (seeable(plyrpt->room)) {
    prfmsg(REDTOGOD,plyrpt->plyrid,poss[plyrpt->flags.sex],pritems(plyrpt->ready)->name);
    outrest(plyrpt);
  }
}


VOID EXPORT gekrou(VOID)
{
  prfmsg(SILLY);
  outprb(plyrpt->channel);
}


VOID EXPORT getrou(VOID)
{
  SHORT i,which;
  struct pitem *item;

  if (margc > 1 && isalpha(*margv[1])) {
    gekrou();
  }
  else {
    if (margc==1) {
      which=0;
    }
    else {
      which = fndwhich(1);
    }

    for (i = 0; (plyrpt->bitems[i]) && (i < MAXITM); i++);
    if (i == MAXITM) {
      prfmsg(HANDFULL);
      outprb(plyrpt->channel);
    }
    else if (plyrpt->room->bitems[which]==0) {
      prfmsg(NUTHIN);
      outprb(plyrpt->channel);
    }
    else if (notake(plyrpt->room->bitems[which])) {
      prfmsg(NOTAKE);
      outprb(plyrpt->channel);
    }
    else {
      item = pritems(plyrpt->room->bitems[which]);
      plyrpt->bitems[i] = plyrpt->bitems[0];
      plyrpt->itmstat[i] = plyrpt->itmstat[0];
      plyrpt->bitems[0] = plyrpt->room->bitems[which];
      plyrpt->itmstat[0] = plyrpt->room->itmstat[which];
      rmritm(plyrpt->room,which);
      prfmsg(GOT,item->name);
      outprb(plyrpt->channel);
      if (seeable(plyrpt->room)) {
	prfmsg(GOTD,plyrpt->plyrid ,article(item->name));
	outrest(plyrpt);
      }
      if (item->mode < 0 && item->mode != -11) { /* BAD */
	revact(item->number,icshort(-usrnum));
	if (!time_event_who(plyrpt->itmstat[which],icshort(usrnum),0)) {
	  plyrpt->bitems[which] = 10; /* BAD */
	}
      }
      if (plyrpt->ready==0) {
	plyrpt->ready = item->number;
      }
    }
  }
}


VOID EXPORT drprou(VOID)
{
  SHORT which,rwhich,count=0,count2=0;
  struct pitem *item;

  hurtin=plyrpt->plyrnum;

  if (margc==1) {
    which=0;
  }
  else {
    if (sameto(margv[1],"all")) {
      for (which=0; which < MAXITM; which++) {
	if (plyrpt->bitems[which] && !infitems[plyrpt->bitems[which]].flags.nodrop) {
	  count++;
	}
	if (!plyrpt->room->bitems[which]) {
	  count2++;
	}
      }
      if (count2 == 0) {
	prfmsg(NOSLOT);
      }
      else if (count == 0) {
	prfmsg(NODROP);
      }
      else {
	if (count > count2) {
	  count = count2;
	}
	count2 = 0;
	prf("OK, you dropped ");
	for (which = 0; which < MAXITM; which++) {
	  if (plyrpt->bitems[which]) {
	    item = &infitems[plyrpt->bitems[which]];
	    if (item->flags.nodrop) {
	      continue;
	    }
	    rwhich=plaritm(plyrpt->bitems[which],plyrpt->itmstat[which]);
	    if (item->mode < 0 && item->mode != -11) { /* BAD */
	      revact(item->number,plyrpt->room->broomno);
	      if (!time_event_who(plyrpt->room->itmstat[rwhich],0,plyrpt->room->broomno)) {
		plyrpt->room->bitems[rwhich] = 10; /* BAD */
	      }
	    }
	    rmpitm(plyrpt,which);
	    prf("the %s",item->name);
	    count2++;
	    if (count2==count) {
	      prf(".\r");
	      break;
	    }
	    else if (count2==count-1) {
	      if (count==2) {
		prf(" and ");
	      }
	      else {
		prf(", and ");
	      }
	    }
	    else {
	      prf(", ");
	    }
	  }
	}
      }
      outprb(plyrpt->channel);
      return;
    }
    which = fndwhich(1);
  }

  if (plyrpt->bitems[which] == 0) {
    prfmsg(NUTHIN);
    outprb(plyrpt->channel);
    return;
  }

  if (plyrpt->bitems[which]==6) { /* BAD */
    SHORT ick[]={2,4,5,6,19,22,23};/* BAD */
    plyrpt->bitems[which]=ick[rand()%7];
  }

  item = pritems(plyrpt->bitems[which]);

  if ((rwhich=plaritm(plyrpt->bitems[which],plyrpt->itmstat[which])) != -1) {
    prfmsg(DROP,item->name);
    outprb(plyrpt->channel);

    if (seeable(plyrpt->room)) {
      prfmsg(DROPD,plyrpt->plyrid,poss[plyrpt->flags.sex],item->name);
      outrest(plyrpt);
    }
    if (item->mode < 0 && item->mode != -11) { /* BAD */
      revact(item->number,plyrpt->room->broomno);
      if (!time_event_who(plyrpt->room->itmstat[rwhich],0,plyrpt->room->broomno)) {
	plyrpt->room->bitems[rwhich] = 10; /* BAD */
      }
    }
    rmpitm(plyrpt,which);
  }
  else {
    prfmsg(NOSLOT,item->name);
    outprb(plyrpt->channel);
  }
  if (plyrpt->room->barrz[5].barrstr == 0) {
    fallitem(plyrpt->room,rwhich);
    if (chekfall(plyrpt)) {
      fallplyr(plyrpt);
    }
  }
}


SHORT EXPORT ico_name_fnditem(SHORT *ptr,CHAR *name)
{
  SHORT what;

  if ((what=ico_fnditem(name)) == 0) {
    return(-1);
  }
  else {
    return(fnditem(ptr,what));
  }
}


SHORT EXPORT fnditem(SHORT *ptr,SHORT what)
{
  SHORT i;

  for (i=0; i < MAXITM && ptr[i] != what; i++);
  if (i < MAXITM) {
    return(i);
  }
  return(-1);
}


VOID EXPORT rmritm(struct broom *where,SHORT which)
{
  where->bitems[which] = 0;
}


SHORT EXPORT fndwhich(SHORT word)
{
  SHORT i;

  i = icatoi(margv[word]);
  if ( (i < 0) || (i >= MAXITM) ) {
    return(0);
  }
  else {
    return(i);
  }
}


struct pitem * EXPORT newitm(SHORT proto)
{
  SHORT i;

  for (i=PROTOITM; (i < itmcount) && (infitems[i].number != 0); i++);

  if (i==ITMSLOTS) {
    prfmsg(NOSPACE);
    outprb(plyrpt->channel);
    return(infitems);
  }

  movmem(&infitems[proto],&infitems[i],sizeof(struct pitem));
  infitems[i].number = i;
  if (i == itmcount) {
    itmcount++;
  }
  return(&infitems[i]);
}


VOID EXPORT delitm(SHORT what)
{
  infitems[what].number = 0;
}


VOID EXPORT ico_prepitem(VOID)
{
  if (infitems==NULL) {
    infitems=(struct pitem *)alcmem(sizeof(struct pitem)*20);
    setmem(infitems,sizeof(struct pitem)*20,0);
    sprotoitem = 20;
    stlcpy(infitems[0].name,"nothing",sizeof(infitems[0].name));
    nprotoitem = 1;
    comp_loaditems();
  }
}


VOID EXPORT ico_resizeitem(VOID)
{
  struct pitem *tmp;

  tmp = infitems;
  infitems=(struct pitem *)alcmem(sizeof(struct pitem)*(sprotoitem+20));
  setmem(infitems,sizeof(struct pitem)*(sprotoitem+20),0);
  movmem(tmp,infitems,sizeof(struct pitem)*sprotoitem);
  free(tmp);
  sprotoitem += 20;
}


SHORT EXPORT ico_additem(struct pitem *item)
{
  SHORT i;

  for (i=0; i < nprotoitem; i++) {
    item->number = i;
    if (memcmp(item,&infitems[i],sizeof(struct pitem))==0) {
      return(i);
    }
    /*else if (sameas(item->name,infitems[i].name)) {
      comp_upditem(i,item);
      return(i);
    } */
  }
  nprotoitem++;

  if (nprotoitem > sprotoitem) {
    ico_resizeitem();
  }
  movmem(item,&infitems[nprotoitem-1],sizeof(struct pitem));
  item->number = nprotoitem-1;
  comp_saveitem(nprotoitem-1,item);
  return(nprotoitem-1);
}


SHORT EXPORT notake(SHORT item)
{
  SHORT nobounce[]={2,-8,-11};
  SHORT i,type;

  type = pritems(item)->mode;

  for (i=1; i <= nobounce[0]; i++) {
    if (type==nobounce[i]) {
      return(1);
    }
  }
  return(0);
}


SHORT EXPORT ico_fnditem(CHAR *name)
{
  SHORT i;

  for (i=0; i < nprotoitem; i++) {
    if (sameas(infitems[i].name,name)) {
      return(i);
    }
  }
  return(0);
}

VOID EXPORT endplxiico(VOID) {}
