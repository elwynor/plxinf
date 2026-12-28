/***************************************************************************
 *   PLXICMD.C   V6.1.0                                  INFINITY COMPLEX *
 *   Command Handler                                                       *
 *                                                                         *
 *   Copyright (C) 2026 Elwynor Technologies. All Rights Reserved.         *
 *   Originally by Steve Neal, Parallax Development Corp.                  *
 *                                                                         *
 *   Description:    Infinity Complex is a role-playing game modeled after *
 *                   Brave New World and Logans Run. It's set in a         *
 *                   futuristic complex run by MASTER CONTROL, a lunatic   *
 *                   computer. The object is to survive and prosper.       *
 *                                                                         *
 *                                             Steve Neal 8/8/88, rev 6/92 *    
 *                   WG3.2+                        - R. Hadsall 02/25/2021 *
 *                   MBBS10+                       - R. Hadsall 04/18/2023 *
 ***************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "plxiglb.h"

#define TABLESIZE (sizeof(keytab)/sizeof(struct key))


/*struct key {
  CHAR *comword;
  VOID (*routine)();
  CHAR mode;
};*/

VOID crebar(VOID),xroom(VOID);

struct key keytab[]={
  {"?",       helprou,   0},
  {"ability", ablerou,   NOFREE},
  {"accept",  accrou,    NOFREE},
  {"act",     armrou,    COMBAT},
  {"activate",armrou,    COMBAT},
  {"aim",     shootrou,  COMBAT+NOSTUN},
  {"announce",annourou,  TALK+NOFREE},
  {"arm",     armrou,    COMBAT},
  {"attack",  attrou,    COMBAT+NOSTUN},
  /*{"cb",      crebar,    0},*/
  {"clear",   clearteam, SYSOP},
  {"close",   clsrou,    0},
  {"d",       movrou,    0},
  {"deact",   disrou,    COMBAT},
  {"deactivate",disrou,  COMBAT},
  {"direct",  directrou, NOFREE},
  {"disable", ablerou,   NOFREE},
  {"disarm",  disrou,    COMBAT},
  {"disband", disbrou,   0},
  {"down",    movrou,    0},
  {"drop",    drprou,    NOFREE},
  {"e",       movrou,    0},
  {"east",    movrou,    0},
  {"eject",   ejerou,    0},
  {"examine", lokrou,    0},
  {"form",    formrou,   NOFREE},
  {"get",     getrou,    NOFREE},
  {"glue",    glurou,    NOFREE},
  {"go",      movrou,    0},
  {"grab",    getrou,    NOFREE},
  {"help",    helprou,   0},
  {"high",    highreq,   0},
  {"hit",     attrou,    COMBAT+NOSTUN},
  {"integrate", integrou,NOFREE},
  {"inv",     pinvrou,   0},
  {"inventory",pinvrou,  0},
  {"items",   itmrou,    0},
  {"kick",    kikrou,    COMBAT+NOSTUN},
  {"locate",  locaterou, NOFREE},
  {"long",    descrou,   0},
  {"look",    lokrou,    0},
  {"move",    movrou,    0},
  {"n",       movrou,    0},
  {"north",   movrou,    0},
  {"open",    opnrou,    0},
  {"paint",   paintrou,  NOFREE+TALK},
  {"punch",   kikrou,    COMBAT+NOSTUN},
  {"radar",   radarou,   NOFREE},
  {"radio",   radrou,    TALK},
  {"ready",   rdypitm,   0},
  {"recharge",rechargerou,NOFREE},
  {"recruit", recrou,    NOFREE},
  {"reject",  accrou,    NOFREE},
  {"repair",  reprou,    NOFREE},
  {"report",  rptrou,    NOFREE},
  {"req",     reqrou,    NOFREE},
  {"request", reqrou,    NOFREE},
  {"resign",  resrou,    0},
  {"restart", suirou,    0},
  {"rocket",  rocketrou, COMBAT+NOSTUN},
  {"roster",  rosrou,    0},
  {"s",       movrou,    0},
  {"say",     sayrou,    TALK},
  {"shoot",   shootrou,  COMBAT+NOSTUN},
  {"short",   descrou,   0},
  {"shout",   sayrou,    TALK+YELL},
  {"south",   movrou,    0},
  {"stat",    statrou,   0},
  {"suicide", suirou,    0},
  {"take",    getrou,    NOFREE},
  {"telerupt",telerou,   NOFREE},
  {"throw",   thwrou,    NOFREE},
  {"u",       movrou,    0},
  {"up",      movrou,    0},
  {"w",       movrou,    0},
  {"warn",    warnrou,   NOFREE},
  {"watch",   wtcrou,    NOFREE},
  {"west",    movrou,    0},
  {"whisper", whsrou,    TALK+WHISPER},
  {"who",     whorou,    0},
  /*{"xr",      xroom,     0},*/
  {"yell",    sayrou,    TALK+YELL},
  {"zap",     shootrou,  COMBAT+NOSTUN}
};

VOID EXPORT startplxicmd(VOID)
{
}


struct key * EXPORT binary(CHAR *key,struct key table[],SHORT length)
{
  SHORT cond;
  struct key *low=table;
  struct key *mid;
  struct key *high=&table[length-1];

  while (low <= high) {
    mid=low+icshort((high-low)/2);
    if ((cond=icshort(strcmp(key,mid->comword))) < 0) {
      if (mid==table) {
        return(NULL);
      }
      high=mid-1;
    }
    else if (cond > 0) {
      low=mid+1;
    }
    else {
      return(mid);
    }
  }
  return(NULL);
}


VOID EXPORT playinf(VOID)
{
  struct key *compt;
  VOID (*commierou)(VOID);
  
  if (margc == 0) {
    prfmsg(HELPTYPE);
    outprb(plyrpt->channel);
  }
  else if (plyrpt->hits <= 0) {
    prfmsg(DEADFOLK);
    outprb(plyrpt->channel);
  }
  else {
    iclower(margv[0]);
    if ((compt=binary(margv[0],keytab,TABLESIZE)) != NULL) {
      commode = compt->mode;
      if ((commode&NOSTUN) && plyrpt->sdelay) {
	      prfmsg(STUNNED);
	      outprb(plyrpt->channel);
	      commode = -1;
      }
      if (!plyrpt->flags.shtlist && (commode&(TALK+YELL)) && !hasmkey(TALKKEY)) {
	      prfmsg(CHEAPSKT);
	      outprb(plyrpt->channel);
	      commode=-1;
      }
      if (!plyrpt->flags.shtlist && (commode&NOFREE) && !hasmkey(PLAYKEY)) {
	      prfmsg(CHEAPSKT);
	      outprb(plyrpt->channel);
	      commode = -1;
      }
      if ((commode&SYSOP) && (plyrpt->flags.shtlist || !haskey(syskey))) {
	      commode = -1;
	      saynope(plyrpt->channel);
      }

      /*switch (commode) {

      case 7:
	if (plyrtarg(1) == 0) {
	  commode=-1;
	}
        break;
      case 8:
	if (plyrtarg(1) == 0) {
	  commode=-1;
	}
        break;
      case 10:
	if ((usrptr->flags&ISYSOP)==0) {
	  commode=-1;
	}
        break;
      }
      */
      /*
      if (plyrpt->sdelay && (commode == 7 || commode == 8)) {
	prfmsg(STUNNED);
	outprb(plyrpt->channel);
	commode = -1;
      }
      if (!plyrpt->flags.shtlist && commode > 3 && !hasmkey(TALKKEY)) {
	prfmsg(CHEAPSKT);
	outprb(plyrpt->channel);
	commode=-1;
      }
      */
      if (commode != -1) {
        //commierou=(*(compt->routine));
        commierou=compt->routine;
        commierou();
        //(*(compt->routine))();
      }
    }
    else {
      if (margc == 1) {
        gerundm(0);
	      if (!plyrpt->flags.shtlist && !hasmkey(TALKKEY)) {
          margv[0]="freeload";
        }
        prfmsg(MUCKER,plyrpt->plyrid,margv[0]);
        outrest(plyrpt);
        prfmsg(MUCKING,margv[0]);
        outprb(plyrpt->channel);
      }
      else {
        unparse(0);
        prfmsg(HUH,margv[0]);
        outprb(plyrpt->channel);
      }
    }
  }
}


SHORT EXPORT isvowel(CHAR c)
{
  if (c == 'e' || c == 'a' || c == 'o' || c == 'i' || c == 'u') return(1);
  else return(0);
}


VOID EXPORT gerundm(SHORT word)
{
  CHAR *l1=margn[word]-3;
  CHAR *l2=margn[word]-2;
  CHAR *l3=margn[word]-1;

  if (*l3 == 'e' && *l2 != 'e') {
    *l3 = '\0';
  }
  else if ((*l2 != 'e' || *l3 != 'r') && isvowel(*l2)) {
    if (!isvowel(*l1) && !isvowel(*l3)) {
      if (*l3 != 'y' && *l3 != 'w') {
	      *(l3+1) = *l3;
	      *(l3+2) = '\0';
      }
    }
  }
}


SHORT EXPORT plyrtarg(SHORT word)
{
  plyrpt->shots++;

  bagprep();

  if (plyrpt->flags.protect) {
    prfmsg(NOFAIR);
    outprb(plyrpt->channel);
    return(0);
  }

  if (margc==1) {
    plyr = plyrpt->watch;
  }
  else {
    unparse(word);
    plyr = findname(margv[word]);
  }

  if (plyr == NULL) {
    if (margc==1) {
      prfmsg(NOWATCH);
      outprb(plyrpt->channel);
    }
    else {
      prfmsg(NOTAROUN,capital(margv[word]));
      outprb(plyrpt->channel);
    }
    return(0);
  }
  else if (plyr->flags.protect) {
    prfmsg(NOTNICE);
    outprb(plyrpt->channel);
    return(0);
  }
  else if (plyrpt->plyrnum
    && plyr->flags.shtlist==0
    && plyr->seclevel==0
    && plyrpt->seclevel) {
    prfmsg(PICKONBG);
    outprb(plyrpt->channel);
    return(0);
  }
  else if (plyrpt->plyrnum
    && plyr->flags.shtlist==0
    && plyrpt->seclevel==0
    && plyr->seclevel) {
    prfmsg(PICKONLT);
    outprb(plyrpt->channel);
    return(0);
  }
  else if (isnear(plyr)==0 && commode==7) {
    prfmsg(NEARBY,plyr->plyrid);
    outprb(plyrpt->channel);
    return(0);
  }
  else if (plyrsee(plyrpt,plyr->room)==0 || seeable(plyrpt->room)==0 || seeable(plyr->room)==0) {
    prfmsg(NOSEEHIM,plyr->plyrid);
    outprb(plyrpt->channel);
    return(0);
  }
  else {
    return(1);
  }
}


struct player * EXPORT inf_plyrtarg(struct player *who,CHAR *targ)
{
  SHORT i,count=0;
  struct player *pt=NULL;

  if (!seeable(who->room)) {
    return(NULL);
  }

  for (i=0; i < pterms; i++) {
    if (player[i].flags.para && plyrsee(who,player[i].room)
     && sameto(targ,player[i].plyrid) && seeable(player[i].room)) {
      pt = &player[i];
      count++;
      if (sameas(targ,player[i].plyrid)) {
	      /*who->shots++;*/
	      return(&player[i]);
      }
    }
  }
  if (count==0) {
    return(NULL);
  }
  else if (count==1) {
    /*who->shots++;*/
    return(pt);
  }
  else {
    for (i=0; i < pterms; i++) {
      if (sameto(targ,player[i].plyrid) && plyrsee(who,player[i].room)
       && who != &player[i] && seeable(player[i].room)) {
	      /*who->shots++;*/
	      return(&player[i]);
      }
    }
  }
  return(NULL);
}



CHAR * EXPORT article(CHAR *word)
{
  static CHAR artstg[40];

  if (isvowel(word[0])) stlcpy(artstg,"an ",sizeof(artstg));
  else stlcpy(artstg,"a ",sizeof(artstg));
  stlcat(artstg,word,sizeof(artstg));
  return(artstg);
}


CHAR * EXPORT capital(CHAR *word)
{
  static CHAR capstg[40];

  stlcpy(capstg,word,sizeof(capstg));
  capstg[0] = icchar(toupper(capstg[0]));
  return(capstg);
}


VOID EXPORT suirou(VOID)
{
  plyrpt->hits=0;
  prfmsg(CRULWRLD);
  outprb(plyrpt->channel);
}


VOID EXPORT endplxicmd(VOID)
{
}
