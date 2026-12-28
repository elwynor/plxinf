/***************************************************************************
 *   PLXISET.C   V6.1.0                                  INFINITY COMPLEX *
 *   Setup Routines                                                        *
 *                                                                         *
 *   Copyright (C) 2026 Elwynor Technologies. All Rights Reserved.         *
 *   Originally by Steve Neal, Parallax Development Corp.                  *
 *                                                                         *
 *   Description:    Infinity Complex is a role-playing game modeled after *
 *                   Brave New World and Logans Run. It's set in a         *
 *                   futuristic complex run by MASTER CONTROL, a lunatic   *
 *                   computer. The object is to survive and prosper.       *
 *                                                                         *
 *                                                         Steve Neal 1988 *    
 *                   WG3.2+                        - R. Hadsall 02/25/2021 *
 *                   MBBS10+                       - R. Hadsall 04/18/2023 *
 ***************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
/* V10 keeps string literals read-only: btuxmt()/btuxmn() can write into their string. */
#define BTXLIT(fn,chan,lit) do { CHAR btxlit_[] = lit; fn(chan,btxlit_); } while (0)
#include "plxiglb.h"


extern DFAFILE *rmfile,*iplyr,*libfile;

static struct libentry entry;
extern SHORT singing;

//CHAR *strcpy();

extern SHORT deb;
static struct broom *qrm;
struct broom *roomshow();
LONG access1=0L,accchange=0L;

USHORT *loadpt;
USHORT *roomar;

extern struct action *actlist;
extern SHORT actcount;
extern SHORT mincount;

extern struct ex *exlist;
extern SHORT excount;

VOID EXPORT startplxiset(VOID)
{
}

VOID EXPORT rs(VOID)
{
  struct broom brin;
  SHORT exists,i,cood[3],*key; //,last
  
  key = cood;
  dfaSetBlk(rmfile);
  dfaGetHI(&brin,0);

  do {
/*    for (i=0; i < NAREA; i++) {
      brin.area[i] = 0;
    }
    brin.region = 0;*/
    for (i=0; i < 6; i++) {
      cood[0] = brin.ncood;
      cood[1] = brin.ecood;
      cood[2] = brin.ucood;
      cood[i/2] += i%2==0 ? 1 : -1;
      if (dfaQueryEQ(key,1) == 0) {
        brin.barrz[i].barrstr = 7;
        brin.barrz[i].opntype = NONE;
        brin.barrz[i].damaged = 0;
        brin.barrz[i].opnclos = CLOSED;
        brin.barrz[i].stuck = 0;
        brin.barrz[i].locked = 0;
        brin.barrz[i].loktype = 0;
      }
    }
    dfaGetEQ(NULL,&brin.broomno,0);
    dfaUpdate(&brin);
    if ((exists = dfaQueryPR()) != 0) dfaAbsRec(&brin,0);
  } while (exists != 0);
} 


VOID EXPORT crebar(VOID)
{
    SHORT i, j; // , k;
  struct pitem *item;
  struct player *who;
  struct broom *junk;

  if (margc==1) {
    visroom(plyrpt->room);
    outprb(icshort(usrnum));
    return;
  }
  if (isdigit((SHORT)(*margv[1]))) {
    i = icatoi(margv[1]);
    j = icatoi(margv[2]);
    if (i==6) plyrpt->room->roomstat |= j;
    else if (i==7) plyrpt->room->chemstat |= j;
    /*else if (i==8) plyrpt->room->chemtype |= j;*/
    else if (j==0) plyrpt->room->barrz[i].barrstr = 0;
    else plyrpt->room->barrz[i].barrstr = j;
    return;
  }
  switch (*margv[1]) {

  case 'a':
    prf("%d\r",vdasiz);
    //showlibbuf();
    break;
  case 'b':
    plaritm(icatoi(margv[2]),0);
    break;
  case 'c':
    plyrpt->hits = 500;
    if (margc==3) plyrpt->room->features[0] = TERMINAL;
    break;
  case 'd':
    plyrpt->room->adjrm[samedir(2)] = icatoi(margv[3]);
    break;
  case 'e':
    if (margc==2) {
      prf("# Who                         C  P S M ROOM PART WATCH NEXT DI M1 M2\r");
      for (i=0; i < pterms; i++) {
	if (player[i].flags.para) {
	  prf("%-2d %-25s %-3d %d %d %d %4d %4d %s %-4d %2d %2d %2d\r",
	    i,player[i].plyrid,player[i].channel,
	    player[i].flags.para,player[i].flags.shtlist,
	    player[i].flags.shtlist ? player[i].state : 0,
	    player[i].room->broomno,
	    player[i].flags.shtlist ? player[i].PARTROOM : 0,
	    player[i].watch==NULL ? "None" : player[i].watch->plyrid,
	    player[i].substt,
	    player[i].flags.shtlist ? player[i].flags2.dir : 0,
	    player[i].flags.shtlist ? player[i].flags2.moved1 : 0,
	    player[i].flags.shtlist ? player[i].flags2.moved2 : 0);
	}
      }
      outprb(plyrpt->channel);
      break;
    }
    if (isdigit(*margv[2])) who = &player[atoi(margv[2])];
    else {
      unparse(2);
      who = findname(margv[2]);
    }
    if (who == NULL) who = (margc == 2) ? plyrpt : &player[atoi(margv[2])];

    prf("Hits: %d  Hmax: %d  Con: %d  Str: %d  IQ: %d  Dex: %d\r",who->hits
      ,who->hmax,who->con,who->str,who->iq,who->dex);
    prf("Stun: %d  Ready: %s\r",who->sdelay,pritems(who->bitems[0])->name);
    prf("Channel %d  Usrnum %d  Room %d\r",who->channel,who-player,who->room->broomno);
    prf("Player Number %d  Kill0 %d Kill1 %d  Sin Level %d\r",who->plyrnum,who->kill[0],who->kill[1],who->something);
    if (who->flags.shtlist) {
      prf("Rmode: %d  Mcount %d  Destdist %d  Partroom %d  Dir %d\r",
	who->state,who->MCOUNT,who->DESTDIST,who->PARTROOM,who->flags2.dir);
    }
/*    prf("Pinned: %d  Pin: %d  Pinnum: %s\r",who->flags2.pinned,who->flags2.pin,who->pinnum==NULL ? "NONE" : who->pinnum->plyrid);*/
   /* for (i=0; i < ROOMAR; i++) {
      if (who->seebits[i/32] & 1L << (i%32)) prf("%d ",(qrm+i)->broomno);
    }
    prf("\r");*/
    outprb(icshort(usrnum));
    break;
  case 'f':
    if (margc==2) {
      plyrpt->room->roomstat = 0;
    }
    else {
      if (*margv[2]=='f') {
	for (i=0; i < pterms; i++) {
	  if (player[i].flags.para==0) addchar(&player[i]);
	}
      }
      else {
	i=icatoi(margv[2]);
	if (player[i].flags.para==0) addchar(&player[i]);
      }
    }
    break;
  case 'g':
    if (margc==4) {
      i=rpath(plyrpt->room->broomno,samedir(2),icatoi(margv[3]));
      prf("Room %d\r",i);
      outprf(plyrpt->channel);
    }
    break;
  case 'h':
    xitroom(plyrpt,"up and left.");
    plyrpt->room = qsrooms(47,icatoi(margv[2]));
    plyrpt->plink = plyrpt->room->roomhdr;
    plyrpt->room->roomhdr = plyrpt;
    break;
  case 'i':
    plyrpt->itmstat[0] = icatoi(margv[2]);
    break;
  case 'j':
    for (i=0; i < MAXITM; i++) {
      if (!plyrpt->room->bitems[i]) {
	plyrpt->room->bitems[i] = ico_fnditem("component");
      }
    }
    break;
  case 'k':
    if (margc==2) {
      exserve();
    }
    else {
      exshow();
    }
    break;
  case 'l':
    plyrpt->room->roomstat ^= DARKFLG;
    break;
  case 'm':
    plyrpt->room->barrz[samedir(2)].barrstr= icatoi(margv[3]);
    /*chemtype |= LIQTYPE;
    plyrpt->room->roomstat |= LIQLEVL;*/
    break;
  case 'n':
    item = pritems(icatoi(margv[2]));
    prf("Item Number %d   Name %s   ",item->number,item->name);
    prf("Mode %d   Param %d\r",item->mode, item->PARAM);
    outprb(icshort(usrnum));
    break;
  case 'o':
    plyrpt->room->roomstat ^= LADDER;
    break;
  case 'p':
/*    i = atoi(margv[2]);
    plyrpt->room->adjrm[i] = atoi(margv[3]);*/

    if (querarea(icatoi(margv[2]),icchar(atoi(margv[3])))) {
      BTXLIT(btuxmt,plyrpt->channel,"PRESENT\r");
    }
    else BTXLIT(btuxmt,plyrpt->channel,"NOT PRESENT\r");

    break;
  case 'q':
    plyrpt->room->barrz[samedir(2)].damaged ^=1;
    break;
  case 'r':
    item = newitm(9);
    i = plaritm(item->number,0);
    addact(item->number,plyrpt->room->broomno);
    break;
  case 's':
    /*xspinq();*/
    if (margc==3 && *margv[2]=='?') {
      prf("Singing %s\r",singing ? "ON" : "OFF");
      outprf(usrnum);
    }
    else {
      singing = singing ? 0 : 1;
    }
    break;
  case 't':
    i = queract(icatoi(margv[2]));
    if (i==-999) BTXLIT(btuxmt,usrnum,"No entry.\r");
    else {
      prf("Whowhere: %d\r",i);
      outprb(icshort(usrnum));
    }
    break;
  case 'u':
    plyrpt->room->bitems[fndwhich(2)] = 0;
    break;
  case 'v':
    roommod(1);
    break;
  case 'w':
    if (margc==4) {
      plyrpt->room->barrz[samedir(2)].opntype = NONE;
      plyrpt->room->barrz[samedir(2)].opnclos = CLOSED;
    }
    else {
      plyrpt->room->barrz[samedir(2)].opntype = DOOR;
      plyrpt->room->barrz[samedir(2)].opnclos = OPEN;
    }
    break;
  case 'x':
    roomcret();
    break;
  case 'y':
    plyrpt->room->area[atoi(margv[2])] = icatoi(margv[3]);
    break;
  case 'z':
    rs();
    break;
  case '+':
    i = samedir(2);
    plyrpt->room->barrz[i].opntype = HOLE;
    plyrpt->room->barrz[i].opnclos = OPEN;
    junk = qsrooms(70,plyrpt->room->adjrm[i]);
    junk->barrz[opdir[i]].opntype = HOLE;
    junk->barrz[opdir[i]].opnclos = OPEN;
  case '-':
    plyrpt->room->roomstat -= TEMPAB0;
    break;
  case ']':
    roommod(2);
    break;
  case '@':
    roommod(3);
    break;
  case '~':
    for (i=0; i < MAXITM && plyrpt->room->features[i] != 0; i++);
    if (i != MAXITM) {
      plyrpt->room->features[i] = icchar(atoi(margv[2]));
    }
    break;
  case '|':
    actshow();
    break;
  case '%':
    if (margc==3) plyrpt->req += 10000;
    plyrpt->req+=20;
    plyrpt->score+=1000;
    break;
  case '#':
    for (i=0; i < MAXITM && plyrpt->room->features[i] != SIGN; i++);
    if (i==MAXITM) break;
    unparse(2);
    signmake(plyrpt->room->broomno,255,margv[2]);
    BTXLIT(btuxmt,plyrpt->channel,"Sign made!\r");
    break;
  /*case '*':
    stealadd();
    break; */
  case '$':
    if (margc==5) {
      manuarea0();
    }
    else if (margc==4) {
      SHORT *ptr=(SHORT *)entry.info;
      SHORT i2=0,j2;
      CHAR tag[11]=" AREA0    ";

      dfaSetBlk(libfile);

      while (dfaAcqEQ(&entry,&tag,0)) {
	prf("Set %d: ",i2);
	for (j2=0; j2 < entry.seclevel; j2++) {
	  prf("%4d ",*(ptr+j2));
	}
	stlcpy(&tag[5],spr("%d",++i2),sizeof(tag)-5);
      }
      outprf(usrnum);
    }
    else {
      cleancorr();/*createarea(atoi(margv[2]),samedir(3));*/
    }
    break;
  case '&':
    qrm=roomshow(&loadpt,&roomar);
    prf("Load:%d   Baseroom:%d Homeroom: %d Oldhome %d Save Ratio %s/%s\r",*loadpt,baseroom,homeroom,oldhomerm,ltoa(accchange),ltoa(access1));
    break;
  case '!':
    roomwall();
    break;
  case '=':
    for (j=0; j < MAXITM; j++) {
      if (plyrpt->bitems[j]==0) {
	plyrpt->bitems[j] = 7;
	icfmt(input,INPSIZ,"arm %c",j+'0');
	dospinq();
	icfmt(input,INPSIZ,"drop %c",j+'0');
	dospinq();
      }
    }
    break;
  case '.':
   /*
    for (k=524; k < 645; k++) {
      for (j=0; j < 6; j++) {
	SHORT str,dam;
	struct broom *where;


	where=qsrooms(0,k);
	str = where->barrz[j].barrstr;
	dam = where->barrz[j].damaged;
	if (dam && str != 0 && str != 7) {
	  if (str==6) {
	    str=5;
	  }
	  where->barrz[j].barrstr = str+1;

	  where->barrz[j].damaged = 0;
	  if (where->barrz[j].opntype) {
	    where->barrz[j].opntype=DOOR;
	    where->barrz[j].opnclos=OPEN;
	  }
	}
      }
    }
    break;
    */
    coodset();
    break;
  }
}



VOID EXPORT xroom(VOID)
{
  SHORT rnum,exists,*barf,i;
  struct broom brin,*where;

  rnum = icatoi(margv[1]);
  barf = &rnum;
/*  rmfile = opnbtv("rooms.dat",sizeof(struct broom));*/
  dfaSetBlk(rmfile);

  exists = dfaAcqEQ(&brin,barf,0);
  if ((where=findroom(rnum)) != NULL) {
    movmem(where,&brin,sizeof(struct broom));
  }
  if (exists == 1) {
    prf("Room Number %d\r",brin.broomno);
    prf((CHAR *)&rmtype[brin.descript]);
 /*   prf("\rRoutine Number: %d\r",(int)brin.rmrou);
    prf("No of items: %d\n",brin.nitems);
/*    prf("Items: %d %d %d %d %d %d\r",
      (SHORT)brin.items[0],(SHORT)brin.items[1],(SHORT)brin.items[2],
      (SHORT)brin.items[3],(SHORT)brin.items[4],(SHORT)brin.items[5]);*/
    prf(" N: %d S: %d E: %d W: %d U: %d D: %d\r",
      brin.adjrm[0],brin.adjrm[1],brin.adjrm[2],brin.adjrm[3],brin.adjrm[4],brin.adjrm[5]);
    prf("N: %d   E: %d   U: %d\r",brin.ncood,brin.ecood,brin.ucood);
    prf("A1: %d  A2: %d  CLAIM: %d\r",brin.area[0],brin.area[1],brin.claim);
    for (i=0; i<6; i++) {
      prf("%s: Strength %d Damaged %d Stuck %d Opening Type %d Loktype %d Opnclos %d  Locked %d  Rest %d\r"
        ,direct[i],brin.barrz[i].barrstr,brin.barrz[i].damaged,brin.barrz[i].stuck
	,brin.barrz[i].opntype,brin.barrz[i].loktype,brin.barrz[i].opnclos,brin.barrz[i].locked,brin.barrz[i].rest);
    }
    outprb(icshort(usrnum));
 /*   clsbtv(rmfile); */
 /*   setbtv(iplyr);   */
  }

}

/*VOID EXPORT addrou(VOID)
{
  struct broom brin;
  SHORT exists,rmno,rouno,*crud;

/*  rmfile = opnbtv("rooms.dat",sizeof(struct broom));
  dfaSetBlk(rmfile);

  rmno = atoi(margv[1]);
  crud = &rmno;
  rouno = atoi(margv[2]);

  exists = dfaAcqEQ(&brin,crud,0);
  brin.rmrou = (LONG)rouno;
  dfaUpdate(&brin);
/*  clsbtv(rmfile);
/*  setbtv(iplyr);
}
*/

/*VOID EXPORT makitm(VOID)
{
    SHORT itemno;

    itemno = atoi(margv[1]);
    putritm(plyrpt->room,&qsitems[itemno]);
}*/

VOID EXPORT buggy(VOID)
{
  deb = !deb;
}


VOID EXPORT coodset(VOID)
{
  SHORT i;
  struct broom *junk,*here=plyrpt->room;

  if (margc==2) {
    prf("N: %d   E: %d   U: %d\r",here->ncood,here->ecood,here->ucood);
    outprf(usrnum);
  }
  else {

    for (i=0; i < 6; i++) {
      if (here->adjrm[i]) {
	junk = qsrooms(48,here->adjrm[i]);
        switch (i) {

        case 0:
          junk->ncood = here->ncood + 1;
          junk->ecood = here->ecood;
          junk->ucood = here->ucood;
          break;
        case 1:
          junk->ncood = here->ncood - 1;
          junk->ecood = here->ecood;
          junk->ucood = here->ucood;
          break;
        case 2:
          junk->ecood = here->ecood + 1;
          junk->ncood = here->ncood;
          junk->ucood = here->ucood;
          break;
        case 3:
          junk->ecood = here->ecood - 1;
          junk->ncood = here->ncood;
          junk->ucood = here->ucood;
          break;
        case 4:
          junk->ucood = here->ucood + 1;
          junk->ecood = here->ecood;
          junk->ncood = here->ncood;
          break;
        case 5:
          junk->ucood = here->ucood - 1;
          junk->ecood = here->ecood;
          junk->ncood = here->ncood;
          break;

        }
      }
    }
  }
}


VOID EXPORT roomcret(VOID)
{
  SHORT i,j,k,x,y,z,l,w,h,cood[3],*horient,*torient,floor,roomno,dir;
  struct broom here,there;

  if (margc < 8) return;
  
  dfaSetBlk(rmfile);

  x = icatoi(margv[2]);
  y = icatoi(margv[3]);
  z = icatoi(margv[4]);
  l = icatoi(margv[5]);
  w = icatoi(margv[6]);
  h = icatoi(margv[7]);
  if (margc == 9 && *margv[8] == 'f') {
    floor = 1;
  }
  else {
    floor = 0;
  }
  horient = &here.adjrm[0];
  torient = &there.adjrm[0];
  dfaGetHI(&here,0);
  roomno = here.broomno + 1;
  here.roomstat = 0;
  here.descript = 0;
  for (i = x; i < x+l; i++) {
    cood[0] = i;
    for (j = y; j < y+w; j++) {
      cood[1] = j;
      for (k = z; k < z+h; k++) {
        cood[2] = k;
        if (dfaQueryEQ(&cood,1)) {
          prf("There's a room at N: %d  E: %d  U: %d\r",cood[0],cood[1],cood[2]);
          outprf(usrnum);
          break;
        }
	while (dfaQueryEQ(&roomno,0)) {
	  roomno++;
	}
        prf("Room number set to %d.\r",roomno);
        outprf(usrnum);
        here.broomno = roomno;
        here.ncood = cood[0];
        here.ecood = cood[1];
        here.ucood = cood[2];
        for (dir=0; dir<6; dir++) {
          here.barrz[dir].opntype = NONE;
          here.barrz[dir].locked = 0;
          here.barrz[dir].stuck = 0;
          here.barrz[dir].damaged = 0;
          here.barrz[dir].loktype = 0;
          here.barrz[dir].opnclos = CLOSED;

          cood[dir/2] += (dir % 2 ? -1 : 1);
          prf("Looking for a room at N: %d  E: %d  U: %d\r",cood[0],cood[1],cood[2]);
          outprf(usrnum);
          if (dfaAcqEQ(&there,&cood,1)) {
            prf("Found a room at N: %d  E: %d  U: %d\r",cood[0],cood[1],cood[2]);
            outprf(usrnum);
            torient[opdir[dir]] = roomno;
            horient[dir] = there.broomno;
            if (there.barrz[opdir[dir]].barrstr == 1) {
              there.barrz[opdir[dir]].barrstr = 0;
              here.barrz[dir].barrstr = 0;
              dfaUpdate(&there);
            }
            else {
              movmem(&there.barrz[opdir[dir]],&here.barrz[dir],sizeof(struct barrier));
            }
          }
          else {
            here.barrz[dir].barrstr = 1;
            horient[dir] = 0;
          }
          cood[dir/2] -= (dir % 2 ? -1 : 1);
        }
	if (floor) {
	  here.barrz[5].barrstr = 3;
	}
        dfaInsert(&here);
      }
    }
  }
}


VOID EXPORT roommod(SHORT what)
{
  SHORT i,j,k,x,y,z,l,w,h,cood[3];
  SHORT area,desc,misc;
  struct broom here,*loc;

  if (margc < 10) {
    return;
  }

  x = icatoi(margv[2]);
  y = icatoi(margv[3]);
  z = icatoi(margv[4]);
  l = icatoi(margv[5]);
  w = icatoi(margv[6]);
  h = icatoi(margv[7]);
  area = icatoi(margv[8]);
  desc = icatoi(margv[9]);

  dfaSetBlk(rmfile);

  for (i = x; i < x+l; i++) {
    cood[0] = i;
    for (j = y; j < y+w; j++) {
      cood[1] = j;
      for (k = z; k < z+h; k++) {
        cood[2] = k;
        if ((loc = findcood(i,j,k)) == NULL) {
          loc = &here;
        }
	if (dfaAcqEQ(loc,&cood,1)) {
          if (what==1) {
            if (area != 0) {
              for (misc = 0; misc < NAREA && loc->area[misc] != 0; misc++);
              if (misc == NAREA) {
                prf("Too many areas in Room %d!\r",loc->broomno);
		outprb(plyrpt->channel);
              }
              else {
                loc->area[misc] = area;
              }
            }
            if (desc >= 0) {
              loc->descript = (CHAR)desc;
            }
          }
          else if (what==2) {
            for (misc=0; misc < NAREA; loc->area[misc]=0, misc++);
          }
          else if (what==3) {
            loc->region = (CHAR)area;
          }
          dfaUpdate(loc);
        }
      }
    }
  }
}


VOID EXPORT roomwall(VOID)
{
  SHORT low,high,i,j;
  struct broom here,there;
  struct barrier barr;

  dfaSetBlk(rmfile);
  low=icatoi(margv[2]);
  high=icatoi(margv[3]);

  for (i=low; i <= high; i++) {
    dfaAcqEQ(&here,&i,0);
    for (j=0; j < 6; j++) {
      if (here.adjrm[j]==0) here.barrz[j].barrstr=7;
      else {
	dfaAcqEQ(&there,&here.adjrm[j],0);
	if (rand()%100 < 100) {
	  here.barrz[j].barrstr=3;
	  if (rand()%100 < 50) {
	    here.barrz[j].opntype=DOOR;
	    here.barrz[j].opnclos=OPEN;
	  }
	  else {
	    here.barrz[j].opntype=NONE;
	    here.barrz[j].opnclos=CLOSED;
	  }
	}
	else {
	  here.barrz[j].barrstr=0;
	}
	barr=here.barrz[j];
	there.barrz[opdir[j]]=barr;
	dfaUpdate(&there);
      }
    }
    dfaGetEQ(NULL,&here.broomno,0);
    dfaUpdate(&here);
  }
}


VOID EXPORT actshow(VOID)
{
  SHORT i;
  extern SHORT topevent;
  extern struct event *event;

  prf("ACTCOUNT: %d\r",topevent);
  for (i=0; i < topevent; i++) {
    if (event[i].type) {
      prf("#:%d TYPE:%d WHO:%d WHERE:%d PLYR:%d PARAM:%d DELAY:%d\r",
       i,event[i].type,event[i].who,event[i].where,event[i].plyrnum,event[i].param,event[i].delay);
    }
  }
  outprb(plyrpt->channel);
}


VOID EXPORT exshow(VOID)
{
  SHORT i;

  prf("ROOM DIR STR HURT\r");
  for (i=0; i < excount; i++) {
    prf("%4d %3d %3d %4d\r",
      exlist[i].roomno,
      (SHORT)exlist[i].dir,
      (SHORT)exlist[i].strength,
    exlist[i].plyrnum);
  }
  outprf(usrnum);
}

/*SHORT  (*addadd)();

VOID EXPORT stealadd(VOID)
{
  HMODULE h;
  USHORT APIENTRY stolenadd();

  if (DosGetModHandle("majorbbs",&h)) {
    prf("GetModHandle failed\r");
    outprf(usrnum);
  }
  else if (DosGetProcAddr(h,"_addcrd",(PPFN)&addadd)) {
    prf("GetProcAddr failed.\r");
    outprf(usrnum);
  }
  else if (DosSetProcAddr(h,"_addcrd",(PFN)stolenadd)) {
    prf("SetProc Failed.\r");
    outprf(usrnum);
  }
}

USHORT APIENTRY stolenadd(CHAR *keyuid,CHAR *tckstg,SHORT real)
{
  shocst("HAHAHAHAHA","STOLEN STOLEN STOLEN");
  (*addadd)(keyuid,tckstg,real);
}


VOID EXPORT showlibbuf(VOID)
{
  SHORT i;
  extern struct libentry libbuf[10];

  for (i=0; i < 10; i++) {
    prf(libbuf[i].key);
  }
  outprf(usrnum);
}
*/

VOID EXPORT endplxiset(VOID) {}
