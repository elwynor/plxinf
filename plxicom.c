/***************************************************************************
 *   PLXICOM.C   V6.1.0                                  INFINITY COMPLEX *
 *   Communist Control                                                     *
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

extern DFAFILE *rmfile;

VOID EXPORT startplxicom(VOID) {}


VOID EXPORT comroom(VOID)
{
  SHORT i,n,e,u;
  struct broom *basept;

  do {
    baseroom=rand()%highroom+1;
  } while ((basept=qsrooms(6,baseroom))->barrz[5].barrstr==0 || basept->descript || baseroom==1);

  for (i=0; i < MAXITM && basept->features[i] && basept->features[i] != SIGN; i++);
  if (i < MAXITM) {
    /*signmake(baseroom,0,getmsg(HEADQUAR));*/
    basept->features[i]=SIGN;
  }
  n=basept->ncood;
  e=basept->ecood;
  u=basept->ucood;

  if (u < 0) {
    for (i=u; i < 0; i++) {
      if ((basept=qscoods(n,e,i)) != NULL) {
	      basept->roomstat |= LADDER;
      }
    }
  }
  else if (u > 0) {
    for (i=u; i >= 0; i--) {
      if ((basept=qscoods(n,e,i)) != NULL) {
	      basept->roomstat |= LADDER;
      }
    }
  }
}


struct broom * EXPORT putpart(VOID)
{
  struct broom goom,*where;
  SHORT i;

  dfaSetBlk(rmfile);

  i=rand()%highroom+1;
  dfaAcqEQ(&goom,&i,0);
  if (goom.descript || goom.barrz[5].barrstr==0 || goom.broomno==1) {
    return(plyrpt->room);
  }
  where=qsrooms(7,goom.broomno);
  for (i=0; i < MAXITM && where->bitems[i] !=0; i++);
  if (i != MAXITM) {
    where->bitems[i]=21;
    return(where);
  }
  else {
    return(plyrpt->room);
  }
}

VOID EXPORT endplxicom(VOID) {}
