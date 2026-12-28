/***************************************************************************    
 *   PLXIRCO.C   V6.1.0                                  INFINITY COMPLEX *    
 *   Game Input and Status Routines                                        *    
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
//#include "crctab.h"

extern SHORT putritm();

extern SHORT nprotoitem;

static SHORT makemode=0;

//VOID setmem();

#define AREAMAX 30
struct area {
  SHORT number;
  CHAR flags;
} arealist[AREAMAX];

static SHORT areacount = 0;

static USHORT loadcount = 1;

SHORT deb=0;

DFAFILE *rmfile;

static struct broom *qrm;
static USHORT roomar;

static struct info {
  SHORT crc;
  SHORT loadcount;
  CHAR flags;
} *info;

/* ROOMINFO FLAGS */
#define OCCUPIED 1

VOID EXPORT startplxirco(VOID)
{
}

struct broom * EXPORT roomshow(USHORT **loadpt,USHORT **rmar)
{
  USHORT i;
  for (i=0; i < roomar; prf("%d:%d ",qrm[i].broomno,info[i].loadcount),i++);
  prf("\r");
  outprb(plyrpt->channel);
  *loadpt=&loadcount;
  *rmar=&roomar;
  return(qrm);
}


struct broom * EXPORT qsrooms(SHORT errnum,SHORT roomno)
{
  SHORT exists, *intptr, j;
  struct broom *rmrst;

  dfaSetBlk(rmfile);

  rmrst = findroom(roomno);

  if (rmrst != NULL) {
    return(rmrst);
  }
  else  {
    rmrst = clrroom();
    intptr = &roomno;
    exists = dfaAcqEQ(rmrst,intptr,0);
    if (exists == 0) {
      if (errnum != 0) {
	      catastro("IC:NO ROOM %d Errno %d\r",roomno,errnum); /* DEB */
      }
      else {
	      return(NULL);
      }
    }
    for (j=0; j < MAXITM; j++) {
      if (rmrst->bitems[j] < 0 || rmrst->bitems[j] >= nprotoitem) {
      	rmrst->bitems[j] = 0;
      }
    }
    load(rmrst);
    setroom(rmrst);
    return(rmrst);
  }
}


struct broom * EXPORT qscoods(SHORT nc,SHORT ec,SHORT uc)
{
  SHORT cood[3],j;
  SHORT *intptr,exists;
  struct broom *rmrst;

  dfaSetBlk(rmfile);
  cood[0] = nc;
  cood[1] = ec;
  cood[2] = uc;
  rmrst = findcood(nc,ec,uc);

  if (rmrst != NULL) {
    return(rmrst);
  }
  else {
    intptr=cood;
    exists = dfaQueryEQ(intptr,1);
    if (exists == 0) {
      return(NULL);
    }
    rmrst = clrroom();
    dfaGetEQ(rmrst,intptr,1);
    for (j=0; j < MAXITM; j++) {
      if (rmrst->bitems[j] < 0 || rmrst->bitems[j] >= nprotoitem) {
	      rmrst->bitems[j] = 0;
      }
    }
    load(rmrst);
    setroom(rmrst);
    return(rmrst);
  }
}


VOID EXPORT load(struct broom *where)
{
  USHORT i,lowest=32000;
  USHORT index;

  index = (SHORT)(where-qrm);

  where->roomhdr=NULL;

  (info+index)->loadcount=loadcount++;

  if (loadcount==0) {
    loadcount = 1;
    for (i=0; i < roomar; i++) {
      if (qrm[i].broomno && info[i].loadcount < lowest) {
	      lowest=info[i].loadcount;
      }
    }
    for (i=0; i < roomar; i++) {
      if (qrm[i].broomno) {
	      info[i].loadcount -= lowest;
      }
    }
  }
  info[index].crc = makecrc(index);
  return;
}

/*
struct broom EXPORT *clrroom()
{
  SHORT i,here=roomar;

  USHORT lowest=32000;
  SHORT lowindex=-1;

  if (clrmode != 2) {

    for (i=0; i < roomar && qrm[i].broomno; i++);

    if (i==roomar) {
      for (i=0; i < roomar; i++) {
	if (qrm[i].loadcount < lowest && qrm[i].roomhdr==NULL && (clrmode==0 || qrm[i].rminfo.change==0)) {
          lowest=qrm[i].loadcount;
          lowindex=i;
        }
      }
      if (lowindex != -1) {
        if (qrm[lowindex].rminfo.change) {
          dfaGetEQ(NULL,&(qrm[lowindex].broomno),0);
          dfaUpdate(&qrm[lowindex]);
        }
        return(&qrm[lowindex]);
      }
    }
    else {
      return(&qrm[i]);
    }
  }
  for (i=0; i < roomar && qrm[i].broomno; i++);
  if (i == roomar) {
    for (i=0; i < roomar; i++) {
      if (qrm[i].roomhdr==NULL) {
        here=i;
	if (qrm[i].rminfo.change==0) break;
      }
    }
  }
  else {
    return(&qrm[i]);
  }
  if (i == roomar && here==roomar) {
    catastro("IC: NO SPACE!");
  }
  if (i==roomar) {
    dfaGetEQ(NULL,&(qrm[here].broomno),0);
    dfaUpdate(&qrm[here]);
    return(&qrm[here]);
  }
  return(&qrm[i]);
}*/


struct broom * EXPORT clrroom(VOID)
{
  SHORT i,j,lowindex=-1;
  USHORT lowest=0xFFFF,crc;
  struct broom *tmp;
  struct info *tmp2;

  for (i=0; i < roomar; i++) {
    if (!qrm[i].broomno) {
      return(&qrm[i]);
    }
    else {
      info[i].flags = 0;
    }
  }
  if (clrmode==1) {
    for (i=0; i < roomar; i++) {
      if (qrm[i].roomhdr == NULL) {
	      crc = makecrc(i);
	      if (crc == info[i].crc) {
	        return(&qrm[i]);
	      }
      }
    }
  }

  for (i=0; i < roomar; i++) {
    if (qrm[i].roomhdr != NULL) {
      info[i].flags=2;
    }
    else {
      for (j=0; j < MAXITM; j++) {
	      if (infitems[qrm[i].bitems[j]].mode < 0) {
	        info[i].flags=1;
	        break;
	      }
      }
      if (j==MAXITM) {
	      if (info[i].loadcount < lowest) {
	        lowest = info[i].loadcount;
	        lowindex = i;
	      }
      }
    }
  }
  if (lowindex < 0) {
    for (i=0; i < roomar; i++) {
      if (info[i].flags < 2 && info[i].loadcount < lowest) {
      	lowest = info[i].loadcount;
	      lowindex = i;
      }
    }
  }
  if (lowindex < 0) {
    tmp = qrm;
    tmp2 = info;
    qrm=(struct broom *)alcmem(sizeof(struct broom)*(roomar+5));
    setmem(qrm,sizeof(struct broom)*(roomar+5),0);
    info=(struct info *)alcmem(sizeof(struct info)*(roomar+5));
    setmem(info,sizeof(struct info)*(roomar+5),0);
    movmem(tmp,qrm,sizeof(struct broom)*roomar);
    movmem(tmp2,info,sizeof(struct info)*roomar);
    roomar += 5;
    for (i=0; i < pterms; i++) {
      if (player[i].flags.para) {
      	player[i].room = qrm+icshort(player[i].room-tmp);
      }
    }
    free(tmp);
    free(tmp2);
    return(clrroom());
    /*catastro("INFINITY COMPLEX: OUT OF ROOM ARRAY SPACE");*/
  }
  crc = makecrc(lowindex);

  if (crc != info[lowindex].crc) {
    dfaSetBlk(rmfile);
    if (dfaQueryEQ(&(qrm[lowindex].broomno),0)) {
      dfaGetEQ(NULL,&(qrm[lowindex].broomno),0);
      dfaUpdate(&qrm[lowindex]);
    }
    else {
      dfaInsert(&qrm[lowindex]);
    }
    dfaRstBlk();
  }
  return(&qrm[lowindex]);
}


struct broom * EXPORT findroom(SHORT groomno)
{
  SHORT i;
  extern struct broom *qrm;

  if (groomno==0) {
		for (i=0; i < roomar && !qrm[i].broomno; i++);	 /* SJN 7/93 */
		if (i == roomar) {															 /* SJN 7/93 */
      catastro("IC FIND 0!\n");							
		}																								 /* SJN 7/93 */
	  else {																					 /* SJN 7/93 */
			return(&qrm[i]);															 /* SJN 7/93 */
		}																								 /* SJN 7/93 */
  }
  for (i=0; i < roomar && qrm[i].broomno != groomno;i++);
  if (i==roomar) {
    return(NULL);
  }
  else {
    return(&qrm[i]);
  }
}


VOID EXPORT preproom(VOID)
{
  roomar = pterms;

  qrm=(struct broom *)alcmem(sizeof(struct broom)*(roomar));
  setmem(qrm,sizeof(struct broom)*(roomar),0);
  info=(struct info *)alcmem(sizeof(struct info)*(roomar));
  setmem(info,sizeof(struct info)*(roomar),0);
}


VOID EXPORT saveroom(VOID)
{
  SHORT i,exists,*intptr,j,mode;
  struct broom brout;

  dfaSetBlk(rmfile);
  for (i=0; i< roomar; i++) {
    for (j=0; j < MAXITM; j++) {
      if ((mode=infitems[qrm[i].bitems[j]].mode) < 0 && mode != -11) {
      	qrm[i].bitems[j] = 0;
      }
    }
    if (qrm[i].broomno != 0) {
      intptr = &(qrm[i].broomno);
      exists = dfaAcqEQ(&brout,intptr,0);
      if (exists == 0) {
      	catastro("IC: CAN'T SAVE %d %d %d",*intptr,qrm[i].broomno,i);
      }
      dfaUpdate(&qrm[i]);
    }
  }
}


struct broom * EXPORT findcood(SHORT north,SHORT east,SHORT up)
{
  SHORT i;

  for (i=0; i < roomar; i++) {
    if (qrm[i].broomno > 0
      && qrm[i].ncood == north && qrm[i].ecood == east && qrm[i].ucood == up) {
      return(&qrm[i]);
    }
  }
  return(NULL);
}


VOID EXPORT clrmisc()
{
  SHORT i;

  for (i=0; i < roomar; qrm[i].roomstat &= ~MISCFLG,i++);
}



/*SHORT EXPORT seenroom(struct broom *where)
{

  SHORT j,k,bank=(where-qrm)/32;
  LONG flag = 1L << ((where-qrm)%32);
  struct player *plyhold=plyrpt;

  miscplyr.room=where;
  plyrpt=&miscplyr;

  for (j=0; j < pterms; j++) {
    if (player[j].flags.para) {
      player[j].seebits[bank] &= (~flag);
      if (overlap(where,player[j].room)) {
        player[j].seebits[bank] |= flag;
      }
      else {
        for (k=0; k < 4; k++) {
          if (player[j].room->broomno == where->adjrm[k] && issee(where,k)) {
            player[j].seebits[bank] |= flag;
          }
        }
      }
    }
  }
  plyrpt=plyhold;
  return(1);
}*/


/*SHORT EXPORT setsee(struct player *who)
{
  SHORT i,j;

  for (i=0; i < 3; i++) {
    who->seebits[i] = 0L;
  }
  for (i=0; i < roomar; i++) {
    if (qrm[i].broomno != 0) {
      if (overlap(who->room,&qrm[i])) {
        who->seebits[i/32] |= 1L << (i%32);
      }
      else {
        for (j=0; j < 4; j++) {
          if (qrm[i].broomno == who->room->adjrm[j] && issee(who->room,j)) {
            who->seebits[i/32] |= 1L << (i%32);
          }
        }
      }
    }
  }
  return(1);
}*/


/*void EXPORT setsroom(struct broom *where)
{
  struct player *who;

  for (who=where->roomhdr; who != NULL; who=who->plink) setsee(who);
} */


/*long EXPORT plyrsee(struct player *who,struct broom *where)
{
  return(who->seebits[(where-qrm)/32] & 1L << ((where-qrm)%32));
} */


SHORT EXPORT plyrsee(struct player *who,struct broom *where)
{
  SHORT k;

  if (overlap(where,who->room)) {
    return(1);
  }
  for (k=0; k < 4; k++) {
    if (who->room->broomno == where->adjrm[k] && issee(where,k)) {
      return(1);
    }
  }
  return(0);
}



SHORT EXPORT plycount(struct broom *where)
{
  SHORT i=0;
  struct player *who;

  for (who=where->roomhdr; who != NULL; i++,who=who->plink);
  return(i);
}


SHORT EXPORT plyrlist(struct broom *where,CHAR *desc)
{
  SHORT i,plys;
  struct player *who;

  if (where->roomstat & SMOKFLG) {
    prf("There is smoke%s.\r",desc);
    return(0);
  }
  else if (where->roomstat & DARKFLG) {
    prf("It is dark%s.\r",desc);
    return(0);
  }

  i=plycount(where);

  if (i != 0) {

    who=where->roomhdr;
    switch (i) {

    case 1:
      prf("%s is",who->plyrid);
      break;
    case 2:
      prf("%s and %s are",who->plyrid,who->plink->plyrid);
      break;
    default:
      for (plys=1; plys < i; plys++,who=who->plink) {
        prf("%s, ",who->plyrid);
      }
      prf("and %s are",who->plyrid);
    }
    prf("%s (%d).\r",desc,where->broomno);
  }
  return(i);
}


VOID EXPORT seeplyrs(struct broom *where)
{
  SHORT i,dir,totl=0;
  struct broom *irm;
  CHAR phrase[5];
  struct player *whom; //=NULL;

  clrmisc();

  if (plyrpt->room->roomhdr == plyrpt) {
    plyrpt->room->roomhdr = plyrpt->plink;
  }
  else {
    for (whom=plyrpt->room->roomhdr; whom->plink != plyrpt; whom=whom->plink);
    whom->plink = plyrpt->plink;
  }
  plyrpt->room->roomstat |= MISCFLG;

  totl += plyrlist(where," here");
  where->roomstat |= MISCFLG;


  for (i=0; i < roomar; i++) {
    if (overlap(where,&qrm[i]) && (qrm[i].roomstat & MISCFLG) == 0) {
      qrm[i].roomstat |= MISCFLG;
      if (distanci(where,&qrm[i]) > 1) {
        stlcpy(phrase,"far ",sizeof(phrase));
      }
      else {
        phrase[0] = '\0';
      }
      totl += plyrlist(&qrm[i],spr(" %s%s",phrase,directioi(where,&qrm[i])));
    }
  }
  for (dir=0; dir < 4; dir++) {
    if (issee(where,dir)) {
      if ((irm = findroom(where->adjrm[dir])) != NULL) {
        if ((irm->roomstat & MISCFLG) == 0) {
          totl += plyrlist(irm,spr(" %s",direct[dir]));
        }
      }
    }
  }
  plyrpt->plink = plyrpt->room->roomhdr;
  plyrpt->room->roomhdr = plyrpt;
  if (totl==0) {
    prf("There are no other people in sight\r");
  }
}


SHORT EXPORT addarea(SHORT area,CHAR effect)
{
  SHORT i;

  for (i=0; i < areacount && arealist[i].number != 0; i++);
  if (i == AREAMAX) {
    return(0);
  }
  arealist[i].number = area;
  arealist[i].flags = effect;
  if (i == areacount) {
    areacount++;
  }
  return(1);
}


SHORT EXPORT delarea(SHORT area,CHAR effect)
{
  SHORT i;

  for (i=0; i < areacount && !(arealist[i].number == area && arealist[i].flags == effect); i++);
  if (i == areacount) {
    return(0);
  }
  arealist[i].number = 0;
  return(1);
}


SHORT EXPORT querarea(SHORT area,CHAR effect)
{
  SHORT i;

  for (i=0; i < areacount; i++) {
    if (arealist[i].number == area && arealist[i].flags == effect) return(1);
  }
  return(0);
}



VOID EXPORT reseteff(SHORT area)
{
  SHORT i,j,mask=0;

  for (i=0; i < areacount; i++) {
    if (arealist[i].number == area) {
      if (arealist[i].flags == SMOKE) mask |= SMOKFLG;
      if (arealist[i].flags == DARK)  mask |= DARKFLG;
    }
  }
  for (i=0; i < roomar; i++) {
    if (qrm[i].broomno) {
      for (j=0; j < NAREA && qrm[i].area[j] != area; j++);
      if (j < NAREA) {
        qrm[i].roomstat &= ~(SMOKFLG + DARKFLG);
        qrm[i].roomstat |= mask;
      }
    }
  }
}


VOID EXPORT setroom(struct broom *where)
{
  SHORT i,j,k=0,mask=0;

  for (i=0; i < NAREA; i++) {
    if (where->area[i]) {
      k++;
      for (j=0; j < areacount; j++) {
        if (arealist[j].number == where->area[i]) {
	  if (arealist[j].flags == SMOKE) {
	    mask |= SMOKFLG;
	  }
	  if (arealist[j].flags == DARK) {
	    mask |= DARKFLG;
	  }
        }
      }
    }
  }
  where->roomstat &= ~(SMOKFLG + DARKFLG);
  where->roomstat |= mask;
  if (k==0) {
    for (j=0; j < MAXITM && pritems(where->bitems[j])->mode != -8; j++);
    if (j < MAXITM) {
      where->roomstat |= SMOKFLG;
    }
  }
  if (is_smoke(where)) {
    where->roomstat |= SMOKFLG;
  }
}


SHORT EXPORT makeroom(SHORT xcood,SHORT ycood,SHORT ucood)
{
  SHORT i,cood[3];
  struct broom *there;
  struct barrier hardwall;

  dfaSetBlk(rmfile);

  hardwall.barrstr=7;
  hardwall.opntype=NONE;
  hardwall.opnclos=CLOSED;
  hardwall.damaged=0;
  hardwall.stuck=0;
  hardwall.locked=0;
  hardwall.loktype=0;

  cood[0]=xcood;
  cood[1]=ycood;
  cood[2]=ucood;
  if (dfaQueryEQ(cood,1)) {
    return(0);
  }
  dfaGetHI(&miscroom,0);
  movmem(cood,&miscroom.ncood,6);
  miscroom.broomno++;
  miscroom.descript=0;
  miscroom.roomstat=0;
  miscroom.chemstat=0;
  for (i=0; i < NAREA; miscroom.area[i++]=0);
  miscroom.region=0;
  for (i=0; i < 6; i++) {
    miscroom.bitems[i] = 0;
    miscroom.features[i] = 0;
    cood[0] = miscroom.ncood;
    cood[1] = miscroom.ecood;
    cood[2] = miscroom.ucood;
    cood[i/2] += (i%2==0 ? 1 : -1);
    if ((there=qscoods(cood[0],cood[1],cood[2])) != NULL) {
      if (there->barrz[opdir[i]].barrstr==7
       && there->barrz[opdir[i]].opntype==NONE) {
        there->barrz[opdir[i]].barrstr=6;
        there->barrz[opdir[i]].opntype=HOLE;
        there->barrz[opdir[i]].opnclos=OPEN;
      }
      miscroom.barrz[i]=there->barrz[opdir[i]];
      miscroom.adjrm[i]=there->broomno;
      if (i > 3) {
        miscroom.roomstat |= LADDER;
      }
      there->adjrm[opdir[i]]=miscroom.broomno;
    }
    else {
      miscroom.barrz[i]=hardwall;
      miscroom.adjrm[i]=0;
    }
  }

  if (rand()%100 < 5) {  /* Make a new med room every now and then */
    miscroom.features[0] = MEDICAL;
  }

  if (hurtin==0 && makemode==0) {
    if (oldhomerm != homeroom) {
      there=qsrooms(8,oldhomerm);
      there->descript=0;
    }
    oldhomerm=homeroom;
    homeroom=miscroom.broomno;
    miscroom.descript=28;
    miscroom.claim=0;
    miscroom.claimer=0;
  }
  dfaInsert(&miscroom);
  if (makemode==0) {
    setproj();
  }
  return(1);
}


SHORT EXPORT rpath(SHORT start,SHORT dir,SHORT dist)
{
  SHORT count=0;
  dfaSetBlk(rmfile);

  if (findroom(start) != NULL) {
    movmem(findroom(start),&miscroom,sizeof(struct broom));
  }
  else {
    dfaAcqEQ(&miscroom,&start,0);
  }
  while (count < dist) {
    if (ispassi(&miscroom,dir)==0) {
      return(miscroom.broomno);
    }
    count++;
    if (findroom(miscroom.adjrm[dir]) != NULL) {
      movmem(findroom(miscroom.adjrm[dir]),&miscroom,sizeof(struct broom));
    }
    else {
      dfaAcqEQ(&miscroom,&miscroom.adjrm[dir],0);
    }
  }
  return(miscroom.broomno);
}


struct broom * EXPORT gethome(VOID)
{
  dfaSetBlk(rmfile);

  dfaGetHI(&miscroom,0);

  while ((miscroom.descript && miscroom.descript != 28) || etecount(&miscroom)==0) {
    dfaGetPR(&miscroom);
  }
  return(qsrooms(9,miscroom.broomno));
}


SHORT EXPORT etecount(struct broom *where)
{
  SHORT i,count=0;

  for (i=0; i < 6; i++) {
    if (where->barrz[i].barrstr==7) count++;
  }
  return(count);
}


VOID EXPORT radarou(VOID)
{
  SHORT coods[3],dir,i,j,ecount=0,exists;

  if (plyrpt->ability.radar) {
    if (margc==2 && (dir=samedir(1)) >= 0) {
      dfaSetBlk(rmfile);
      prf("RADAR: ");
      movmem(&plyrpt->room->ncood,coods,6);
      i= dir/2;
      j= (dir%2 ? -1 : 1);
      while (ecount < 5) {
        exists=dfaAcqEQ(&miscroom,coods,1);
        prf("%d ",exists ? miscroom.broomno : 0);
        if (exists==0) {
          ecount++;
        }
        else {
          ecount=0;
        }
        coods[i]+=j;
      }
      prf("\r");
      outprb(plyrpt->channel);
      return;
    }
    saynope(plyrpt->channel);
    return;
  }
  prfmsg(NOTABLE);
  outprb(plyrpt->channel);
}


VOID EXPORT makecache(VOID)
{
  SHORT thatway,dir[6],dircount=0,i,coodind,coodsm;
  struct broom *where;

  dfaSetBlk(rmfile);

  where=qsrooms(49,cacherm==0 ? homeroom : cacherm);

  for (i=0; i < 6; i++) {
    if (where->adjrm[i]==0 && where->barrz[i].barrstr==7) {
      dir[dircount++]=i;
    }
  }
  if (dircount) {
    thatway=dir[rand()%dircount];
  }
  else {
    thatway=rand()%6;
  }
  movmem(&where->ncood,cachecood,6);

  cachecood[0] -= cachecood[0]%2;  /* Align the cache room on even coordinates */
  cachecood[1] -= cachecood[1]%2;  /* so it may eventually be caught by the */
                                   /* corridor making routine */
  coodind=thatway/2;
  coodsm=thatway%2 ? -6: 6;
  do {
    cachecood[coodind] += coodsm;
  } while (dfaQueryEQ(cachecood,1));

  makemode=1;
  makeroom(cachecood[0],cachecood[1],cachecood[2]);
  makemode=0;
  where=qscoods(cachecood[0],cachecood[1],cachecood[2]);
  for (i=0; i < MAXITM; i++) {
    where->bitems[i]=6;
  }
  cacherm=where->broomno;
}

struct broom * EXPORT froom(VOID) // this is used once, why isn't that call using qrm?
{
  return(qrm);
}


SHORT EXPORT makecrc(SHORT index)
{
  USHORT i,crc=0;
  CHAR c,*pt;

  for (i=0,pt=(CHAR *)&qrm[index]; i < sizeof(struct broom); i++,pt++) {
    c = *pt;
    crc = updcrc(c,crc);
  }
  return(crc);
}


VOID EXPORT rco_addsmoke(struct broom *where)
{
  SHORT i;

  if (!(where->roomstat&SMOKFLG)) {
    where->roomstat |= SMOKFLG;
    prfmsg(AREASMOK);
    outroom(where);
  }

  for (i=0; i < roomar; i++) {
    if (qrm[i].broomno && qrm[i].broomno != where->broomno) {
      if (!(qrm[i].roomstat&SMOKFLG) && where->area[0]
       && (where->area[0] == qrm[i].area[0] || where->area[0] == qrm[i].area[1])) {
	      prfmsg(AREASMOK);
	      outroom(&qrm[i]);
	      qrm[i].roomstat |= SMOKFLG;
      }
      else if (where->area[1] && !(qrm[i].roomstat&SMOKFLG)
       && (where->area[1] == qrm[i].area[0] || where->area[1] == qrm[i].area[1])) {
	      prfmsg(AREASMOK);
	      outroom(&qrm[i]);
	      qrm[i].roomstat |= SMOKFLG;
      }
    }
  }
}


VOID EXPORT rco_clearsmoke(VOID)
{
  SHORT i;

  for (i=0; i < roomar; i++) {
    if (!is_smoke(&qrm[i]) && (qrm[i].roomstat&SMOKFLG)) {
      prfmsg(THINSMOK);
      outroom(&qrm[i]);
      qrm[i].roomstat &= ~SMOKFLG;
    }
  }
}


VOID EXPORT crctest(VOID)
{
  SHORT i,j,k;
  CHAR c,*pt;
  USHORT crc;

  for (j=0; j < 100; j++) {
    for (k=0; k < 1000; k++) {
      crc = 0;
      for (i=0,pt=(CHAR *)&qrm[0]; i < sizeof(struct broom); i++,pt++) {
	      c = *pt;
	      crc = updcrc(c,crc);
      }
    }
  }
}


VOID EXPORT endplxirco(VOID)
{
}
