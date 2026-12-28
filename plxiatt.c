/***************************************************************************
 *   PLXIATT.C   V6.1.0                                  INFINITY COMPLEX *
 *   Attribute Routines                                                    *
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

SCHAR roll;
SHORT rd;


VOID EXPORT startplxiatt(VOID)
{
}

SHORT EXPORT dexchk(struct player *who,SHORT diff)
{
  if ((rand()&100) < who->dex + diff) {
    return(1);
  }
  else {
    return(0);
  }
}


SHORT EXPORT cmpatt(CHAR act,CHAR pas,SHORT diff)
{
  roll = rand()&100;
  rd = 50 + 5*(SHORT)act - 5*(SHORT)pas - diff - (SHORT)roll;
/*  prf("%d / %d -- %d\r ",roll,50 + 5*act - 5*pas - diff,rd);
  outprb(plyrpt->channel);*/
  if (rd > 0) {
    return(1);
  }
  if (roll < 5) {
    return(2);
  }
  else {
    return(0);
  }
}

VOID EXPORT endplxiatt(VOID)
{
}
