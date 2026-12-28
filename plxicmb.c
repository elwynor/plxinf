/***************************************************************************
 *   PLXICMB.C   V6.1.0                                  INFINITY COMPLEX *
 *   Combat and Damage Routines                                            *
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

extern SCHAR roll;
extern SHORT rd;
CHAR aname[PLYRIDSIZ];

VOID EXPORT startplxicmb(VOID)
{
}


VOID EXPORT laserper(struct player *who,SHORT strength)
{
  strength -= who->ability.shield;
  if (strength < 0) {
    strength=0;
  }
  hurtplyr(who,strength);
}


VOID EXPORT hurtplyr(struct player *who,SHORT damage)
{
  SHORT i,kk;
  LONG score=0L;

  if (who->hits > 0 && !who->flags.protect) {
    who->hits -= damage;
    if (damage > who->con && who->sdelay==0) {
      who->sdelay += damage;
    }
    prf("*** DAMAGE %d\r",damage);
    outprb(who->channel);
    if (who->flags.shtlist) {
      writesp(plyridx(who));
    }
    if (who->hits <= 0) {
      if (hurtin==0) {
      	prfmsg(REDORMAT,who->plyrid);
      }
      for (i=0; i < pterms && player[i].plyrnum != hurtin; i++);
      if (i < pterms && hurtin) {
	      prf("MASTER CONTROL: %s %s just reformatted %s %s",
	       RANK((&player[i])), player[i].plyrid, RANK(who), who->plyrid);
	      if (who->flags.shtlist) {
	        if (who->plyrnum) {
	          score = (LONG)who->seclevel * 25L;
	        }
	        else {
	          if (who->flags.commie) {
	            if (who->flags2.leader) {
		            score = 15000L / (10L + (LONG)player[i].seclevel * 5L);
             		movmem(player[i].plyrid,aname,PLYRIDSIZ);
	            }
	            else if (who->flags2.bloodlust) {
	  	          score = 8000L / (10L + (LONG)player[i].seclevel * 5L);
	            }
	            else {
		            score = 4000L / (10L + (LONG)player[i].seclevel * 5L);
	            }
	          }
	        }
	      }
	      else {
	        score = who->seclevel * 50L;
	      }

	      for (kk=0; kk < 2; kk++) {
	        if (abs(who->kill[kk]) == player[i].plyrnum) {
	          if (who->kill[kk] > 0) {
	            score /= 2;
	            who->kill[kk] = -who->kill[kk];
	          }
	          else if (who->kill[kk] < 0) {
	            score /= 10L;
	            if (who->something > 99) {
		            who->something++;
	            }
	            else {
		            who->something = 100;
	            }
	          }
	          break;
	        }
	      }
	      if (kk==2 && who->plyrnum) {
	        who->kill[1] = who->kill[0];
	        who->kill[0] = player[i].plyrnum;
	      }
        
	      if (who==&player[i]) {
	        score=0L;
	      }
	      else {
	        if (who->flags.wanted) {
	          prfmsg(CRIMINAL);
	          score *= 2L;
	        }
	        if (who->team && who->plyrnum && who->team == player[i].team) {
	          prfmsg(TRAITOR,poss[player[i].flags.sex]);
	          player[i].flags.wanted=1;
	          score = 0L;
	        }
	      }
	      prf(".\r");
	      outall();
	      if (score > 0L) {
	        addpscore(&player[i],(SHORT)score);
	        if (player[i].team > 0) {
	          addscore(player[i].team,(SHORT)score);
	        }
	        prf("***\r%d POINTS\r",(SHORT)score);
	      }
	      else {
	        prf("***\rNO POINTS\r");
	      }
	      outprb(player[i].channel);
      }
      if (who->flags.shtlist==0) {
	      prfmsg(YERDEAD);
	      outprb(who->channel);
      }
      if (who->room->barrz[5].barrstr == 0) {
	      fallplyr(who);
      }
    }
  }
  else {
    if (!explosion) {
      for (i=0; i < pterms && player[i].plyrnum != hurtin; i++);
      if (hurtin && i < pterms && &player[i] != who) {
	      prf("%s is temporarily protected from damage.\r",who->plyrid);
	      outprb(player[i].channel);
      }
    }
  }
}


VOID EXPORT shootrou(VOID)
{
  SHORT seen,sees;
  VOID (*firerou)(struct player *who,SHORT strength) = NULL; // was VOID (*firerou)(VOID) which was suspicious pointer
  struct player *who;//=NULL;
  struct pitem *what;
  CHAR *awhat,*orig,*targ,*some="Someone";

  hurtin=plyrpt->plyrnum;

  if (margc==1) {
    if ((plyr = plyrpt->watch) == NULL) {
      prfmsg(NOWATCH);
      outprb(plyrpt->channel);
      return;
    }
    else if (!plyrsee(plyrpt,plyr->room)) {
      prfmsg(NEARBY,plyr->plyrid);
      outprb(plyrpt->channel);
      return;
    }
  }
  else {
    rstrin();
    if ((plyr=inf_plyrtarg(plyrpt,margv[1])) == NULL) {
      prfmsg(NEARBY,margv[1]);
      outprb(plyrpt->channel);
      return;
    }
  }

  plyrpt->shots++;
  who=plyr;

  if (plyrpt->flags.protect) {
    prfmsg(NOFAIR);
    outprb(plyrpt->channel);
    return;
  }
  else if (plyr->flags.protect) {
    prfmsg(NOTNICE);
    outprb(plyrpt->channel);
    return;
  }
  else if (plyrpt->plyrnum
    && plyr->flags.shtlist==0
    && plyr->seclevel==0
  && plyrpt->seclevel) {
    prfmsg(PICKONBG);
    outprb(plyrpt->channel);
    return;
  }
  else if (plyrpt->plyrnum
    && plyr->flags.shtlist==0
    && plyrpt->seclevel==0
  && plyr->seclevel) {
    prfmsg(PICKONLT);
    outprb(plyrpt->channel);
    return;
  }

  what = pritems(plyrpt->bitems[0]);
  awhat = article(what->name);
  sees = seeable(plyrpt->room);
  seen = seeable(who->room);

  if (sees) {
    orig = plyrpt->plyrid;
  }
  else {
    orig = some;
  }
  if (seen) {
    targ = who->plyrid;
  }
  else {
    targ = some;
  }

  switch (what->mode) {

  case 1:
    firerou = laserper;
    break;
  default:
    prfmsg(NOTGUN);
    outprb(plyrpt->channel);
    break;
  }
  if (firerou) {
    if (plyrpt->itmstat[0] <= 0) {
      prfmsg(JUSTBEEP,what->name);
      outprb(plyrpt->channel);
      prfmsg(BEEPING,orig,what->name);
      outrest(plyrpt);
    }
    else {
      prf("***\r%s is firing %s!\r",orig,awhat);
      outsbut2(plyrpt->room,who);
      if (cmpatt(plyrpt->dex,icchar(distanci(plyrpt->room,who->room)*5),0)) {
	 if (sees && seen) {
	   prf("You shot %s with the %s!\r",targ,what->name);
	 }
	 else {
	   prf("You shoot your %s blindly.\r",what->name);
	 }
	 outprb(plyrpt->channel);
	 prf("%s just shot you with %s from %s!\r"
	   ,seen ? orig : targ,awhat,directioi(who->room,plyrpt->room));
	 outprb(who->channel);
	 if (seen) {
	   prf("%s has been shot with %s!\r",targ,awhat);
	   outsbut2(who->room,who);
	 }
	 firerou(who,what->PARAM);
      }
      else {
	if (sees && seen) {
	  prf("You missed...\r");
	  outprb(plyrpt->channel);
	}
	else {
	  prf("You shoot your %s blindly.\r",what->name);
	  outprb(plyrpt->channel);
	}
	prf("%s just missed you with %s from %s!\r"
	  ,seen ? orig : targ,awhat,directioi(who->room,plyrpt->room));
	outprb(who->channel);
	if (seen) {
	  prf("%s was just missed by %s!\r",who->plyrid,awhat);
	  outsbut2(who->room,who);
	}
      }
      plyrpt->itmstat[0] -= what->FPU;
      if (plyrpt->itmstat[0] < 0) {
	itmfail(plyrpt,0);
      }
    }
  }
}


SHORT EXPORT explplyr(struct player *who,SHORT what)
{
  SHORT which,i,whereno=who->room->broomno;
  struct pitem *item = pritems(what);

  hurtin=who->plyrnum;

  which = fnditem(who->bitems,what);
  if (which < 0) {
    return(0);
  }
  else {
    prfmsg(JUSTBOOM,item->name,item->PARAM);
    outprb(who->channel);
    prfmsg(OTHRBOOM,item->name,who->plyrid);
    outrest(who);
    outexpl(who->room,item->PARAM);
    hurtarea(who->room,item->PARAM);
    clrmode=1;  /* MODE SJN */
    for (i=0; i < 6; i++) {
      if (who->room->barrz[i].barrstr != 0) {
	expllist(whereno,item->PARAM,i,hurtin);
      }
    }
    clrmode=0; /* MODE SJN */
    if (sameas(item->name,"armed bomb")) {
      bomb(who->room,who->itmstat[which]);
    }
    rmpitm(who,which);
    delevent(what);
    return(1);
  }
}


VOID EXPORT hurtrest(struct player *who,SHORT strength)
{
  struct player *pp;

  for (pp = plyrpt->room->roomhdr; pp != NULL; pp = pp->plink) {
    if (pp != who) {
      hurtplyr(pp, strength);
    }
  }
}


VOID EXPORT hurtroom(struct broom *where,SHORT strength)
{
  struct player *pp;

  for (pp=where->roomhdr; pp != NULL; hurtplyr(pp,strength),pp = pp->plink);
}


VOID EXPORT hurtarea(struct broom *where,SHORT strength)
{
  SHORT i,estr;

  for (i=0; i < pterms; i++) {
    if (player[i].flags.para && overlap(player[i].room,where)) {
      estr = strength-distanci(player[i].room,where);
      if (estr > 0) {
	hurtplyr(&player[i],estr);
      }
    }
  }
}


VOID EXPORT explroom(struct broom *where,SHORT what)
{
  SHORT which,i,whereno=where->broomno;
  struct pitem *item = pritems(what);

  which = fnditem(where->bitems,what);
  if (which < 0) {
    return;
  }
  else {
    prfmsg(ITMBOOM,item->name);
    outroom(where);
    outexpl(where,item->PARAM);
    hurtarea(where,item->PARAM);
    clrmode=1; /* MODE SJN */
    for (i=0; i < 6; i++) {
      if (where->barrz[i].barrstr != 0) {
	expllist(whereno,item->PARAM,i,hurtin);
      }
    }
    clrmode=0; /* MODE SJN */
    if (sameas(item->name,"armed bomb")) {
      where = qsrooms(29,whereno);
      bomb(where,where->itmstat[which]);
    }
    where = qsrooms(30,whereno);
    rmritm(where,which);
    delevent(what);
  }
}


VOID EXPORT armrou(VOID)
{
  SHORT which,what,stat,event; //what=0

  if (margc > 1) {
    which = fndwhich(1);
  }
  else {
    which = 0;
  }

  what = plyrpt->bitems[which];
  stat = plyrpt->itmstat[which];

  switch (pritems(what)->mode)  {

  case 2:
    event=time_event_add(0,SPARK_EVENT,(SHORT)(plyrpt-player),0,plyrpt->plyrnum,-1,10);
    plyrpt->bitems[which] += 1;
    plyrpt->itmstat[which] = event;
    prfmsg(ITSARMED,pritems(what)->name);
    outprb(plyrpt->channel);
    return;

  case 5:
    if (stat > 0) {
      event=time_event_add(0,JET_EVENT,(SHORT)(plyrpt-player),0,plyrpt->plyrnum,stat,10);
      plyrpt->bitems[which] = ico_fnditem("jetpack (on)");
      plyrpt->itmstat[which] = event;
      /*what = grenact(which,2);*/
      prfmsg(JETON);
      outprb(plyrpt->channel);
    }
    else {
      prfmsg(JETHISS);
      outprb(plyrpt->channel);
    }
    return;

  case 6:
    /*
    what = grenact(which,0);
    if (what) {
      plyrpt->bitems[which] = what;
      explplyr(plyrpt,what);
      what = -1;
    } */
    comb_explplyr(plyrpt,which,0);
    rmpitm(plyrpt,which);
    return;

  case 8:
    /*
    what = grenact(which,1);
    if (what) {
      stat = pritems(what)->PARAM;
      prfmsg(SMOKEARM);
      outprb(plyrpt->channel);
    }
    */
    time_addsmoke(plyrpt->room->broomno,30);
    rmpitm(plyrpt,which);
    return;

  default:
    saynope(plyrpt->channel);
    what = -1;
    break;
  }
  if (what==0) {
    saynope(plyrpt->channel);
  }
  if (what > 0) {
    plyrpt->bitems[which] = what;
    plyrpt->itmstat[which] = stat;
  }
}


VOID EXPORT disrou(VOID)
{
  SHORT which;
  struct pitem *item;

  if (margc > 1) {
    which = fndwhich(1);
  }
  else {
    which = 0;
  }

  item = pritems(plyrpt->bitems[which]);

  switch (item->mode) {

  case -2:
    prfmsg(STAYSON);
    outprb(plyrpt->channel);
    break;
  case -5:
    plyrpt->itmstat[which] = time_event_del(plyrpt->itmstat[which]);
    /*delevent(item->number);*/
    plyrpt->bitems[which] = ico_fnditem("jetpack");
    prfmsg(JETOFF);
    outprb(plyrpt->channel);
    prfmsg(JETOFFD,plyrpt->plyrid,poss[plyrpt->flags.sex]);
    outrest(plyrpt);
    if (chekfall(plyrpt)) {
      fallplyr(plyrpt);
    }
    break;
  default:
    prfmsg(NOSHUT);
    outprb(plyrpt->channel);
    break;
  }
}


SHORT EXPORT grenact(SHORT which,SHORT offset)
{
  struct pitem *item;

  item = newitm(plyrpt->bitems[which]+offset);
  if (item->number == 0) {
    return(0);
  }
  if (addact(item->number,icshort(-(plyrpt-player)))==0) {
    return(0);
  }
  item->plyrnum=plyrpt->plyrnum;
  return(item->number);
}


VOID EXPORT outexpl(struct broom *where,SHORT strength)
{
  miscplyr.plink = plyrpt;
  plyrpt = &miscplyr;
  miscplyr.room = where;
  outdist(1,strength,"You hear an explosion from");
  plyrpt = miscplyr.plink;
}


VOID EXPORT wtcrou(VOID)
{
  if (margc==1 || (margc==2 && *margv[1] == '?')) {
    if (plyrpt->watch != NULL) {
      prfmsg(YOUWATCH,plyrpt->watch->plyrid);
      outprb(plyrpt->channel);
    }
    else {
      prfmsg(NOWATCH);
      outprb(plyrpt->channel);
    }
  }
  else if (seeable(plyrpt->room)==0) {
    prfmsg(CANTSEE);
    outprb(plyrpt->channel);
  }
  else {
    /*unparse(1);*/
    rstrin();
    if ((plyrpt->watch = inf_plyrtarg(plyrpt,margv[1])) != NULL) {
      prfmsg(WATCHER,plyrpt->watch->plyrid);
      outprb(plyrpt->channel);
      prfmsg(WATCHED,plyrpt->plyrid);
      outprb(plyrpt->watch->channel);
      prfmsg(WATCHING,plyrpt->plyrid,plyrpt->watch->plyrid);
      outbut2(plyrpt->watch);
    }
    else {
      prfmsg(NOTAROUN,margv[1]);
      outprb(plyrpt->channel);
    }
  }
}


VOID EXPORT kikrou(VOID)
{
  struct player *who;
  SHORT diff;

  hurtin=plyrpt->plyrnum;

  if (margc==1) {
    if ((plyr = plyrpt->watch) == NULL) {
      prfmsg(NOWATCH);
      outprb(plyrpt->channel);
      return;
    }
  }
  else {
    rstrin();
    if ((plyr=inf_plyrtarg(plyrpt,margv[1])) == NULL) {
      prfmsg(NEARBY,margv[1]);
      outprb(plyrpt->channel);
      return;
    }
    parsin();
  }
  plyrpt->shots++;

  if (plyrpt->room != plyr->room) {
    prfmsg(NEARBY,plyr->plyrid);
    outprb(plyrpt->channel);
    return;
  }

  who=plyr;
  if (plyrpt->flags.protect) {
    prfmsg(NOFAIR);
    outprb(plyrpt->channel);
    return;
  }
  else if (plyr->flags.protect) {
    prfmsg(NOTNICE);
    outprb(plyrpt->channel);
    return;
  }
  else if (plyrpt->plyrnum
    && plyr->flags.shtlist==0
    && plyr->seclevel==0
  && plyrpt->seclevel) {
    prfmsg(PICKONBG);
    outprb(plyrpt->channel);
    return;
  }
  else if (plyrpt->plyrnum
    && plyr->flags.shtlist==0
    && plyrpt->seclevel==0
  && plyr->seclevel) {
    prfmsg(PICKONLT);
    outprb(plyrpt->channel);
    return;
  }

  if (plyrpt == who->watch) {
    diff=50;
  }
  else {
    diff=0;
  }

  if (cmpatt(plyrpt->dex,who->dex,diff)) {
    gerundm(0);
    prfmsg(KICKED,plyrpt->plyrid,margv[0]);
    outprb(who->channel);
    diff = rd;
    if (cmpatt(plyrpt->str,who->con,0) && who->sdelay == 0) {
      stunplyr(who,plyrpt->str);
    }
    if (diff < 0) {
      hurtplyr(who,1);
    }
    else if (diff > 30 && diff < 50) {
      hurtplyr(who,2);
    }
    else if (diff >= 50) {
      hurtplyr(who,3);
    }
    prfmsg(KICKER,margv[0],who->plyrid);
    outprb(plyrpt->channel);
    prfmsg(KICKING,plyrpt->plyrid,margv[0],who->plyrid);
    outbut2(who);
  }
  else {
    prfmsg(MISSKIKD,plyrpt->plyrid,margv[0]);
    outprb(who->channel);
    prfmsg(MISSKIKR,who->plyrid,margv[0]);
    outprb(plyrpt->channel);
    prfmsg(MISSKIKG,plyrpt->plyrid,margv[0],who->plyrid);
    outbut2(who);
  }
}



VOID EXPORT stunplyr(struct player *who,SHORT dam)
{
  who->sdelay += dam;
  prf("\r*** STUN %d\r",dam);
  outprb(who->channel);
}


VOID EXPORT attrou(VOID)
{
  switch (pritems(plyrpt->bitems[0])->mode) {
   case 0:
     kikrou();
     break;
   case 1:
     shootrou();
     break;
   default:
     clubrou();
  }
}


VOID EXPORT clubrou(VOID)
{
  struct player *who;
  SHORT diff,dam;
  struct pitem *itm;

  hurtin=plyrpt->plyrnum;

  if (margc==1) {
    if ((plyr = plyrpt->watch) == NULL) {
      prfmsg(NOWATCH);
      outprb(plyrpt->channel);
      return;
    }
  }
  else {
    rstrin();
    if ((plyr=inf_plyrtarg(plyrpt,margv[1])) == NULL) {
      prfmsg(NEARBY,margv[1]);
      outprb(plyrpt->channel);
      return;
    }
    parsin();
  }

  plyrpt->shots++;

  if (plyrpt->room != plyr->room) {
    prfmsg(NEARBY,plyr->plyrid);
    outprb(plyrpt->channel);
    return;
  }

  who=plyr;
  if (plyrpt->flags.protect) {
    prfmsg(NOFAIR);
    outprb(plyrpt->channel);
    return;
  }
  else if (plyr->flags.protect) {
    prfmsg(NOTNICE);
    outprb(plyrpt->channel);
    return;
  }
  else if (plyrpt->plyrnum
    && plyr->flags.shtlist==0
    && plyr->seclevel==0
  && plyrpt->seclevel) {
    prfmsg(PICKONBG);
    outprb(plyrpt->channel);
    return;
  }
  else if (plyrpt->plyrnum
    && plyr->flags.shtlist==0
    && plyrpt->seclevel==0
  && plyr->seclevel) {
    prfmsg(PICKONLT);
    outprb(plyrpt->channel);
    return;
  }

  if (plyrpt->bitems[0]==0) {
    kikrou();
    return;
  }

  itm = pritems(plyrpt->bitems[0]);
  dam = (itm->mode == 3 ? itm->PARAM : 1);

  if (plyrpt == who->watch) {
    diff=50;
  }
  else {
    diff=0;
  }
  gerundm(0);
  if (cmpatt(plyrpt->dex,who->dex,diff)) {
    prfmsg(CLUBBED,plyrpt->plyrid,margv[0],article(itm->name));
    outprb(who->channel);
    diff = rd;
    if (cmpatt(icchar(plyrpt->str + dam),who->con,0) && who->sdelay == 0) {
      stunplyr(who,plyrpt->str + dam);
    }
    if (diff <= 30) {
      hurtplyr(who,dam);
    }
    else if (diff > 30 && diff < 50) {
      hurtplyr(who,dam+1);
    }
    else if (diff >= 50) {
      hurtplyr(who,dam+3);
    }
    prfmsg(CLUBBER,margv[0],who->plyrid,itm->name);

    outprb(plyrpt->channel);
    prfmsg(CLUBBING,plyrpt->plyrid,margv[0],who->plyrid,article(itm->name));
    outbut2(who);
    plyrpt->bitems[0]=shokitem(itm->number);
  }
  else {
    prfmsg(MISSCLBD,plyrpt->plyrid,margv[0],article(itm->name));
    outprb(who->channel);
    prfmsg(MISSCLBR,who->plyrid,itm->name);
    outprb(plyrpt->channel);
    prfmsg(MISSCLBG,plyrpt->plyrid,margv[0],who->plyrid,article(itm->name));
    outbut2(who);
  }
}


VOID EXPORT explo(struct broom *where,SHORT strength,SHORT dir)
{
  SHORT i,thereno,sum;
  struct broom *there;

  thereno = where->broomno;

  if ( (i=damwall(where,strength,dir)) != 0) {
    there = qsrooms(31,qsrooms(32,thereno)->adjrm[dir]);
    /*prfmsg(ROOMBOOM);*/
    prf("***\rThe room suddenly explodes!\r");
    outroom(there);
    hurtroom(there,i);
    /*clrprf();*/
    prfptr = prfbuf;
    expllist(there->broomno,i,dir,hurtin);
    if ((sum = comb_collateral(there,i)) != 0) {
      outexpl(there,sum);
      hurtarea(there,sum);
      for (i=0; i < 6; i++) {
	if (where->barrz[i].barrstr != 0) {
	  expllist(there->broomno,sum,i,hurtin);
	}
      }
    }
  }
}


SHORT EXPORT damwall(struct broom *where,SHORT strength,SHORT dir)
{
  SHORT chance,effstr,succ,snot,glot,cood[3];
  SHORT whereno=where->broomno;
  struct broom *there;
  struct barrier barr;

  effstr = where->barrz[dir].barrstr;
  if (effstr == 0) {
    return(strength-2 < 0 ? 0 : strength-1);
  }

  if (effstr == 7) {
    return(0);
  }

  if (where->barrz[dir].opntype != NONE) {
    effstr -= 1;
  }

  succ = 0;
  chance = strength * 4 - effstr * 10;

  snot = rand()%100;
  glot = rand()%100;

  if (where->barrz[dir].stuck) {
    where->barrz[dir].stuck=0;
  }

  if (where->barrz[dir].damaged == 0 && snot < chance) {
    where->barrz[dir].barrstr -= 1;
    where->barrz[dir].damaged = 1;
    prfmsg(WALLBUCK,direct[opdir[dir]]);
    succ = 1;
  }

  if (ispassi(where,dir)) {
    strength -= 3;
  }
  else {
    if (glot < chance) {
      where->barrz[dir].opntype = HOLE;
      where->barrz[dir].opnclos = OPEN;
      where->barrz[dir].stuck = 0;
      prfmsg(WALLSPLT,direct[opdir[dir]]);
      succ = 2;
      /*setsroom(where);*/
      strength -= (effstr+1);
    }
    else {
      strength=0;
    }
  }

  if (strength < 0) {
    strength = 0;
  }

  barr = where->barrz[dir];
  cood[0] = where->ncood;
  cood[1] = where->ecood;
  cood[2] = where->ucood;
  cood[dir/2] += dir%2 == 0 ? 1 : -1;
  there = qscoods(cood[0],cood[1],cood[2]);
  if (succ) {
    outroom(there);
  }
  there->barrz[opdir[dir]] = barr;
  if (succ==2) {
    /*setsroom(there);*/
    there->adjrm[opdir[dir]] = whereno;
    whereno = there->broomno;
    there = qsrooms(33,there->adjrm[opdir[dir]]);
    there->adjrm[dir] = whereno;
  }
  return(strength);
}


VOID EXPORT bomb(struct broom *where,SHORT set)
{
  SHORT dir,ete[6],etecnt=0,cood[3];

  for (dir=0; dir < 6; dir++) {
    if (where->adjrm[dir]==0
	&& where->barrz[dir].barrstr==7
	&& where->barrz[dir].opntype==NONE) {
      ete[etecnt++]=dir;
    }
    else if (dir==set) {
      set=-1;
    }
  }
  if (etecnt==0) {
    return;
  }
  if (set > 5 || set < 0) {
    dir=ete[rand()%etecnt];
  }
  else {
    dir=set;
  }
  cood[0] = where->ncood;
  cood[1] = where->ecood;
  cood[2] = where->ucood;
  cood[dir/2] += (dir%2==0 ? 1 : -1);
  where->barrz[dir].barrstr=3;
  where->barrz[dir].opntype=HOLE;
  where->barrz[dir].opnclos=OPEN;
  if (makeroom(cood[0],cood[1],cood[2])==0) {
    where->barrz[dir].opntype=NONE;
    where->barrz[dir].opnclos=CLOSED;
    where->barrz[dir].barrstr=7;
  }
}


VOID EXPORT explrock(struct broom *where,SHORT dir)
{
  SHORT i,whereno=where->broomno,sum=0;

  explosion=1;
  prf("A rocket just exploded!\r");
  outroom(where);
  outexpl(where,12);  /* BAD */
  hurtarea(where,12); /* BAD */
  for (i=0; i < 6; i++) {
    if (i != dir && (where=qsrooms(34,whereno))->barrz[i].barrstr && where->adjrm[i]) {
      hurtarea(qsrooms(35,where->adjrm[i]),10);
    }
  }

  if (where->barrz[dir].barrstr) {
    clrmode=1; /* MODE SJN */
    expllist(where->broomno,sum,dir,hurtin);
    clrmode=0; /* MODE SJN */
  }
  if ((sum = comb_collateral(where,12)) != 0) {
    outexpl(where,sum);
    hurtarea(where,sum);
    for (i=0; i < 6; i++) {
      if (where->barrz[i].barrstr != 0) {
	expllist(where->broomno,sum,i,hurtin);
      }
    }
  }
  explosion=0;
}


VOID EXPORT minexpl(struct broom *where)
{
  SHORT which,sum,i;

  explosion = 1;

  if ((which=ico_name_fnditem(where->bitems,"mine")) >= 0) {
    rmritm(where,which);
    prfmsg(MINEXPL);
    outroom(where);
    outexpl(where,2);
    hurtroom(where,25);

    if ((sum = comb_collateral(where,25)) != 0) {
      outexpl(where,sum);
      hurtarea(where,sum);
      for (i=0; i < 6; i++) {
	if (where->barrz[i].barrstr != 0) {
	  expllist(where->broomno,sum,i,hurtin);
	}
      }
    }
  }
  explosion=0;
}


VOID EXPORT comb_explroom(struct broom *where,SHORT which,SHORT param)
{
  SHORT i,whereno=where->broomno,sum;//=0;
  struct pitem *item;

  item = pritems(where->bitems[which]);

  prfmsg(ITMBOOM,item->name);
  outroom(where);
  sum = item->PARAM + comb_collateral(where,item->PARAM);
  outexpl(where,sum);
  hurtarea(where,sum);
  clrmode=1; /* MODE SJN */
  for (i=0; i < 6; i++) {
    if (where->barrz[i].barrstr != 0) {
      expllist(whereno,sum,i,hurtin);
    }
  }
  clrmode=0; /* MODE SJN */
  if (sameas(item->name,"armed bomb")) {
    bomb(qsrooms(29,whereno),param);
  }
  where = qsrooms(30,whereno);
  rmritm(where,which);
}



VOID EXPORT comb_explplyr(struct player *who,SHORT which,SHORT param)
{
  SHORT i,whereno=who->room->broomno,sum;
  struct pitem *item = pritems(who->bitems[which]);


  prfmsg(JUSTBOOM,item->name);
  outprb(who->channel);
  prfmsg(OTHRBOOM,item->name,who->plyrid);
  outrest(who);
  sum = item->PARAM +  comb_collateral(who->room,item->PARAM);
  outexpl(who->room,sum);
  hurtarea(who->room,sum);
  clrmode=1;  /* MODE SJN */
  for (i=0; i < 6; i++) {
    if (who->room->barrz[i].barrstr != 0) {
      expllist(whereno,sum,i,hurtin);
    }
  }
  clrmode=0; /* MODE SJN */
  if (sameas(item->name,"armed bomb")) {     /* BAD */
    bomb(who->room,param);
  }
  rmpitm(who,which);
}


SHORT EXPORT comb_collateral(struct broom *where,SHORT intensity)
{
  SHORT i,sum=0;
  struct pitem *pt;

  if (intensity > 5) {
    for (i=0; i < MAXITM; i++) {
      if ((pt=&infitems[where->bitems[i]])->flags.explo) {
	sum += pt->PARAM;
	prfmsg(ITMBOOM,pt->name);
	outroom(where);
	rmritm(where,i);
      }
    }
  }
  return(sum);
}

VOID EXPORT endplxicmb(VOID)
{
}
