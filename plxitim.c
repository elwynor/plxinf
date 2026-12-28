/***************************************************************************    
 *   ELWITIMC.C   V6.1.0                                  INFINITY COMPLEX *    
 *   RTKick Routines                                                       *    
 *                                                                         *    
 *   Copyright (C) 2026 Elwynor Technologies. All Rights Reserved.         *    
 *   Originally by Steve Neal, Parallax Development Corp.                  *
 *                                                                         *    
 *   Description:    Infinity Complex is a role-playing game modeled after *    
 *                   Brave New World and Logans Run. It's set in a         *    
 *                   futuristic complex run by MASTER CONTROL, a lunatic   *    
 *                   computer. The object is to survive and prosper.       *    
 *                                                                         *    
 *                                           Steve Neal 8/8/88 and 7/13/92 *    
 *                   WG3.2+                        - R. Hadsall 02/25/2021 *    
 *                   MBBS10+                       - R. Hadsall 04/18/2023 *
 ***************************************************************************/


#include "gcomm.h"
#include "majorbbs.h"
#include "plxiglb.h"

extern HMCVFILE inftxt;


struct action *actlist;
SHORT actcount=0;

struct event *event=NULL;
SHORT topevent = 0;

SHORT mincount = 0;
static SHORT fivecount = 0;

static SHORT nobody;

struct ex *exlist;
SHORT excount=0;


static SHORT singers, song=CMSNG1;

SHORT singing=0;/* BUG SJN */

SHORT explosion=0;

VOID EXPORT startplxitim(VOID)
{
}


SHORT EXPORT initime(VOID)
{
  rtkick(10,timehand);
  rtkick(2,time_event_service);
  return(1);
}



VOID EXPORT timehand(VOID)
{
  SHORT i,itno,type,*pitno,j,k,livcount=0,courcount=0;
  SHORT *pstat;
  struct broom *where;

  setmbk(inftxt);

  if (singing) {
    singers=icshort(numopt(song,0,32767));
    if (singers==0) {
      singing=0;
      song++;
      if (song==CMSNGEND) {
	      song=CMSNG1;
      }
    }
  }

  for  (i=0; i < pterms; i++) {
    usrnum = i;
    plyrpt = &player[i];
    if (plyrpt->flags.para) {

      if (plyrpt->flags.shtlist) {
	      movespinq();
      }

      if (plyrpt->hits <= 0) {
	      if (plyrpt->flags.shtlist) {
	        plyrpt->hits=1;
	        stlcpy(input,getmsg(ALAS+rand()%5),INPSIZ);
	        dospinq();
	        for (j=0; j < MAXITM; j++) {
	          icfmt(input,INPSIZ,"drop %d",j);
	          dospinq();
	        }
	        plyrpt->hits=0;
	      }
	      prfmsg(DEAD);
	      outprb(plyrpt->channel);
	      xitroom(plyrpt,getmsg(CRUMBLE));
	      if (plyrpt->flags.shtlist==0) {
                SHORT p;
	        for (p=0; p < MAXITM; p++) {
	          if (pritems(plyrpt->bitems[p])->mode < 0) {
	          /*if (plyrpt->bitems[p] && queract(plyrpt->bitems[p]) != -999) {*/
	            /*delevent(plyrpt->bitems[p]);*/
	            time_event_del(plyrpt->itmstat[p]);
                  }
                }
	        for (p=0; p < pterms; p++) {
	          if (player[p].flags.para && player[p].watch==plyrpt) {
	            player[p].watch=NULL;
	          }
	        }
	        plyrpt->flags.para=0;
	        initplyr(icshort(usrnum));
	        plyrpt->flags.para=1;
	        entroom(plyrpt,qsrooms(36,1),getmsg(EMERGED));
	        if (plyrpt->something > 100) {
	          for (p=plyrpt->something; p > 99; p--) {
	            reinforce(plyrpt);
	          }
	          for (p=0; p < pterms; p++) {
	            if (player[p].flags.commie && player[p].watch==plyrpt) {
	      	      player[p].flags2.bloodlust=1;
	            }
	          }
	        }
        }
	else {
	  unsht(plyrpt);
	  subchar(plyrpt);
	  addchar(plyrpt);
	}
	continue;
      }
      if (plyrpt->sdelay) {
	plyrpt->sdelay -= plyrpt->con;
	if (plyrpt->sdelay < 0) {
	  plyrpt->sdelay = 0;
	}
      }
      if (plyrpt->shots > 11) {
	itmfail(plyrpt,0);
      }
      plyrpt->shots = 0;

      if ((plyrpt->room->area[0] && (plyrpt->room->area[0]==slarea1 || plyrpt->room->area[0]==slarea2))
      ||  (plyrpt->room->area[1] && (plyrpt->room->area[1]==slarea1 || plyrpt->room->area[1]==slarea2))) {
	if (plyrpt->flags.sleep==3) {
	  prfmsg(NOLOITER);
	  outprb(plyrpt->channel);
	  teleport(plyrpt);
	  plyrpt->flags.sleep=0;
	}
	else {
	  plyrpt->flags.sleep++;
	}
      }
      else {
	if (plyrpt->flags.sleep) {
	  plyrpt->flags.sleep--;
	}
      }
      if (plyrpt->flags.commie && plyrpt->missno) {
	courcount++;
      }
      else if (plyrpt->flags.shtlist==0) {
	livcount++;
      }
      if (plyrpt->flags.protect) {
	if (--plyrpt->safetime == 0) {
	  plyrpt->flags.protect = 0;
	}
      }

      if (mincount==6) {
	plyrpt->ability.annready=0;
	plyrpt->hits += (plyrpt->hits == plyrpt->hmax) ? 0 : 1;
      }
      if (plyrpt->warnno) {
	for (k=0; k < pterms; k++) {
	  if (player[k].flags.para
	      && player[k].plyrnum==plyrpt->warnno
	      && (j=distanci(plyrpt->room,player[k].room)) <= plyrpt->warndist) {
	    prfmsg(WARNING,player[k].plyrid,j);
	    outprb(plyrpt->channel);
	    break;
	  }
	}
      }
    }
    if (singing && plyrpt->flags.shtlist && plyrpt->room->broomno==baseroom) {
      singers--;
    }
  }
  if (singing && singers <= 0) {
    singers=icshort(numopt(song++,0,32767));
    for (i=0; i < pterms; i++) {
      if (player[i].flags.shtlist && player[i].room->broomno==baseroom) {
	plyrpt=&player[i];
	usrnum=i;
	stlcpy(input,getmsg(song++),INPSIZ);
	dospinq();
	if (--singers==0) {
	  break;
	}
      }
    }
    if (singers) {
      song += singers;
    }
  }

  if (++mincount==7) {
    mincount=0;
    if (++fivecount==5) {
      annocache();
      singing=1;
      fivecount=0;
    }
  }
  if (livcount > courcount) {
    for (j=0; j < pterms; j++) {
      if (player[j].flags.para && player[j].flags.shtlist && player[j].flags.commie) {
	if (player[j].state==-1 || player[j].state==0) {
	  player[j].state=7;
	  break;
	}
      }
    }
  }
  if (nobody) {
    if (nliniu()) {
      nobody=0;
      for (j=0; j < pterms; j++) {
	if (player[j].state==0) {
	  player[j].state=-1;
	}
      }
    }
  }

  if (nobody==0 && nliniu()==0) {
    nobody=1;
    for (j=0; j < pterms; j++) {
      if (player[j].flags.para && player[j].flags.shtlist && player[j].state==-1) {
	player[j].state=0;
      }
    }
  }

  for (i=0; i < actcount; i++) {

    if (actlist[i].type != 0) {
      type = actlist[i].type;
      if (actlist[i].whowhere < 1) {
        usrnum = -actlist[i].whowhere;
	plyrpt = &player[usrnum];
        where = NULL;
      }
      else {
	where = qsrooms(37,actlist[i].whowhere);
	plyrpt = NULL;
      }

      switch (pritems(type)->mode) {

      case 0:
        break;
      case -2:
        prf("***\rSpark!\r");
        if (where != NULL) { 
          outroom(where);
	  if (--where->itmstat[fnditem(where->bitems,type)] == 0) {
	    hurtin=pritems(type)->plyrnum;
	    explroom(where,type);
	  }
        } 
        else {
            if (plyrpt) {
                outroom(plyrpt->room);
                if (--plyrpt->itmstat[fnditem(plyrpt->bitems, type)] == 0) explplyr(plyrpt, type);
            }
        }
        break;

      case -3:
	break;

      case -5:
	    if (where != NULL) {
          pitno = &where->bitems[itno = fnditem(where->bitems,type)];
          pstat = &where->itmstat[itno];
        }
        else {
            if (plyrpt) {
                pitno = &plyrpt->bitems[itno = fnditem(plyrpt->bitems, type)];
                pstat = &plyrpt->itmstat[itno];
            }
            else break; // added the if (plyrpt) to avoid a null - this break goes here but may lead to unintended consequences since the activity won't actually happen
        }

        *pstat -= 1;
        if (*pstat <= 0) {
          delevent(*pitno);
          *pitno = 12;
          if (where != NULL) {
	        prfmsg(ROOMSPUT,wherestr[where->region]);
            outroom(where);
	      } else {
	        prfmsg(WHOSPUT,plyrpt->plyrid);
	        outrest(plyrpt);
	        prfmsg(YOURSPUT);
	        outprb(plyrpt->channel);
	        if (chekfall(plyrpt)) {
	           fallplyr(plyrpt);
	        }
	      }
        }
        break;

      case -8:
	if (where != NULL) {
          itno = fnditem(where->bitems,type);
	  if (where->itmstat[itno] == pritems(type)->PARAM) {
            SHORT j2,k2=0;
            clrprfd();
            for (j2=0; j2 < NAREA; j2++) {
              if (where->area[j2]) {
                k2++;
                if (querarea(where->area[j2],SMOKE)==0) {
		  prfmsg(AREASMOK);
                  outarea(where->area[j2]);
                }
                addarea(where->area[j2],SMOKE);
                reseteff(where->area[j2]);
              }
            }
            if (k2==0 && (where->roomstat & SMOKFLG) == 0) {
	      prfmsg(HERESMOK);
              outroom(where);
              where->roomstat |= SMOKFLG;
            }
            where->itmstat[itno]--;
          }
          else if (where->itmstat[itno] == 0) {
            SHORT j2,k2=0;
            clrprfd();
            for (j2=0; j2 < NAREA; j2++) {
              if (where->area[j2]) {
                k2++;
                delarea(where->area[j2],SMOKE);
                if (querarea(where->area[j2],SMOKE)==0) {
                  reseteff(where->area[j2]);
		  prfmsg(THINSMOK);
                  outarea(where->area[j2]);
                }
              }
            }
            rmritm(where,itno);
            if (k2==0) {
              for (j2=0; j2 < MAXITM && pritems(where->bitems[j2])->mode != -8; j2++);
              if (j2==MAXITM) {
		prfmsg(THINSMOK);
                outroom(where);
		where->roomstat &= ~SMOKFLG;
	      }
            }
            delevent(type);
          }
          else where->itmstat[itno]--;
        }
        break;
      }
    }
  }
  rtkick(10,timehand);
}


SHORT EXPORT addact(SHORT type,SHORT whowhere)
{
  SHORT i;

  for (i=0; (i < actcount) && (actlist[i].type != 0); i++);
  if (i == MAXACT) {
    return(0);
  }
  actlist[i].type = type;
  actlist[i].whowhere = whowhere;
  if (i == actcount) {
    actcount++;
  }
  return(1);
}


SHORT EXPORT revact(SHORT type,SHORT whowhere)
{
  SHORT i;

  for (i=0; (i < actcount) && (actlist[i].type != type); i++);
  if (i == actcount) {
    return(0);
  }
  else {
    actlist[i].whowhere = whowhere;
    return(1);
  }
}


SHORT EXPORT delact(SHORT type)
{
  SHORT i;

  for (i=0; i < actcount && actlist[i].type != type; i++);
  if (i == actcount) {
    return(0);
  }
  else {
    actlist[i].type = 0;
    return(1);
  }
}

SHORT EXPORT queract(SHORT type)
{
  SHORT i;

  for (i=0; (i < actcount) && (actlist[i].type != type); i++);
  if (i == actcount) {
    return(-999);
  }
  else {
    return(actlist[i].whowhere);
  }
}


SHORT EXPORT delevent(SHORT what)
{
  delact(what);
  delitm(what);
  return(1);
}


SHORT EXPORT actdown(VOID)
{
  SHORT i,itno;
  struct broom *junk;

  for (i=0; i < actcount; i++) {
    if (actlist[i].type && actlist[i].whowhere > 0) {
      junk=qsrooms(38,actlist[i].whowhere);
      if ((itno = fnditem(junk->bitems,actlist[i].type)) != -1) {
	      junk->bitems[itno] = 0;
      }
    }
  }
  return(1);
}


SHORT EXPORT expllist(SHORT roomno, SHORT strength, SHORT dir, USHORT plyrnum)
{
  SHORT i;

  for (i=0; i < excount; i++) {
    if (exlist[i].roomno == roomno
     && exlist[i].dir == dir
     && exlist[i].plyrnum == plyrnum) {
      exlist[i].strength += strength;
      return(1);
    }
  }
  if (excount < EXPLSIZE) {

    exlist[excount].roomno = roomno;
    exlist[excount].dir = dir;
    exlist[excount].strength = strength;
    exlist[excount++].plyrnum = plyrnum;
  }
  return(1);
}


SHORT EXPORT exserve(VOID)
{
  explosion=1;
  if (excount > 0) {
    hurtin=exlist[0].plyrnum;
    explo(qsrooms(56,exlist[0].roomno),exlist[0].strength,exlist[0].dir);
    movmem(&exlist[1],exlist,(--excount)*sizeof(struct ex));
  }
  explosion=0;
  return(1);
}


SHORT EXPORT time_event_add(SHORT owner,SHORT type,SHORT who,SHORT where,SHORT plyrnum,SHORT param,SHORT delay)
{
  SHORT i;
  struct event *tmp;

  for (i=0; i < topevent; i++) {
    if (!event[i].type) {
      event[i].owner = owner;
      event[i].type = type;
      event[i].who = who;
      event[i].where = where;
      event[i].plyrnum = plyrnum;
      event[i].param = param;
      event[i].delay = delay;
      return(i);
    }
  }
  tmp = event;
  event = (struct event *)alcmem(sizeof(struct event)*(topevent+10));
  setmem(event,sizeof(struct event)*(topevent+10),0);
  if (tmp != NULL) {
    movmem(tmp,event,sizeof(struct event)*topevent);
    free(tmp);
  }
  event[topevent].owner = owner;
  event[topevent].type = type;
  event[topevent].who = who;
  event[topevent].where = where;
  event[topevent].plyrnum = plyrnum;
  event[topevent].param = param;
  event[topevent].delay = delay;
  topevent += 10;
  return(topevent-10);
}


SHORT EXPORT time_event_change(SHORT eventno,SHORT owner,SHORT type,SHORT who,SHORT where,SHORT plyrnum,SHORT param,SHORT delay)
{
  if (eventno >= 0 && eventno < topevent && event[eventno].type) {
    event[eventno].owner = owner;
    event[eventno].type = type;
    event[eventno].who = who;
    event[eventno].where = where;
    event[eventno].plyrnum = plyrnum;
    event[eventno].param = param;
    event[eventno].delay = delay;
    return(1);
  }
  return(0);
}


SHORT EXPORT time_event_who(SHORT eventno,SHORT who,SHORT where)
{
  if (eventno >= 0 && eventno < topevent && event[eventno].type) {
    event[eventno].who = who;
    event[eventno].where = where;
    return(1);
  }
  return(0);
}


SHORT EXPORT time_event_del(SHORT eventno)
{
  SHORT param;

  if (eventno >= 0 && eventno < topevent) {
    param = event[eventno].param;
    setmem(&event[eventno],sizeof(struct event),0);
    return(param);
  }
  return(0);
}


VOID EXPORT time_event_service(VOID)
{
  SHORT i;
  struct event ev;

  setmbk(inftxt);

  for (i=0; i < topevent; i++) {
    if (event[i].type) {
        event[i].delay = event[i].delay - 2; // added
        if (event[i].delay <= 0) {     // if ((event[i].delay-=2) <= 0) {
	movmem(&event[i],&ev,sizeof(struct event));
	setmem(&event[i],sizeof(struct event),0);
	if (ev.owner) {
	  inf_eventhandler(ev.owner,&ev,i);
	}
	else {
	  time_eventhandler(&ev,i);
	}
      }
    }
  }
  if (excount) {
    for (i=0; i < nterms; i++) {
      if (player[i].flags.para && player[i].flags.shtlist==0) {
	btuinj(i,CYCLE+5);
      }
    }
  }
  rtkick(2,time_event_service);
}


SHORT EXPORT time_eventhandler(struct event *ev,SHORT eventno)
{
  struct broom *where = NULL;
  SHORT i=MAXITM,*statpt=NULL,*itmpt=NULL;

  plyrpt = NULL;

  switch (ev->type) {

  case SPARK_EVENT:
  case BOOM_EVENT:
    if (ev->where) {
      if ((where=qsrooms(0,ev->where)) == NULL) {
      	return(0);
      }
      for (i=0; i < MAXITM; i++) {
	      if (infitems[where->bitems[i]].mode < 0 && where->itmstat[i] == eventno) {
	        statpt = &where->itmstat[i];
	        break;
	      }
      }
    }
    else {
      if (ev->who < pterms && ev->who >= 0 && player[ev->who].flags.para) {
	      plyrpt = &player[ev->who];
	      usrnum = (SHORT)(plyrpt-player);
	      where = player[ev->who].room;
	      for (i=0; i < MAXITM; i++) {
	        if (infitems[plyrpt->bitems[i]].mode < 0 && plyrpt->itmstat[i] == eventno) {
	          statpt = &plyrpt->itmstat[i];
	          break;
	        }
	      }
      }
    }
    if (i==MAXITM) {
      return(0);
    }
    if (ev->type == SPARK_EVENT) {
      prf("***\rSpark!\r");
      outroom(where);
      *statpt = time_event_add(0,BOOM_EVENT,ev->who,ev->where,ev->plyrnum,ev->param,10);
    }
    else if (ev->type == BOOM_EVENT) {
      hurtin=ev->plyrnum;
      explosion = 1;
      if (ev->where) {
	comb_explroom(where,i,ev->param);
      }
      else if (plyrpt) {
	comb_explplyr(plyrpt,i,ev->param);
      }
      explosion = 0;
    }
    break;

  case SMOKE_EVENT:
    rco_clearsmoke();
    break;

  case JET_EVENT:
    if (ev->where) {
      if ((where = qsrooms(0,ev->where)) == NULL) {
	return(0);
      }
      for (i=0; i < MAXITM; i++) {
	if (infitems[where->bitems[i]].mode < 0 && where->itmstat[i] == eventno) {
	  statpt = &where->itmstat[i];
	  itmpt = &where->bitems[i];
	  break;
	}
      }
    }
    else {
      if (ev->who >= pterms || ev->who < 0 || !player[ev->who].flags.para) {
	return(0);
      }
      plyrpt = &player[ev->who];
      usrnum = (SHORT)(plyrpt-player);
      where = player[ev->who].room;
      for (i=0; i < MAXITM; i++) {
	if (infitems[plyrpt->bitems[i]].mode < 0 && plyrpt->itmstat[i] == eventno) {
	  statpt = &plyrpt->itmstat[i];
	  itmpt = &plyrpt->bitems[i];
	  break;
	}
      }
    }
    if (i==MAXITM) {
      return(0);
    }
    if (--ev->param == 0) {
      *itmpt = ico_fnditem("jetpack");
      *statpt = 0;
      if (ev->where) {
	prfmsg(ROOMSPUT,"on the floor"); /* BAD SJN */
	outroom(where);
      }
      else {
	prfmsg(WHOSPUT,plyrpt->plyrid);
	outrest(plyrpt);
	prfmsg(YOURSPUT);
	outprb(plyrpt->channel);
	if (chekfall(plyrpt)) {
	  fallplyr(plyrpt);
	}
      }
    }
    else {
      *statpt = time_event_add(0,JET_EVENT,ev->who,ev->where,ev->plyrnum,ev->param,10);
    }
    break;

  default:
    break;
  }
  return(1);
}


VOID EXPORT time_addsmoke(SHORT where,SHORT dur)
{
  SHORT i,area1,area2,ccount=0;
  struct broom *ww;

  ww = qsrooms(0,where);
  if (ww == NULL) {
    return;
  }
  if ((area1 = ww->area[0]) == 0) {
    ccount |= 2;
  }
  if ((area2 = ww->area[1]) == 0) {
    ccount |= 4;
  }

  for (i=0; i < topevent; i++) {
    if (event[i].type == SMOKE_EVENT) {
      if (event[i].where == where) {
	event[i].delay += dur;
	ccount |= 1;
      }
      else if (!event[i].where && area1 && area1 == event[i].who) {
	event[i].delay += dur;
	ccount |= 2;
      }
      else if (!event[i].where && area2 && area2 == event[i].who) {
	event[i].delay += dur;
	ccount |= 4;
      }
    }
    if (ccount==7) {
      break;
    }
  }
  if (ccount < 7) {
    if (!(ccount&1)) {
      time_event_add(0,SMOKE_EVENT,0,where,0,0,dur);
    }
    if (!(ccount&2)) {
      time_event_add(0,SMOKE_EVENT,area1,0,0,0,dur);
    }
    if (!(ccount&4)) {
      time_event_add(0,SMOKE_EVENT,area2,0,0,0,dur);
    }
  }
  rco_addsmoke(ww);
}


SHORT EXPORT is_smoke(struct broom *where)
{
  SHORT i;

  for (i=0; i < topevent; i++) {
    if (event[i].type == SMOKE_EVENT) {
      if (event[i].where == where->broomno) {
	return(1);
      }
      if (!event[i].where && (event[i].who == where->area[0] || event[i].who == where->area[1])) {
	return(1);
      }
    }
  }
  return(0);
}


struct event * EXPORT time_event_ask(SHORT eventno)
{
  if (eventno >= 0 && eventno < topevent && event[eventno].type) {
    return(&event[eventno]);
  }
  return(NULL);
}


VOID EXPORT endplxitim(VOID)
{
}
