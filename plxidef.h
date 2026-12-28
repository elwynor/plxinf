/***************************************************************************
 *   PLXIDEF.H   V6.1.0                                  INFINITY COMPLEX *
 *   Definitions Header                                                    *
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

extern struct player *player,*plyrpt,*plyr,miscplyr;
extern CHAR day,clrmode;
extern SHORT pterms,commode,highroom,baseroom,teamsize,integlevel;
extern SHORT slarea1,slarea2;
extern USHORT hurtin;
extern CHAR opdir[];
extern CHAR *featstr[],
	    *poss[],
	    *wherestr[],
	    *hardbarr[],
	    *direct[],
	    *directi[],
	    *icconnect[],
	    *gizname[],
	    *rank[];

extern struct broom miscroom;

extern CHAR *nope;

extern SHORT homeroom,oldhomerm;

extern struct rdesc *rmtype;

extern SHORT cachecood[3],cacherm;

extern SHORT sprotoitem,nprotoitem;

extern struct pitem *infitems;

#define NAMEBUFSIZ (INPSIZ+35)
extern CHAR EXPORT namebuf[];

extern SHORT explosion;
