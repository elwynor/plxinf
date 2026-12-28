/***************************************************************************
 *   PLXIDEF.C   V6.1.0                                  INFINITY COMPLEX *
 *   Definitions                                                           *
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

SHORT pterms;

SHORT teamsize;

SHORT highroom;

SHORT baseroom;

SHORT commode;

SHORT slarea1,slarea2;

USHORT hurtin;

CHAR day,clrmode;

struct player miscplyr,*plyr;
struct player *player, *plyrpt;

CHAR *direct[] = {"north","south","east","west","ceiling","floor"};
CHAR *directi[] = {"north","south","east","west","up","down"};
CHAR opdir[] = {1,0,3,2,5,4};

CHAR *wherestr[] = {"On the floor are: \r",
		    "N"
		    };


CHAR *hardbarr[] = {"Eternalloy walls",
		    "Force fields"
		   };


struct rdesc *rmtype;


CHAR *poss[] = { "his",
		 "her",
		 "its"
	       };

CHAR *icconnect[] = { "None",
		    "%s",
		    "%s and %s",
		    "%s, %s, and %s",
		    "%s, %s, %s, and %s",
		    "%s, %s, %s, %s, and %s",
		    "%s, %s, %s, %s, %s, and %s"
		  };


CHAR *featstr[] = {
		  "Nothing",
		  "Computer terminal",
		  "Yellow-painted floor",
		  "Medical console",
		  "Reactor controls",
		  "Velvet painting of Elvis                         ",
		  "Bust of Beethoven                              ",
		  "Shelves",
		  "Ceiling fan",
		  "Security console",
		  "Large sign"
		 };

CHAR *rank[] = {
	       "Citizen",
	       "Lieutenant",
	       "Captain",
	       "Major",
	       "Colonel",
	       "General"
	       "Philosopher-King"
	       };

struct broom miscroom;

CHAR *nope = "There are problems with doing that.\r";

SHORT homeroom;

SHORT oldhomerm;

SHORT cachecood[3];

SHORT cacherm=0;

SHORT integlevel;


