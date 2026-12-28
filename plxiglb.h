/***************************************************************************
 *   PLXINF.C   V6.1.0                                     INFINITY COMPLEX *
 *   Main Header File                                                      *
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

#include "plxidef.h"
#include "plxinf.h"
#ifdef __MSDOS__
#define free galfree
#endif
#ifdef __BORLANDC__
typedef unsigned BITF;
#else
typedef USHORT BITF;
#endif

/* While a player is off line the saved record keeps his room NUMBER in the */
/* room pointer field (see prepex and prepent in PLXINF.C).               */
#define ROOM2PTR(n) ((struct broom *)(ULONG)(USHORT)(n))
#define PTR2ROOM(p) ((SHORT)(ULONG)(p))

#include <share.h>
#ifdef __BUILDV10MODULE
#define ICSHARE _SH_DENYNO
#else
#define ICSHARE SH_DENYNONE
#endif

#define MAXITM  6             /* maximum number of items per room  */

#define PLYRIDSIZ  30         /* size of player's name */

#define ROOMAR (pterms+3)     /* Size of room array */

#define PROTOITM 25           /* Number of 'prototype items' to be read from
                                 .msg file at initialization */
#define ITMSLOTS 100           /* Total number of slots in item table */

#define NAREA 2               /* Number of 'areas' per room; DON'T CHANGE! */

#define EXCHAR 20              /* Number of extra slots allocated in player
                                 array for zombies */
#define BOREDESC 10           /* Number of descriptions for boring rooms in
                                 .msg file */
#define SLEEPRM 51            /* Room number of sleep room */

#define MAXACT 50             /* Number of slots in action table */

#define EXPLSIZE 100          /* Number of slots in explosions table */

#define PARTROOM warnno
#define MCOUNT score
#define DESTDIST missno


/* Flags for command modes */

#define SYSOP  1
#define TALK   2
#define NOSTUN 4
#define NOFREE 8
#define COMBAT 16
#define YELL   32
#define WHISPER 64

#define RANK(who) (who->seclevel < 5 ? rank[who->seclevel] : "Philosopher-King")

//extern   /* vs2019 - 4/18/2023 */
struct player { // PLXIPLY.DAT 
  CHAR plyrid[PLYRIDSIZ];       /* 01 - 30 */ /* KEY */ // 000-029
  USHORT plyrnum;               /* 31 - 32 */ /* KEY */ // 030-031
  CHAR str;                                             // 032
  CHAR dex;                                             // 033
  CHAR con;                                             // 034
  CHAR iq;                                              // 035
  struct player *plink;                                 // 036-039
  struct broom *room;                                   // 040-043
  struct player *watch;                                 // 044-047
  SHORT hmax;                                           // 048-049
  SHORT hits;                                           // 050-051
  struct {                                              // 052-053
    BITF para: 1;
    BITF shtlist: 1;
    BITF brief: 1;
    BITF sex: 2;
    BITF prflag: 1;
    BITF integp: 1;
    BITF nada: 1;
    BITF wanted: 1;
    BITF captain: 1;
    BITF sleep: 2;
    BITF commie: 1;
    BITF claims: 2;
    BITF protect: 1;
  } flags;                          
  SHORT desc;                    /* 47 - 48 */          // 054-055
  SHORT sdelay;                  /* 55 - 56 */          // 056-057
  SHORT ready;                   /* 58 - 59 */          // 058-059
  SHORT bitems[MAXITM];          /* 68 - 79 */          // 060-071
  SHORT itmstat[MAXITM];         /* 80 - 91 */          // 072-083
  SHORT channel;                 /* 60 - 61 */          // 084-085
  SHORT state;                   /* 62 - 63 */          // 086-087
  SHORT substt;                  /* 64 - 65 */          // 088-089
  SHORT owner;                   /* 66 - 67 */          // 090-091
  USHORT req;                    /* 93 - 94 */          // 092-093
  SHORT team;                    /* 96 - 97 */          // 094-095
  LONG score;                    /* 98 - 99 */          // 096-099
  SHORT something;               /*100 - 101*/          // 100-101
  struct {
    BITF announce: 1;
    BITF warn: 1;
    BITF direct: 1;
    BITF radar: 1;
    BITF annready: 1;
    BITF locate: 1;
    BITF shield: 4;
    BITF integrateb: 1;
    BITF integrater: 1;
    BITF integratea: 1;
    BITF paint: 1;
    BITF telerupt: 1;
    BITF teleon: 1;
  } ability;                      /* 106 - 107 */       // 102-103
  SHORT warnno;                   /* 109 - 110 */       // 104-105
  SHORT cood[3];                  /* 112 - 117 */       // 106-111
  SHORT kill[2];                  /* 118 - 121 */       // 112-115
  struct {
    BITF bloodlust: 1;
    BITF leader:    1;
    BITF speed:     1;
    BITF moved1:    1;
    BITF moved2:    1;
    BITF firedon:   1;
    BITF dir:       3;
    BITF hunt:      1;
    BITF others:    6;
  } flags2;                       /* 122 - 123 */       // 116-117
  USHORT lroomno;                 /* 124 - 125 */       // 118-119
  SCHAR missno;                                         // 120
  SCHAR missparam;               /* 49 - 50 */          // 121    
  CHAR safetime;                 /* 57      */          // 122
  CHAR seclevel;                 /* 92      */          // 123
  CHAR shots;                    /* 95      */          // 124
  CHAR abcount;                   /* 108       */       // 125
  SHORT warndist;                  /* 111 */             // 126-127
  //CHAR spare[2];                  /* 126 - 131 */       // 128-129
}; // 128

//extern /* vs2019 - 4/18/2023 */
struct broom { // PLXIRMS.DAT
  SHORT broomno;               /* 01 - 02 */ /* KEY */  // 000-001
  SHORT ncood,ecood,ucood;     /* 03 - 08 */ /* KEYS */ // 002-007
  SHORT area[2];               /* 09 - 12 */            // 008-011
  CHAR region;                 /* 13      */            // 012
  CHAR features[MAXITM];       /* 14 - 19 */            // 013-018
  CHAR descript;               /* 20      */            // 019
  struct player *roomhdr;      /* 21 - 24 */            // 020-023
  SHORT roomstat;
  SHORT chemstat;              /* 25 - 28 */            // 024-027
  struct roominfo {            /* 29 - 30 */            // 028-029
    BITF claimday: 2;
    BITF rest: 14;
  } rminfo;
  SHORT adjrm[6];              /* 31 - 42 */            // 030-041
  struct barrier {             /* 43 - 54 */
    BITF barrstr: 3;
    BITF damaged: 1;
    BITF stuck:   1;
    BITF opntype: 2;
    BITF loktype: 2;
    BITF opnclos: 1;
    BITF locked:  1;
    BITF rest:    5;
  } barrz[6];                                           // 042-053
  SHORT bitems[MAXITM];        /* 55 - 66 */            // 054-065
  SHORT itmstat[MAXITM];       /* 67 - 78 */            // 066-077
  SHORT claim;                 /* 79 - 80 */            // 078-079
  SHORT claimer;               /* 81 - 82 */            // 080-081
  USHORT loadcount1;           /* 83 - 84 */            // 082-083
  SHORT owner;                 /* 85 - 86 */            // 084-085
  CHAR spare[15];              /* 87 - 101 */            // 086-100
}; // 101

//extern /* vs2019 - 4/18/2023 */
struct pitem {
  CHAR name[20];
  SHORT owner;
  SHORT number;
  SHORT mode;
  USHORT plyrnum;
  struct {
    BITF lockroom: 1;  /* Lock rooms containing this item into memory? */
    BITF nobounce: 1;  /* Allow this item to be bounced out? */
    BITF explo:    1;  /* Sensitive to explosions? */
    BITF breakable:1;  /* Possibly break if thrown? */
    BITF notake:   1;  /* Item can't be picked up */
    BITF nodrop:   1;  /* Item can't be dropped */
    BITF bodypart: 1;  /* Item is a body part */
    BITF rest: 9;
  } flags;
  SCHAR params[10];
  /*char fpu;
  CHAR suscep[3];
  CHAR param;
  CHAR fmode;*/
};

#define SUSCEP params
#define FPU params[3]
#define PARAM params[4]
#define FMODE params[5]

//extern /* vs2019 - 4/18/2023 */
struct libentry { // plxilib.dat
  CHAR key[25];    /* 001 - 025 KEY */
  CHAR seclevel;   /* 026       KEY */
  CHAR info[320];  /* 027 - 346 KEY */
}; // 346


struct rdesc {
  CHAR desc[25];
};


struct action {
  SHORT type, whowhere;
};

struct event {
  SHORT owner;
  SHORT type;
  SHORT who;
  SHORT where;
  SHORT plyrnum;
  SHORT param;
  SHORT delay;
};



struct ex {
  SHORT roomno;
  SHORT dir; //CHAR
  SHORT strength; // CHAR
  USHORT plyrnum;
};

//extern /* vs2019 - 4/18/2023 */
struct key {
  CHAR *comword;
  VOID (*routine)(VOID);
  CHAR mode;
};

//extern /* vs2019 - 4/18/2023 */
struct infmodule {
     CHAR descrp[MNMSIZ];
     SHORT owner;
     SHORT (*sttrou)();
	       /* Master CRSTG routine */
     SHORT (*stsrou)();
	       /* Master STATUS routine */
     SHORT (*poststtrou)();
	       /* Master post-CRSTG routine */
     CHAR **help;
		 /* Pointer to array of help items */
     SHORT (*deadrou)(struct player *pt);
	       /* Routine to call for owned character death */
     SHORT (*destitemrou)(struct player *pt,SHORT itemno);
	       /* Routine for item destruction */
     SHORT (*xitrou)(struct player *pt,struct broom *where);
	       /* Xitroom routine */
     SHORT (*entrou)(struct player *pt,struct broom *where);
	       /* Entroom routine */
     SHORT (*visrou)(struct broom *where);
	       /* Visroom routine */
     SHORT (*ownrou)(struct player *pt);
	       /* Routine for owned players/characters */
     SHORT (*ownstealrou)(struct player *pt);
	       /* For attempted ownership changes */
     SHORT (*showplyrou)(struct player *pt);
	       /* When a player is looked at */
     SHORT (*showitemrou)(struct player *pt,struct broom *where,SHORT itmno);
	       /* When an item is looked at */
     SHORT (*hurtplyrou)(struct player *pt);
	       /* When a player is hurt */
     SHORT (*eventhandler)(struct event *et,SHORT eventno);
	       /* Event handler */
};

/* Event types */
#define SPARK_EVENT 2
#define BOOM_EVENT 3
#define SMOKE_EVENT 4
#define JET_EVENT 5


#define NWALL barrs[0]
#define SWALL barrs[1]
#define EWALL barrs[2]
#define WWALL barrs[3]
#define ROOF barrs[4]
#define FLOOR barrs[5]

#define NONE 0
#define DOOR 1
#define WINDOW 2
#define HOLE 3
#define OPEN 1
#define CLOSED 0
#define SMOKE 0
#define DARK 1

#define TERMINAL 1
#define YELLOW_PAINT 2
#define MEDICAL 3
#define REACTOR 4
#define PAINTING 5
#define BUST 6
#define SHELVES 7
#define FAN 8
#define SECURITY 9
#define SIGN 10

#define TELERUPT 1
#define DETECTOR 2
#define SPRAYPAINT 3
#define LASERSCREEN 4

#define HEALREQ 1
#define HITSREQ 15
#define STRREQ 15
#define DEXREQ 15
#define CONREQ 15
#define REINREQ 30
#define CLAIMREQ 50
#define UNCLAIMREQ 10
#define ROCKETREQ 50

/*#define BARRTYP 0x0003                              /* Flags for barriers
#define NOBARR  0x0000
#define ORDBARR 0x0001
#define ARMBARR 0x0002
#define ETEBARR 0x0003

#define BARRDAM 0x000C
#define BDNONE  0x0000
#define BDSLITE 0x0004
#define BDBADLY 0x0008
#define BDDESTR 0x000C

#define AIRTITE 0x0010
#define DOOR    0x0020
#define OPENDOR 0x0040
#define LOKDDOR 0x0080

#define DOORDAM 0x0300
#define DORFINE 0x0000
#define DORSTUK 0x0100
#define DORDEST 0x0200
#define NODOOR  0x0300

#define WINDTYP 0x0C00
#define NOWINDO 0x0000
#define PLNWNDO 0x0400
#define GRLWNDO 0x0800
#define PUNCTR  0x0C00

#define WINDDAM 0x3000
#define WNDFINE 0x0000
#define WNDCRCK 0x1000
#define WNDDEST 0x2000
#define WNDREMV 0x3000

#define BIGWNDO 0x4000
#define LOCKABL 0x8000

*/

#define DARKFLG 0x0001                     /* Flags for general room info */
#define LSPROOF 0x0002           /* Laserproofing in effect */
#define LIQLEVL 0x001C           /* Level of liquid in room */
#define GASLEVL 0x00E0           /* Level of gas in room    */
#define ONFIRE  0x0100           /* This joint is on fire!  */
#define TEMPTRE 0x0E00
#define TEMPNRM 0x0000
#define TEMPAB0 0x0200
#define TEMPFRZ 0x0400
#define TEMPCLD 0x0600
#define TEMPWRM 0x0800
#define TEMPHOT 0x0A00
#define TEMPBOL 0x0C00
#define TEMPINF 0x0E00
#define LADDTYP 0x3000
#define NOLADD  0x0000
#define LADDER  0x1000
#define CABLE   0x2000
#define NULGRAV 0x3000
#define MISCFLG 0x4000
#define SMOKFLG 0x8000

#define GASFLAM 0x0001                       /* Flags for chemstat */
#define GASOPAQ 0x0002

#define GASCORR 0x000C
#define GASCOR0 0x0000
#define GASCOR1 0x0004
#define GASCOR2 0x0008
#define GASCOR3 0x000C

#define GASTOXI 0x0030
#define GASTOX0 0x0000
#define GASTOX1 0x0010
#define GASTOX2 0x0020
#define GASTOX3 0x0030

#define GASRADI 0x00C0
#define GASRAD0 0x0000
#define GASRAD1 0x0040
#define GASRAD2 0x0080
#define GASRAD3 0x00C0

#define LIQFLAM 0x0100                       /* Flags for chemstat */
#define LIQOPAQ 0x0200

#define LIQCORR 0x0C00
#define LIQCOR0 0x0000
#define LIQCOR1 0x0400
#define LIQCOR2 0x0800
#define LIQCOR3 0x0C00

#define LIQTOXI 0x3000
#define LIQTOX0 0x0000
#define LIQTOX1 0x1000
#define LIQTOX2 0x2000
#define LIQTOX3 0x3000

#define LIQRADI 0xC000
#define LIQRAD0 0x0000
#define LIQRAD1 0x4000
#define LIQRAD2 0x8000
#define LIQRAD3 0xC000


#define LIQTYPE 0xFF00             /* For use with chemtype   */
#define GASTYPE 0x00FF

#define TOODARK 1                  /* Constants returned by cansee() */
#define TOOOPAQ 2
#define TOODEEP 3

/* On-disk record sizes must match the data files on every platform */
typedef CHAR chkbarr[sizeof(struct barrier)==2 ? 1 : -1];
typedef CHAR chkplyr[sizeof(struct player)==128 ? 1 : -1];
typedef CHAR chkroom[(sizeof(struct broom)==101 || sizeof(struct broom)==104) ? 1 : -1];
typedef CHAR chklib[sizeof(struct libentry)==346 ? 1 : -1];

#include "plxinf.p"


