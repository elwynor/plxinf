/***************************************************************************
 *   PLXIOUT.C   V6.1.0                                  INFINITY COMPLEX *
 *   Output Routines                                                       *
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

static struct player *plp;

VOID EXPORT startplxiout(VOID)
{
}


VOID EXPORT outnoise(SHORT dir)
{
  prf("You hear noises from the %s!\r",direct[opdir[dir]]);
  outdir(dir);
}


VOID EXPORT outdir(SHORT dir)
{
  struct broom *junk;

  if (plyrpt->room->adjrm[dir] && (junk=findroom(plyrpt->room->adjrm[dir])) != NULL) {
    outroom(junk);
  }
  else {
    /*clrprf();*/
    prfptr = prfbuf;
  }
}


VOID EXPORT outrest(struct player *who)
{
  for (plp=who->room->roomhdr; plp != NULL; plp=plp->plink) {
    if (plp != who) {
      outprb(plp->channel);
    }
  }
  /*clrprf();*/
  prfptr = prfbuf;
}


VOID EXPORT outbut2(struct player *who)
{
  for (plp=plyrpt->room->roomhdr; plp != NULL; plp=plp->plink) {
    if (plp != who && plp != plyrpt) {
      outprb(plp->channel);
    }
  }
  /*clrprf();*/
  prfptr = prfbuf;
}


VOID EXPORT outnear(VOID)
{
  SHORT i;

  for (i=0; i<6; i++) {
    if ( (plyrpt->room->adjrm[i] != 0) && (findroom(plyrpt->room->adjrm[i]) != NULL) ) {
      outdir(i);
    }
  }
  /*clrprf();*/
  prfptr = prfbuf;
}


VOID EXPORT outdist(SHORT min,SHORT max,CHAR *text)
{
  SHORT i;
  USHORT dist;
  CHAR *way;

  for (i=0; i < pterms; i++) {
    if (player[i].flags.para) {
      dist = distanci(plyrpt->room,player[i].room);
      way = directioi(player[i].room,plyrpt->room);
      if (dist >= min && dist <= max) {
        prf("***\r%s%s%s!\r"
          ,text,way[0] == 'a' || way[0] == 'b' ? " " : " the ",way);
        outprb(player[i].channel);
      }
    }
  }
}


VOID EXPORT clrprfd(VOID)
{
  SHORT i;

  for (i=0; i < pterms; i++) {
    player[i].flags.prflag=0;
  }
}


VOID EXPORT outsee(struct broom *where)
{
  SHORT i;
  struct player *curr;

  for (i=0; i < pterms; i++) {
    curr = &player[i];
    if (curr->flags.para && plyrsee(curr,where) && curr->flags.prflag==0 ) {
      outprb(curr->channel);
      curr->flags.prflag=1;
    }
  }
}


VOID EXPORT outsbut2(struct broom *where,struct player *who)
{
  SHORT i;
  struct player *curr;

  for (i=0; i < pterms; i++) {
    curr = &player[i];
    if (curr->flags.para && plyrsee(curr,where) && curr != plyrpt && curr != who ) {
      outprb(curr->channel);
      curr->flags.prflag=1;
    }
  }
  /*clrprf();*/
  prfptr = prfbuf;
}


VOID EXPORT outarea(SHORT area)
{
  SHORT i,j;

  for (i=0; i < pterms; i++) {
    if (player[i].flags.para && player[i].flags.prflag == 0) {
      for (j=0; j < NAREA && player[i].room->area[j] != area; j++);
      if (j < NAREA) {
        outprb(player[i].channel);
        player[i].flags.prflag = 1;
      }
    }
  }
  /*clrprf();*/
  prfptr = prfbuf;
}


VOID EXPORT outall(VOID)
{
  SHORT i;

  for (i=0 ; i < pterms ; i++) {
    if (player[i].flags.para) {
      outprb(player[i].channel);
    }
  }
  /*clrprf();*/
  prfptr = prfbuf;
}


VOID EXPORT outroom(struct broom *where)
{
  struct player *who;

  for (who=where->roomhdr ; who != NULL ; who=who->plink) {
    if (who->flags.para) {
      outprb(who->channel);
    }
  }
  /*clrprf();*/
  prfptr = prfbuf;
}


VOID EXPORT outteam(SHORT teamno)
{
  SHORT i;

  for (i=0; i < pterms; i++) {
    if (player[i].flags.para && player[i].team==teamno) {
      outprb(player[i].channel);
    }
  }
  /*clrprf();*/
  prfptr = prfbuf;
}


VOID EXPORT endplxiout(VOID)
{
}
