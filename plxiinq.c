/***************************************************************************
 *   PLXIINQ.C   V6.1.0                                  INFINITY COMPLEX *
 *   Zombie handler                                                        *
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


/* Commie state codes */
#define DUMBFOUNDED -1
#define WANDERING    0
#define YELLING_MAD  1
#define FIGHTING_MAD 2

extern DFAFILE *iplyr;

static SHORT dir,mode;

//CHAR *strncpy(),*strtok(),*strstr(),*strlwr(),*strchr(),*strset(),*direction();
//VOID setmem();

static struct {
  BITF clutter: 1;
  BITF finish: 1;
  BITF reinforce: 1;
  BITF yell: 1;
} commie;

static SHORT project;
static CHAR *badguy;
extern CHAR aname[PLYRIDSIZ];
static SHORT helped=0,helpcount=0;
static SHORT comcount,livecount,workcount;

CHAR *cnames[] = {"Bill","Ted","Bob","Ray","Sam","Mike", "Joe",
		 "Tim","George","Fred","Nick","Tony","Chuck","Rocco",
		 "Al","Tip","Ivan","Stan","Dick"};

CHAR *cnames2[] = {"Little ","Big ","Mean ","Stinky ","Billy ","Old ","Uncle ",
		   "Tiny ","Mister ","The Dreaded ","Judge ","Damnable ",
		   "Cowboy ","Officer ","Deadeye "};



VOID EXPORT startplxiinq(VOID)
{
}

VOID EXPORT prepinq(VOID)
{
  SHORT i;

  homeroom=gethome()->broomno;
  oldhomerm=homeroom;
  badguy = stgopt(BADGUY);
  addchar(&player[pterms-1]);
  for (i=0; i < EXCHAR; i++) {
    if (player[i].flags.para==0) {
      addchar(&player[i]);
    }
  }
  setproj();
}


VOID EXPORT movespinq(VOID)
{
  SHORT i,ino,im,j;
  struct player *hostile;
  CHAR itms[] = {1,18,3,3,3,3,5,7,7,7,10,7,12,15,16,16};
  struct broom *proom;

  dir = plyrpt->flags2.dir;
  hostile = plyrpt->watch;
  mode = plyrpt->state;


  if (hostile==NULL && plyrpt->state==1) {
    plyrpt->state=0;
  }
  infcount();

  if (!livecount) {
    return;
  }

  switch (plyrpt->state) {

  case DUMBFOUNDED:
    if (plycount(plyrpt->room) > 1 && rand()%10==0) {
      pickfight();
    }
    break;


  case WANDERING:    /* Idiot gibbering */
    /*
    switch (plyrpt->substt) {
    case 0:
      for (i=0; i < MAXITM; i++) {
	if (!infitems[plyrpt->bitems[i]].flags.bodypart) {
	  break;
	}
      }
      if (i==MAXITM) {
	plyrpt->substt = 1;
	break;
      }
      for (i=0; i < MAXITM; i++) {
	if (infitems[plyrpt->room->bitems[i]].flags.bodypart)) {
	  break;
	}
      }
      if (i != MAXITM) {
	sprintf(input,"get %d",i);
	dospinq();
	break;
      }
      else {
	if (ispassi(plyrpt->room,dir)==0 || rand()%100 < 25) {
	  SHORT d[6],e=0;
	  for (i=0; i < 6; i++) {
	    if (ispassi(plyrpt->room,i)) {
	      d[e++]=i;
	    }
	  }
	  if (e != 0) {
	    dir = d[rand()%e];
	  }
	  plyrpt->flags2.dir = dir;
	}
	else {
	  mrou(dir);
	}
      }

    case 1:
	if ((hostile = findname("Clone Arranger")) != NULL) {
	  if (hostile->flags.commie) {
	    inqtrack(plyrpt,hostile->room);

      if (plyrpt->plink != NULL || plyrpt->room->roomhdr != plyrpt) {
	sprintf(input,"say Brains?");
	dospinq();
      }
      else if (!(ispassi(plyrpt->room,dir) || rand()%100 < 25) {
    */

    if (ispassi(plyrpt->room,dir)==0 || rand()%100 < 25) {
      SHORT d[6],e=0;
      for (i=0; i < 6; i++) {
	if (ispassi(plyrpt->room,i)) {
	  d[e++]=i;
	}
      }
      if (e != 0) {
	dir = d[rand()%e];
      }
      plyrpt->flags2.dir = dir;
    }

    switch (rand()%5) {

    case 0:
      mrou(dir);
      /*converse();*/
      break;
    case 1:
      icfmt(input,INPSIZ,getmsg(ZOMBCRY0+rand()%20),plyrpt->plyrid);
      dospinq();
      break;
    case 2:
      if (plycount(plyrpt->room)==1) {
	for (ino=0; ino < MAXITM && plyrpt->room->bitems[ino] == 0; ino++);
        if (ino==MAXITM && plyrpt->room->barrz[5].barrstr) {
          ino=itms[rand()%16];
	  plaritm(ino,(ino==ico_fnditem("jetpack") ? 6 : 30));
	}
	else if (!ino) {
	  for (ino=0; ino < MAXITM && plyrpt->bitems[ino]; ino++);
	  if (ino < MAXITM) {
	    icfmt(input,INPSIZ,"get");
	    dospinq();
	  }
	  else {
	    for (ino=0; ino < MAXITM && pritems(plyrpt->bitems[ino])->mode < 0; ino++);
	    if (ino < MAXITM) {
	      plyrpt->bitems[ino] = 0;
	    }
	  }
	}
	else if (rand()%10 == 0) {
	  pickfight();
	}
      }
      break;
    case 3:
      stlcpy(input,spr("get %d",rand()%6),INPSIZ);
      dospinq();
      break;
    case 4:
      muckdoor(plyrpt);
      break;
    }
    break;

  case YELLING_MAD:    /* Follow someone */

    if (moved(plyrpt)==0) {
      inqtrack(plyrpt,hostile->room);
    }
    clearmoved(plyrpt);
    if (plyrsee(plyrpt,hostile->room)) {
      if (plyrpt->substt == 0) {
	if (!hostile->flags.shtlist && btuoba(hostile->channel) > outbsz-10) {
	  icfmt(input,INPSIZ,getmsg(ZOMBTHR0+rand()%10),hostile->plyrid);
	  dospinq();
	}
      }
      else if (plyrpt->substt == 1) {
	if (pritems(plyrpt->bitems[0])->mode == 1 && plyrpt->itmstat[0] > 0) {
	  stlcpy(input,spr("shoot %s",hostile->plyrid),INPSIZ);
	}
	else {
	  stlcpy(input,spr("attack %s",hostile->plyrid),INPSIZ);
	}
        dospinq();
        if (hostile->hits <= 0) {
	  plyrpt->state = 0;
        }
        readywep();
      }
      else if (plyrpt->substt == 2) {
      }
    }
    break;

  case 2:

    readywep();
    plyrpt->state = 1;
    plyrpt->substt = 1;
    break;

  case 3:

    if (plyrpt->MCOUNT < 270) {
      for (ino=0; ino < MAXITM; plyrpt->room->bitems[ino]=0, ino++);
      plyrpt->room->bitems[0]=project;
      plyrpt->flags.commie=0;
      for (j=0; j < pterms; j++) {
        if (player[j].flags.para && player[j].flags.commie) {
          player[j].watch=plyrpt;
	  player[j].state = 1;
	  player[j].substt = 2;
	  player[j].flags2.bloodlust = 1;
        }
      }
      plyrpt->flags.commie=1;
      plyrpt->state=10;
      plyrpt->MCOUNT = 270;
    }
    else if (plyrpt->MCOUNT < 275) {
      plyrpt->MCOUNT++;
      plyrpt->itmstat[0]=120;
    }
    else {
      plyrpt->state=10;
    }
    break;

  case 4: /* Cab's primary mode: wait up to about 45 minutes for six components */
          /* to be left in the room, and assemble them into the "project" */

    if (plyrpt->MCOUNT++ > 270) {
      plyrpt->state = 10;
    }
    plyrpt->itmstat[0]=120;
    for (ino=0; ino < MAXITM && plyrpt->room->bitems[ino]==21; ino++);
    if (ino==MAXITM) {
      plyrpt->state=3;
    }
    else if ((im=plyrpt->room->bitems[ino]) != 0 && im != project) {
      commie.clutter=1;
    }
    else {
      commie.clutter=0;
    }
    infcount();
    if (workcount < livecount) {
      for (i=0; i < pterms; i++) {
	if (player[i].flags.para && player[i].flags.commie && player[i].state < 1) {
	  player[i].state = 7;
	  break;
	}
      }
    }
    break;

  case 5: /* Tidy up current room; remove all non-component objects */

    for (ino=0; ino < MAXITM && plyrpt->bitems[ino] != 0; ino++);
    for (i=0; i < MAXITM && ((im=plyrpt->room->bitems[i])==0
     || im==project || im==ico_fnditem("armed bomb") || im==ico_fnditem("component")); i++);

    if (ino==MAXITM || i==MAXITM) {
      plyrpt->state = 6;
      plyrpt->substt = 7;
      proom=putpart();
      setdest(plyrpt,proom);
      plyrpt->MCOUNT = 0;
    }
    if (i==MAXITM) {
      commie.clutter=0;
    }
    else if (ino != MAXITM) {
      stlcpy(input,"get  ",INPSIZ);
      *(input+4)=icchar('0'+i);
      dospinq();
    }
    break;

  case 6:    /* Go to a specified room */

    if (plyrpt->room->broomno==plyrpt->PARTROOM) {
      plyrpt->state = plyrpt->substt;
    }
    else {
      clearmoved(plyrpt);
      if (plyrpt->substt==7 && rand()%40 < (plyrpt->MCOUNT - plyrpt->DESTDIST)) {
        inqgren();
        plyrpt->MCOUNT=0;
      }
      else if (plyrpt->substt==8) {
        if (plyrpt->MCOUNT > 320) {
	  plyrpt->state=8;
        }
        else {
          plyrpt->itmstat[0] = 120;
        }
      }
      else if (plyrpt->substt==4) {
        plyrpt->itmstat[0] = 120;
      }
    }
    break;

  case 7:  /* FIND A PART AND HEAD FOR HOME */

    if ((im=ico_name_fnditem(plyrpt->room->bitems,"component")) >= 0) {
      stlcpy(input,"drop 5",INPSIZ);
      dospinq();
      stlcpy(input,"get  ",INPSIZ);
      *(input+4)=icchar('0'+im);
      dospinq();
      stlcpy(input,"ready",INPSIZ);
      dospinq();
      plyrpt->state = 6;
      plyrpt->substt = 9;
      setdest(plyrpt,qsrooms(20,baseroom));
      plyrpt->MCOUNT = 0;
      plyrpt->flags2.dir = opdir[plyrpt->flags2.dir];
    }
    else {
      proom=putpart();
      setdest(plyrpt,proom);
      plyrpt->MCOUNT=0;
    }
    break;

  case 8: /* DROP PROJECT AND HEAD BACK TO NEW BASEROOM */

    if ((im=fnditem(plyrpt->bitems,project)) >=0) {
      stlcpy(input,"arm  ",INPSIZ);
      *(input+4)=icchar('0'+im);
      dospinq();
      stlcpy(input,"drop  ",INPSIZ);
      *(input+5)=icchar('0'+im);
      dospinq();
    }
    for (j=0; j < pterms; j++) {
      if (player[j].flags.para && player[j].flags.commie) {
	      player[j].state = 0;
	      player[j].flags2.bloodlust = 0;
        player[j].watch=NULL;
      }
    }
    setdest(plyrpt,qsrooms(58,baseroom));
    plyrpt->state = 6;
    plyrpt->substt = 4;
    plyrpt->flags2.bloodlust = 1;
    plyrpt->MCOUNT = 0;
    break;

  case 9:   /* DROP PART AT BASE AND HEAD OUT FOR MORE */

    if ((im=ico_name_fnditem(plyrpt->bitems,"component")) >= 0) {
      stlcpy(input,"drop  ",INPSIZ);
      *(input+5)=icchar('0'+im);
      dospinq();
    }
    proom=putpart();
    setdest(plyrpt,proom);
    plyrpt->MCOUNT = 0;
    plyrpt->state = 6;
    plyrpt->substt = 7;
    plyrpt->flags2.dir = opdir[plyrpt->flags2.dir];
    break;

  case 10: /* PICK UP PROJECT IF AVAILABLE; WAIT FOR NEW BASE */

    plyrpt->itmstat[0]=120;

    if ((proom=putpart())->broomno != baseroom) {
      if ((im=fnditem(plyrpt->room->bitems,project)) >= 0) {
        stlcpy(input,"get  ",INPSIZ);
        *(input+4)=icchar('0'+im);
        dospinq();
        stlcpy(input,"ready",INPSIZ);
        dospinq();
	plyrpt->state = 6;
	plyrpt->substt = 8;
        j=proom->broomno;
        setdest(plyrpt,qsrooms(18,homeroom));
	/*signmake(baseroom,1,getmsg(ABANDON));*/
        baseroom=j;
      }
      else {
        baseroom = proom->broomno;
        setdest(plyrpt,qsrooms(70,baseroom));
        plyrpt->MCOUNT = 0;
	plyrpt->state = 6;
	plyrpt->substt = 4;
      }
    }
    break;
  case 13:
    for (i=helped; i < pterms; i++) {
      if (player[i].flags.para && !player[i].flags.shtlist && player[i].seclevel < 1) {
	helped = i;
	break;
      }
    }
    if (i < pterms) {
      helped = i+1;
      if (helped == pterms) {
	helped = 0;
      }
      plyrpt->state = 14;
      plyrpt->watch = &player[i];
      helpcount = 0;
    }
    else {
      helpcount++;
      if (helpcount >= 60) {
	helpcount = 0;
	helped = 0;
      }
    }
    break;
  case 14:
    if (hostile == NULL) {
      plyrpt->state = 13;
    }
    else if (plyrpt->room != hostile->room) {
      inqtrack(plyrpt,hostile->room);
    }
    else {
      prf("whisper to %s Hey, I know what you're looking for. It's ",hostile->plyrid);
      proom = qsrooms(21,baseroom);
      if ((i=proom->ncood - hostile->room->ncood) > 0) {
	prf("%d room%s north ",i,i > 1 ? "s" : "");
      }
      else if (i < 0) {
	prf("%d rooms south ",-i,-i > 1 ? "s" : "");
      }
      if ((i=proom->ecood - hostile->room->ecood) > 0) {
	prf("%d rooms east ",i,i > 1 ? "s" : "");
      }
      else if (i < 0) {
	prf("%d rooms west ",-i,-i > 1 ? "s" : "");
      }
      if ((i=proom->ucood - hostile->room->ucood) > 0) {
	prf("%d rooms up ",i,i > 1 ? "s" : "");
      }
      else if (i < 0) {
	prf("%d rooms down ",-i,-i > 1 ? "s" : "");
      }
      prf("from here.  But be careful.");
      stlcpy(input,prfbuf,INPSIZ);
      clrprf();
      dospinq();
      for (i=0; i < MAXITM; i++) {
	if (pritems(plyrpt->watch->bitems[i])->mode == 1 && plyrpt->watch->itmstat[i] > 0) {
	  break;
	}
      }
      if (i==MAXITM) {
	plyrpt->state = 15;
      }
      else {
	plyrpt->watch = NULL;
	plyrpt->state = 13;
      }
    }
    break;

  case 15:
    if (hostile == NULL) {
      plyrpt->state = 13;
    }
    else if (plyrpt->room != hostile->room) {
      inqtrack(plyrpt,hostile->room);
    }
    else {
      for (i=0; i < MAXITM; i++) {
	if (plyrpt->bitems[i] == 0) {
	  plyrpt->bitems[i] = 3;
	  plyrpt->itmstat[i] = 120;
	  icfmt(input,INPSIZ,"say Take this, you'll need it.");
	  dospinq();
	  icfmt(input,INPSIZ,"drop %d",i);
	  dospinq();
	  break;
	}
      }
      plyrpt->state = 13;
      plyrpt->watch = NULL;
    }
    break;
  }
  if (mode==4 && plyrpt->state==3) {
    movespinq();
  }
}


VOID EXPORT readywep(VOID)
{
  if (pritems(plyrpt->bitems[0])->mode == 1 && plyrpt->itmstat[0] > 0) {
    return;
  }

  if (plyrpt->bitems[0] == 0) {
    plyrpt->bitems[0] = 3 + rand()%3;
    plyrpt->ready = plyrpt->bitems[0];
    plyrpt->itmstat[0] = 30 * (1 + rand()%4);

  }
  else {
    stlcpy(input,"drop 0",INPSIZ);
    dospinq();
    if (plyrpt->bitems[0]) {
      switch (rand()%2) {

      case 0:
        stlcpy(input,"whine Damn.",INPSIZ);
        break;
      case 1:
        stlcpy(input,"throw ",INPSIZ);
        stlcat(input,directi[rand()%6],INPSIZ);
        break;
      }

      dospinq();

      if (plyrpt->bitems[0] && plyrpt->flags.commie) {
	plyrpt->state = 6;
        plyrpt->watch = NULL;
        setdest(plyrpt,qsrooms(65,baseroom));
	plyrpt->substt = -1;
      }
    }
  }
}


VOID EXPORT dospinq(VOID)
{
  parsin();
  playinf();
}

VOID EXPORT outprbi(INT chan)
{
    if (chan >= 0) {
        outprf(chan);
    }
    else {
        prfptr = prfbuf;
        /*clrprf();/* writesp(-(chan+1));*/
    }
}
VOID EXPORT outprb(SHORT chan) //SCHAR chan)
{
    outprbi((INT)chan);
}


VOID EXPORT writesp(SHORT whom) // CHAR whom
{
  SHORT i;
  struct player *who=NULL;

  for (i=0; i < pterms && player[i].plyrnum != hurtin; i++);
  if (i < pterms && hurtin) {
    who=&player[i];
  }

  if (player[whom].state > 2) {
    if (who != NULL) {
      reinforce(who);
      player[whom].flags2.firedon = 1;
    }
  }
  else {
    if (who != NULL && player[whom].watch == who) {
      player[whom].state = 2;
    }
    else if (&player[whom] != who && who != NULL) {
      player[whom].state = 1;
      player[whom].substt = 0;
    }
    if (who != &player[whom] && who != NULL) {
      player[whom].watch=who;
    }
  }
}


SHORT EXPORT chksht(VOID)
{
  SHORT i;

  for (i=0; i < MAXITM && (plyrpt->bitems[i]==0 || pritems(plyrpt->bitems[i])->mode >= 0); i++);

  if (plyrpt->flags.shtlist) {
    return(1);
  }
  else if ((plyrpt->room->descript==26
   || plyrpt->room->descript==27
   || plyrpt->room->descript == 24)
   && i==MAXITM) { /* Remember that this does */ /* BAD */
    return(0);          /* NOT guarantee a non-zombie under all conditions */
  }
  else {
    plyrpt->flags2.dir = rand()%6;
    plyrpt->state = 0;
    plyrpt->flags2.moved1 = 0;
    plyrpt->flags2.moved2 = 0;
    plyrpt->flags.brief=1;
    plyrpt->flags.shtlist=1;
    plyrpt->channel = icshort(-(usrnum+1));
    return(1);
  }
}


VOID EXPORT unsht(struct player *who)
{
  who->flags.shtlist=0;
  who->channel = icshort(usrnum);
}


VOID EXPORT addchar(struct player *who)
{
  SHORT i;
  struct player *plyhold = plyrpt;
  SHORT usrhold=icshort(usrnum);
  CHAR name[PLYRIDSIZ*2],*pt;

  setmem(who,sizeof(struct player),0);

  initplyr(icshort(-(who-player+1)));

  who->flags2.dir = rand()%6;
  who->state = 0;
  who->flags2.moved1 = 0;
  who->flags2.moved2 = 0;
  who->flags2.speed = 1;
  who->flags2.firedon = 0;
  who->flags2.leader = 0;

  who->flags.shtlist=1;
  who->flags.brief=1;
  who->flags.para=1;
  who->channel = icshort(-(who-player+1));
  who->watch = NULL;
  plyrpt=who;
  usrnum=plyridx(who);

  if (findname(getmsg(NAME0))==NULL) {
    who->bitems[0] = 4;
    who->itmstat[0] = 120;
    who->bitems[1] = 7;
    who->state = 4;
    who->MCOUNT = 0;
    who->flags2.bloodlust = 1;
    who->flags2.leader = 1;
    who->ability.shield=10;
    who->hits=100;
    who->hmax=100;
    who->ready=4;
    who->flags.commie=1;
    if (strlen(getmsg(DESC0))) {
      who->desc=DESC0;
    }
    else {
      who->desc = DESCOM;
    }
    stlcpy(who->plyrid,getmsg(NAME0),PLYRIDSIZ);
    entroom(who,qsrooms(21,baseroom),getmsg(APPEAR));
    if (project==ico_fnditem("rocket rifle")
     || project==ico_fnditem("component")) {
      setproj();
    }
  }
  else {
    infcount();
    if (comcount >= EXCHAR) {
      usrnum = usrhold;
      plyrpt = plyhold;
      setmem(who,sizeof(struct player),0);
      return;
    }

    if (findname(getmsg(ODDCHAR)) == NULL) {
      stlcpy(plyrpt->plyrid,getmsg(ODDCHAR),PLYRIDSIZ);
      who->desc=DESPINQ;
      who->flags.sex=2;
      who->state = 13;
      entroom(who,qsrooms(22,rand()%19+1),getmsg(APPEAR));
    }
    else {
      who->bitems[0]=3;
      who->itmstat[0]=120;
      who->bitems[1]=7;
      who->ready=3;
      if (commie.clutter) {
	who->state = 5;
      }
      else if (workcount > livecount) {
	who->state = DUMBFOUNDED;
      }
      else {
	who->state = 7;
        who-> MCOUNT = 0;
      }
      who->hits=100;
      who->hmax=100;
      who->flags.commie=1;
      who->desc=DESCOM;
      comcount = 0;
      if (aname[0] != '\0') {
	icfmt(name,sizeof(name),"The Evil %s",aname);
	if (findname(name) == NULL) {
	  aname[0] = '\0';
	  comcount=1;
	}
      }
      if (!comcount) {
	for (i=1; i < EXCHAR; i++) {
	  if (strlen(getmsg(NAME0+i))) {
	    icfmt(name,sizeof(name),"%s%s",getmsg(NAME0+i),badguy);
	    if (strlen(name) < PLYRIDSIZ && findname(name) == NULL) {
	      if (strlen((pt=getmsg(DESC0+i)))) {
		plyrpt->desc = DESC0+i;
		if (strstr(pt,"she") != NULL || strstr(pt,"She") != NULL) {
		  plyrpt->flags.sex = 1;
		}
	      }
	      break;
	    }
	  }
	  else {
	    do {
	      icfmt(name,sizeof(name),"%s%s%s",cnames2[rand()%(sizeof(cnames2)/sizeof(CHAR *))],
			       cnames[rand()%(sizeof(cnames)/sizeof(CHAR *))],
			       badguy);
	    } while (strlen(name) > PLYRIDSIZ-1 || findname(name) != NULL);
	    break;
	  }
	}
      }
      stlcpy(plyrpt->plyrid,name,PLYRIDSIZ);
      entroom(who,qsrooms(23,baseroom),getmsg(APPEAR));
      setdest(who,putpart());
    }
  }
  plyrpt=plyhold;
  usrnum=usrhold;
}


VOID EXPORT subchar(struct player *who)
{
  struct player *plyhold;
  SHORT i,exists,usrhold;

  if (!who) return;

  for (i=0; i < pterms && player[i].flags.para; i++);
  if (i==pterms || who->flags.shtlist==0) {
    for (i=0; i < pterms; i++) {
      if (player[i].watch == who) {
	    player[i].watch = NULL;
      }
    }
    for (i=0; i < MAXITM; i++) {
      if (who->bitems[i] && pritems(who->bitems[i])->mode < 0) {
	    /*delevent(who->bitems[i]);*/
	    time_event_del(who->itmstat[i]);
        who->bitems[i]=0;
      }
    }
    usrhold=icshort(usrnum);
    plyhold = plyrpt;
    plyrpt=who;
    usrnum=plyridx(who);
    if (who->flags.shtlist) {
      xitroom(who,getmsg(SNOWBALL));
    }
    prepex();
    dfaSetBlk(iplyr);
    exists=dfaQueryEQ(who->plyrid,0);
    if (exists) {
      dfaAbsRec(NULL,0);
      dfaUpdate(who);
    }
    dfaRstBlk();
    plyrpt=plyhold;
    usrnum=usrhold;
  }
  else {
    movechar(who,&player[i]);
  }
  setmem(who,sizeof(struct player),0);
}


VOID EXPORT movechar(struct player *who1,struct player *who2)
{
  struct player *who;
  SHORT i;

  movmem(who1,who2,sizeof(struct player));
  for (i=0; i < MAXITM; i++) {
    if (who1->bitems[i] && queract(who1->bitems[i]) != -999) {
      revact(who1->bitems[i],icshort(-(who2-player)));
      time_event_who(who1->itmstat[i],plyridx(who2),0);
    }
  }
  if (who1->room->roomhdr == who1) {
    who1->room->roomhdr = who2;
  }
  else {
    for (who=who1->room->roomhdr; who->plink != who1; who=who->plink);
    who->plink=who2;
  }
  for (i=0; i < pterms; i++) {
    if (player[i].watch == who1) {
      player[i].watch = who2;
    }
  }
  who2->channel = icshort(-(who2-player+1));
}


VOID EXPORT muckdoor(struct player *who)
{
  SHORT i;

  if (who->room->barrz[i=rand()%6].opntype==DOOR) {
    if (who->room->barrz[i].opnclos == CLOSED) {
      stlcpy(input,"open ",INPSIZ);
    }
    else {
      stlcpy(input,"close ",INPSIZ);
    }
    stlcat(input,direct[i],INPSIZ);
    dospinq();
  }
  return;
}


VOID EXPORT inqtrack(struct player *who,struct broom *where)
{
  struct player *plyhold=plyrpt;
  SHORT usrhold=icshort(usrnum);
  SHORT d[3],dp=0,u[6],up=0,diff[3],dir2,i,axis;

  if (rand()%10==0) {
    plyrpt=who;
    usrnum=plyridx(who);
    muckdoor(who);
    plyrpt=plyhold;
    usrnum=usrhold;
    return;
  }

  plyrpt=who;
  usrnum=plyridx(who);

  if (where != NULL) {
    if (who->room == where || (plyrsee(who,where)
     && pritems(plyrpt->bitems[0])->mode == 1 && plyrpt->itmstat[0] > 0)) {
      plyrpt=plyhold;
      usrnum=usrhold;
      return;
    }
    dir2 = plyrsee(who,where) ? -1 : who->flags2.dir;

    diff[0]= where->ncood - who->room->ncood;
    diff[1]= where->ecood - who->room->ecood;
    diff[2]= where->ucood - who->room->ucood;
  }
  else {
    dir2=who->flags2.dir;

    diff[0] = who->cood[0]-who->room->ncood;
    diff[1] = who->cood[1]-who->room->ecood;
    diff[2] = who->cood[2]-who->room->ucood;
  }

  for (i=0; i < 6; i++) {
    if (i !=dir2 && (ispassi(who->room,i) || (who->room->barrz[i].opntype==DOOR && who->room->barrz[i].opnclos==CLOSED))) {
      axis=i/2;
      if (i%2==1) diff[axis]=-diff[axis];
      if (diff[axis] <= 0) {
        u[up++]=i;
      }
      else {
        d[dp++]=i;
      }
    }
  }
  if (dp != 0) {
    dir2=d[rand()%dp];
  }
  else if (up != 0) {
    dir2=u[rand()%up];
  }
  else if (dir2==-1) dir2=rand()%6;

  if (ispassi(who->room,dir2)) {
    stlcpy(input,"move ",INPSIZ);
    stlcat(input,direct[dir2],INPSIZ);
    dospinq();
  }
  else {
    SHORT sthold = who->room->barrz[dir2].stuck;
    who->room->barrz[dir2].stuck=0;
    stlcpy(input,"open ",INPSIZ);
    stlcat(input,direct[dir2],INPSIZ);
    dospinq();
    who->room->barrz[dir2].stuck=sthold;
  }
  who->flags2.dir = opdir[dir2];

  addmoved(who);
  plyrpt=plyhold;
  usrnum=usrhold;
}


VOID EXPORT chktrack(VOID)
{
  SHORT i;
  SHORT trkmove=0;

  commie.yell=0;

  for (i=0; i < pterms; i++) {
    if (player[i].flags.shtlist) {

      if (player[i].watch == plyrpt) {
        inqtrack(&player[i],plyrpt->room);
      }

      if (player[i].flags2.bloodlust && player[i].flags.commie && plyrsee(&player[i],plyrpt->room)) {
        blastem(&player[i],plyrpt);
        reinforce(plyrpt);
      }
      else if (player[i].state > 2 && player[i].flags2.firedon) {
        blastem(&player[i],plyrpt);
	player[i].flags2.firedon = 0;
      }

      if ((player[i].state==6 || player[i].state==7) && trkmove==0 && moved(&player[i])==0) {
        trkmove=1;
	if (player[i].state==6) {
          inqtrack(&player[i],NULL);
          player[i].MCOUNT++;
        }
	else if (player[i].state==7) {
          inqtrack(&player[i],NULL);
          player[i].MCOUNT++;
        }
        if (player[i].room->broomno==player[i].PARTROOM) {
          addmoved(&player[i]);
        }
      }
    }
  }
}


VOID EXPORT blastem(struct player *blaster,struct player *blastee)
{
  struct player *plyhold=plyrpt;
  SHORT usrhold=icshort(usrnum);

  plyrpt=blaster;
  usrnum=plyridx(blaster);

  if (seeable(blaster->room)==0 || blaster->itmstat[0] <= 0) {
    inqgren();
  }
  else {
    if (commie.yell==0) {
      if (blaster->state==4) {
        stlcpy(input,getmsg(HOLDIT),INPSIZ);
      }
      else {
        stlcpy(input,getmsg(HOLDITB),INPSIZ);
      }
      commie.yell=1;
      dospinq();
    }
    stlcpy(input,"shoot ",INPSIZ);
    stlcat(input,blastee->plyrid,INPSIZ);
    dospinq();
    plyrpt->shots=0;
  }
  plyrpt=plyhold;
  usrnum=usrhold;
}


VOID EXPORT reinforce(struct player *target)
{
  SHORT i,hurthold=hurtin;

  hurtin=target->plyrnum;
  for (i=0; i < pterms; i++) {
    if (player[i].flags.para
     && player[i].flags.shtlist
     && player[i].state < 1
     && player[i].flags.sex != 2) {
      player[i].watch=target;
      writesp(i);
      break;
    }
  }
  hurtin=hurthold;
}


VOID EXPORT inqgren(VOID)
{
  stlcpy(input,"arm 1",INPSIZ);
  dospinq();
  stlcpy(input,"drop 1",INPSIZ);
  dospinq();
  if (plyrpt->bitems[1]==0) {
    plyrpt->bitems[1]=7;
  }
}


SHORT EXPORT moved(struct player *who)
{
  return((who->flags2.moved1 && who->flags2.speed==0) || (who->flags2.moved1 && who->flags2.moved2));
}


VOID EXPORT addmoved(struct player *who)
{
  if (who->flags2.moved1) {
    who->flags2.moved2 = 1;
  }
  else {
    who->flags2.moved1 = 1;
  }
}


VOID EXPORT clearmoved(struct player *who)
{
  who->flags2.moved1 = 0;
  who->flags2.moved2 = 0;
}


VOID EXPORT setdest(struct player *who,struct broom *where)
{
  who->PARTROOM=where->broomno;
  movmem(&where->ncood,who->cood,6);
  who->DESTDIST=(SCHAR)distanci(qsrooms(24,baseroom),qsrooms(25,who->PARTROOM)); // rick 4/18/2023 I casted here to avoid the warning, but it probably should change the player struct. I'm out of spare space.
}


VOID EXPORT setproj(VOID)
{
  struct broom *there;

  there=qsrooms(26,homeroom);

  if (etecount(there)==5) {
    if (ico_name_fnditem(there->bitems,"rocket rifle") >= 0) {
      if (ico_name_fnditem(there->bitems,"rocket ammo") >= 0) {
	project=ico_fnditem("bomb");
      }
      else {
	project=ico_fnditem("rocket ammo");
      }
    }
    else if (project==ico_fnditem("rocket rifle")) {
      project=ico_fnditem("bomb");
    }
    else {
      project=ico_fnditem("rocket rifle");
    }
  }
  else {
    project=ico_fnditem("bomb");
  }
  if (project==ico_fnditem("bomb") && etecount(there)==0) {
    there->descript=0;
    there=gethome();
    there->descript=28;
    homeroom=there->broomno;
  }
}


VOID EXPORT inflog(CHAR *what)
{
  static FILE *ff;

  ff = _fsopen("plxinf.log","at",ICSHARE);
  if (ff != NULL) {
    fprintf(ff,"Entry: ");
    fprintf(ff,"%s\n",what);
    fclose(ff);
  }
}


VOID EXPORT infcount(VOID)
{
  SHORT i;

  comcount = 0;
  workcount = 0;
  livecount = 0;

  for (i=0; i < pterms; i++) {
    if (player[i].flags.para) {
      if (!player[i].flags.shtlist) {
	livecount++;
      }
      else if (player[i].flags.commie) {
	comcount++;
	if (player[i].state > 4) {
	  workcount++;
	}
      }
    }
  }
}


VOID EXPORT pickfight(VOID)
{
  struct player *hostile;

  if (plyrpt->room->roomhdr == plyrpt) {
    plyrpt->watch = plyrpt->plink;
  }
  else {
    plyrpt->watch = plyrpt->room->roomhdr;
  }
  if (plyrpt->watch != NULL) {
    hostile = plyrpt->watch;
    icfmt(input,INPSIZ,"say You really bug me, %s.",hostile->plyrid);
    dospinq();
    icfmt(input,INPSIZ,"kick %s",hostile->plyrid);
    dospinq();
    plyrpt->state = 0;
    if (hostile->flags.shtlist && hostile->state < 1) {
      hostile->watch = plyrpt;
      hostile->state = 1;
      if (hostile->hits < hostile->hmax) {
	hostile->substt = 1;
      }
      else {
	hostile->substt = 0;
      }
    }
  }
}

/*
VOID EXPORT converse(VOID)
{
  SHORT usrhold=usrnum,i;
  struct player *plyhold=plyrpt,*killpt;

  if (hunting) {
    killpt = findname(hatename);
  }

  if (plycount(plyrpt->room) > 1) {
    if (plyrpt->flags2.hunt) {
      if (killpt != NULL && killpt->room == plyrpt->room) {
	sprintf(input,"yell Aieee!  It's %s!",hatename);
	dospinq();
	alert_hunters();
      }
      else {
	sprintf(input,getmsg(HUNTCRY0+rand()%10,hatename);
	dospinq();
	huntanswer();
      }
    }
    else {
      if (rand()%2) {
	sprintf(input,CHATTER0+rand()%20);
	dospinq();
      }
    }
  }
}*/

VOID EXPORT endplxiinq(VOID)
{
}
