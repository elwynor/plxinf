/***************************************************************************
 *   PLXINF.C   V6.1.0                                     INFINITY COMPLEX *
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
 *                                           Steve Neal 8/8/88 and 7/13/92 *    
 *                   WG3.2+                        - R. Hadsall 02/25/2021 *
 *                   MBBS10+                       - R. Hadsall 04/18/2023 *
 *       Rename to "PLXINF" ISV tag, v6.1.0 fixes: Rick Hadsall 12/23/2026 *
 ***************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
/* V10 keeps string literals read-only: btuxmt()/btuxmn() can write into their string. */
#define BTXLIT(fn,chan,lit) do { CHAR btxlit_[] = lit; fn(chan,btxlit_); } while (0)
#include "plxiglb.h"

extern DFAFILE *rmfile,*libfile;
DFAFILE *iplyr;
HMCVFILE inftxt;
FILE **ichelp;

static SHORT started = 0;

static SHORT guests;

static SHORT numplyrs=1;

/* POINTERS IMPORTED FROM PLXITIM */

extern struct ex *exlist;
extern SHORT excount;

extern struct action *actlist;

SHORT infinity(VOID);
VOID infstat(VOID),infhup(VOID),infday(VOID),infidel(CHAR *name),infdn();

SHORT infstt;
SHORT nmodules=0,modcount=0;

struct infmods {
  struct infmodule *mod;
  SHORT modno;
} *infmods=NULL;

struct module plxinf =  {
  "",                  /*  description for main menu     */
  NULL,                /*  user log-on supplement        */
  infinity,            /*  input routine if selected     */
  infstat,             /*  status-input routine          */
  NULL,                /* "injoth" routine               */
  NULL,                /*  logoff routine                */
  infhup,              /*  hang-up routine               */
  infday,              /*  midnight clean-up             */
  infidel,             /*  delete account routine        */
  infdn                /*  system shut-down routine      */
};

#define VERSION "6.1.0" // best guess - steve neal never had a version number in his code, but the headers were all over the map! 6.04 was the Major BBS 6.2 version, so, probably better start.


VOID EXPORT
init__plxinf(VOID)
{
  stzcpy(plxinf.descrp,gmdnam("PLXINF.MDF"),MNMSIZ);
  infstt = icshort(register_module(&plxinf));
  dclvda(INPSIZ);
  startall();
}

VOID EXPORT startall(VOID)
{
  struct pitem blk;
  CHAR path[40];
  SHORT j;

  if (!started) {
    started = 1;
    inftxt=opnmsg("plxinf.mcv");
    setmbk(inftxt);

    shocst(spr("Infinity Complex v%s",VERSION),"(C) Copyright 2026 Elwynor Technologies - www.elwynor.com");


    iplyr=dfaOpen("plxiply.dat",sizeof(struct player), NULL);
    stlcpy(path,stgopt(ROOMPATH),sizeof(path));
    rmfile=dfaOpen(stlcat(path,"plxirms.dat",sizeof(path)),sizeof(struct broom), NULL);
    libfile=dfaOpen("plxilib.dat",sizeof(struct libentry), NULL);
    pterms = icshort(nterms + EXCHAR);
    ico_prepitem();
    prepteam();
    player = (struct player *)alcmem(sizeof(struct player)*(pterms+1));
    setmem(player,sizeof(struct player)*(pterms+1),0);
    preproom();

    exlist=(struct ex *)alcmem(sizeof(struct ex)*EXPLSIZE);
    actlist=(struct action *)alcmem(sizeof(struct action)*MAXACT);

    for (j=0; j < PROTOITM; j++) {
      setmem(&blk,sizeof(blk),0);
      stlcpy(blk.name,getmsg(ITEMNAME+j*6),sizeof(blk.name));
      blk.mode=icshort(numopt(ITEMMODE+j*6,-32000,32000));
      blk.FPU=icschar(numopt(ITEMFPU+j*6,-32000,32000));
      blk.SUSCEP[0]=icschar(numopt(ITEMSUSC+j*6,-32000,32000));
      blk.PARAM=icschar(numopt(ITEMPARA+j*6,-32000,32000));
      blk.FMODE=icschar(numopt(ITEMFMOD+j*6,-32000,32000));
      ico_additem(&blk);
    }
    setmem(&blk,sizeof(blk),0);
    blk.mode = 4;
    stlcpy(blk.name,"plastic explosive",sizeof(blk.name));
    blk.PARAM = 10;
    blk.flags.explo = 1;
    ico_additem(&blk);
    rmtype=(struct rdesc *)alcmem(29*sizeof(struct rdesc));
    for (j=0; j < 29; j++) {
      stlcpy((CHAR *)&rmtype[j],getmsg(RMTYPE0+j),sizeof(struct rdesc));
    }
    dfaSetBlk(rmfile);
    highroom=icshort(numopt(HIGHROOM,0,32000));
    integlevel=icshort(numopt(INTEGLEV,0,32000));
    comroom();
    prepinq();
    initime();
    dfaSetBlk(iplyr);
    if (dfaQueryHI(1)) {
      dfaGetHI(&miscplyr,1);
      numplyrs=miscplyr.plyrnum+1;
    }
    teamsize=icshort(numopt(TEAMSIZE,0,100));
    guests=ynopt(GUESTS);
    gethigh();
    slarea1=qsrooms(1,SLEEPRM)->area[0];
    slarea2=qsrooms(1,SLEEPRM)->area[1];
    newcache();
    manuarea0();
    checkanum(0);
  }
}

  



SHORT EXPORT infinity(VOID)
{
  struct player *who;
  SHORT i;

  setmbk(inftxt);
  dfaSetBlk(iplyr);
  plyrpt=&player[usrnum];
  if (sameas(margv[0],"exit") || sameas(margv[0],"x")) {
    if (plyrpt->flags.para && plyrpt->flags.shtlist==0) {
      if (chksht() == 0) {
        xitroom(plyrpt,getmsg(SLEEPCAP));
        btupmt(usrnum,0);
        subchar(plyrpt);
        addchar(plyrpt);
        prfmsg(AWAYWIYE);
        return(0);
      }
      else {
        prfmsg(ODDLOOK,plyrpt->plyrid,poss[plyrpt->flags.sex]);
        outrest(plyrpt);
        prfmsg(NOPLEASE);
        btupmt(usrnum,0);
        return(0);
      }
    }
    else {
      prfmsg(AWAYWIYE);
      btupmt(usrnum,0);
      return(0);
    }
  }
  switch (usrptr->substt) {
  case 0:
    btupmt(usrnum,'-');
    dfaSetBlk(iplyr);
    prfmsg(CREDITS);
    prfmsg(PLYRULZ);
    outprf(usrnum);
    usrptr->substt=1;
    break;
  case 1:
    if (margc && sameto(margv[0],"rules")) {
      ichelp = (FILE **)vdaptr;
      if ((*ichelp = _fsopen("PLXIHLP.DOC",FOPRA,ICSHARE)) == NULL) {
	      BTXLIT(btuxmt,usrnum,"Can't open the help file for reading.  Please try again.\r");
	      prfmsg(PLYRULZ);
      }
      else {
	      setmem(prfbuf,PFBSIZ-1,0);
	      fread(prfbuf,PFBSIZ-2,1,*ichelp);
	      outprf(usrnum);
	      btuoes(usrnum,1);
	      usrptr->substt=3;
      }
    }
    /*else if (margc && sameto(margv[0],"structs") && haskey("MASTER")) {
      structdebug();
      break;
    }*/
    else if (margc && sameto(margv[0],"play") && hasmkey(INFKEY)) {
      prf("***\r%s has entered the Complex.\r",usaptr->userid);
      outall();
      dfaSetBlk(iplyr);
      for (i=0; i < pterms && strcmp(player[i].plyrid,usaptr->userid) !=0; i++);
      if (i==pterms) {
	      who=NULL;
      }
      else {
	      who=&player[i];
	      if (who->flags.commie) {
	        who->hits = 0;
	        who=NULL;
	      }
      }


      if (plyrpt->flags.para && who != plyrpt) {
	      subchar(plyrpt);
      }
      dfaSetBlk(iplyr);

      if (who != NULL) {
	      if (who != plyrpt) {
	        movechar(who,plyrpt);
	        addchar(who);
	      }
	      unsht(plyrpt);
	      teamcheck();
        plyrpt->flags.para=1;
	      plyrpt->channel=icshort(usrnum);
        prfmsg(SENSES);
        pinvrou();
        usrptr->substt=6;
      }
      else if (dfaAcqEQ(plyrpt,usaptr->userid,0)) {
	      prepent();
	      plyrpt->channel=icshort(usrnum);
        plyrpt->desc = plyrpt->flags.sex ? FDES00 : MDES00;
        pinvrou();
        plyrpt->flags.para=1;
        plyrpt->flags.sleep=0;
        plyrpt->flags.shtlist=0;
        teamcheck();
	      /*if (haskey(syskey)) {
                plyrpt->room = qsrooms(2,1);
                entroom(plyrpt,plyrpt->room,getmsg(APPEAR));
              }
	      else {*/
	        entroom(plyrpt,plyrpt->room,getmsg(OUTTACAP));
	      /*}*/
        usrptr->substt=6;
      }
      else {
	      if (plyrpt->flags.para) {
          subchar(plyrpt);
        }
        initplyr(icshort(usrnum));
        prepex();
	      dfaSetBlk(iplyr);
	      dfaInsert(plyrpt);
	      prepent();
        plyrpt->flags.para=1;
        teamcheck();
        entroom(plyrpt,qsrooms(3,rand()%20+1),getmsg(APPEAR));
        usrptr->substt=6;
      }
      plyrpt->warnno = 0;
    }
    else if (margc && sameto(margv[0],"high score")) {
       highreq();
    }
    else {
      if (!hasmkey(INFKEY)) {
        prfmsg(ONLYPAY);
      }
      prfmsg(PLYRULZ);
      outprf(usrnum);
    }
    break;
  case 2:
    prfmsg(INTROA);
    outprf(usrnum);
    usrptr->substt=3;
    break;
  case 3:
    ichelp = (FILE **)vdaptr;
    fclose(*ichelp);
    usrptr->substt = 1;
    btuoes(usrnum,0);
    btuclo(usrnum);
    BTXLIT(btuxmt,usrnum,"\rHit RETURN to continue...");
    break;
  case 4:
    prfmsg(INTROC);
    prfmsg(PLYRULZ);
    outprf(usrnum);
    usrptr->substt=1;
    break;
  case 5:
    break;
  case 6:
    if (margc) {
      if (margc==1 && *margv[0]=='.') {
	      movmem(vdaptr,input,INPSIZ);
	      parsin();
      }
      else {
	      rstrin();
	      movmem(input,vdaptr,INPSIZ);
	      parsin();
      }
    }
    playinf();
    chktrack();
/*    if (excount) {
      btuinj(usrnum,240);
    }*/
    break;
  }
  return(1);
}


VOID EXPORT infstat(VOID)
{
  if (status==CYCLE+5) {
    setmbk(inftxt);
    exserve();
    if (excount) {
      btuinj(usrnum,CYCLE+5);
    }
    rstmbk();
  }
  else if (status==OUTMT) {
    if (usrptr->substt == 3){
      ichelp = (FILE **)vdaptr;
      setmem(prfbuf,PFBSIZ-1,0);
      fread(prfbuf,PFBSIZ-2,1,*ichelp);
      outprf(usrnum);
      if (feof(*ichelp)) {
	fclose(*ichelp);
	usrptr->substt = 1;
	btuoes(usrnum,0);
	BTXLIT(btuxmt,usrnum,"\rHit RETURN to continue...");
      }
    }
  }
  else {
    dfsthn();
  }
}


VOID EXPORT infhup(VOID)
{
  setmbk(inftxt);

  if (usrptr->state == infstt) {
    if (usrptr->substt == 3) {
      ichelp = (FILE **)vdaptr;
      fclose(*ichelp);
    }
  }
  plyrpt=&player[usrnum];
  if (strcmp(plyrpt->plyrid,usaptr->userid)==0) {
    if (chksht() == 0) {
      xitroom(plyrpt,getmsg(SLEEPCAP));
      subchar(plyrpt);
      addchar(plyrpt);
    }
    else {
      prfmsg(ODDLOOK,plyrpt->plyrid,poss[plyrpt->flags.sex]);
      outroom(plyrpt->room);
    }
  }
  rstmbk();
}


VOID EXPORT infday(VOID)
{
  setmbk(inftxt);
  day=(day==3 ? 0: day+1);
  shocst("Infinity Complex Cleanup Begin",spr("Cleanup for day %d",day));
  cleancorr();
  cleancorr();
  cleancorr();
  shocst("Infinity Complex Cleanup Complete",spr("Cleanup for day %d",day));
  rstmbk();
}


VOID EXPORT infidel(CHAR *name)
{
  SHORT i;
  struct player *who;

  setmbk(inftxt);

  if ((who=findname(name)) != NULL) {
    who->flags.shtlist=0;
    subchar(who);
  }
  dfaSetBlk(iplyr);
  if (dfaAcqEQ(&miscplyr,name,0)) {
    dfaDelete();
    if (miscplyr.team > 0) {
      if (miscplyr.team==miscplyr.plyrnum) {
        for (i=0; i < pterms; i++) {
          if (player[i].flags.para && player[i].team==miscplyr.team) {
            player[i].team=0;
          }
        }
        delteam(miscplyr.team);
      }
      else {
        delmember(miscplyr.team,miscplyr.plyrnum);
      }
    }
  }
  rstmbk();
}


VOID EXPORT infdn(VOID)
{
  SHORT i;

  dfaSetBlk(iplyr);
  setmbk(inftxt);
  for (i=0; i < pterms; i++) {
    if (player[i].flags.para) {
      player[i].flags.shtlist=0;
      subchar(&player[i]);
    }
  }
  dfaClose(iplyr);
  savehigh();
  dfaSetBlk(libfile);
  dfaClose(libfile);
  actdown();
  saveroom();
  dfaClose(rmfile);
}


SHORT EXPORT initplyr(SHORT unum)
{
  struct usracc *uaptr;

  if (unum >= 0) {
    plyrpt=&player[unum];
  }
  else {
    plyrpt=&player[-(unum+1)];
  }

  if (unum >=0 && player[unum].plyrnum) {
    penalty(&player[unum]);

    setmem(plyrpt->bitems,MAXITM*sizeof(SHORT),0);
  }
  else {
    setmem(plyrpt,sizeof(struct player),0);

    if (unum >= 0) {
      uaptr=uacoff(unum);
      stlcpy(plyrpt->plyrid,uaptr->userid,PLYRIDSIZ);
      if (uaptr->sex == 'M') {
        plyrpt->desc=MDES00;
      }
      else {
        plyrpt->desc=FDES00;
      }
      plyrpt->flags.sex = (uaptr->sex == 'M' ? 0 : 1);
      plyrpt->plyrnum=numplyrs++;
    }
    plyrpt->str=icchar(die()+die()+die());
    plyrpt->dex=icchar(die()+die()+die());
    plyrpt->iq=icchar(die()+die()+die());
    plyrpt->con = icchar(die()+die()+die());
    plyrpt->hmax=65-(plyrpt->str+plyrpt->dex+plyrpt->con);
    if (plyrpt->hmax < 25) {
      plyrpt->hmax=25;
    }
    if (plyrpt->str < 7) {
      plyrpt->str=7;
    }
    if (plyrpt->dex < 7) {
      plyrpt->dex=7;
    }
    if (plyrpt->con < 7) {
      plyrpt->con=7;
    }
    plyrpt->seclevel = 0;
    plyrpt->channel=unum;
  }
  plyrpt->hits=plyrpt->hmax;
  plyrpt->flags.protect=1;
  plyrpt->safetime = 6;
  plyrpt->flags.wanted=0;
  plyrpt->sdelay = 0;
  plyrpt->room=qsrooms(4,rand()%20+1);
  return(1);
}


SHORT EXPORT die(VOID)
{
  return(rand()%6 + 1);
}



SHORT EXPORT teamcheck(VOID)
{
  struct broom *where;

  plyrpt->something = 0;

  //if (sameas(usaptr->userid,"Sysop")) { 
  if (haskey("MASTER")) {
    plyrpt->ability.announce = 1;
    plyrpt->ability.warn = 1;
    plyrpt->ability.direct = 1;
    plyrpt->ability.radar = 1;
    plyrpt->ability.annready = 1;
    plyrpt->ability.locate = 1;
    plyrpt->ability.shield = 1;
    plyrpt->ability.integrateb = 1;
    plyrpt->ability.integrater = 1;
    plyrpt->ability.integratea = 1;
    plyrpt->ability.paint = 1;
    plyrpt->ability.telerupt = 1;
    plyrpt->ability.teleon = 1;
    plyrpt->flags.integp = 1;
  }

  if (sameas(teamreq(plyrpt->team)," None")) {
    plyrpt->team=0;
    plyrpt->flags.captain=0;
  }
  if (plyrpt->team != plyrpt->plyrnum && strcmp(teamreq(plyrpt->plyrnum)," None")) {
    delteam(plyrpt->plyrnum);
  }
  if (plyrpt->flags.claims) {
    if (!plyrpt->lroomno || (where=qsrooms(0,plyrpt->lroomno)) == NULL) {
      plyrpt->flags.claims = 0;
    }
    else if (where->descript != 27 && where->descript != 26) {
      plyrpt->flags.claims = 0;
    }
    else if (where->descript == 27 && !plyrpt->team) {
      where->descript = 26;
    }
    else {
      plyrpt->cood[0] = where->ncood;
      plyrpt->cood[1] = where->ecood;
      plyrpt->cood[2] = where->ucood;
    }
  }
  preteam();
  return(1);
}



SHORT EXPORT prepex(VOID)
{
   SHORT i;

   subteam(plyrpt);
   i = plyrpt->room->broomno;
   plyrpt->room=ROOM2PTR(i);
   return(1);
}


SHORT EXPORT prepent(VOID)
{
  SHORT i,mode;
  struct broom hig,*froom();
  extern SHORT nprotoitem;

  dfaSetBlk(rmfile);
  dfaGetHI(&hig,0);

  i = PTR2ROOM(plyrpt->room);
  if (i > hig.broomno || i <= 0) {
    i=1;
  }
  plyrpt->room = froom();
  plyrpt->room = qsrooms(5,i);
  plyrpt->watch = NULL;
  for (i=0; i < MAXITM; i++) {
    if (plyrpt->bitems[i] < 0 || plyrpt->bitems[i] >= nprotoitem) {
      plyrpt->bitems[i] = 0;
    }
    else if ((mode=pritems(plyrpt->bitems[i])->mode) < 0 && mode != -11) { /* BAD */
      plyrpt->bitems[i] = 0;
    }
  }
  return(1);
}


SHORT EXPORT penalty(struct player *who)
{
  SHORT penalty;

  penalty=(who->con + who->str + who->dex + who->hmax + who->req/15 - 46)*15/10;
  if (penalty < 15) {
    return(1);
  }
  if (penalty > 75) {
    penalty=75;
  }

  do {
    if (who->con > 7 || who->dex > 7 || who->str > 7 || who->req > 14 || who->hmax > 25) {
      switch (rand()%5) {

      case 0:
        if (who->hmax > 25) {
          who->hmax--;
          penalty-=HEALREQ;
        }
        break;
      case 1:
        if (who->dex > 7) {
          who->dex--;
          penalty-=DEXREQ;
        }
        break;
      case 2:
        if (who->str > 7) {
          who->str--;
          penalty-=STRREQ;
        }
        break;
      case 3:
        if (who->con > 7) {
          who->con--;
          penalty-=CONREQ;
        }
        break;
      case 4:
        if (who->req >= 15) {
          who->req-=15;
          penalty-=15;
        }
      }
    }
    else {
      penalty=0;
    }
  } while (penalty > 15);
  return(1);
}

SHORT EXPORT
register_inf(struct infmodule *mod)
{
  SHORT modno;

  startall();
  modno = comp_gethandle(mod->descrp);
  inf_addmodule(mod,modno);
  return(modno);
}


SHORT EXPORT inf_addmodule(struct infmodule *mod,SHORT modno)
{
  struct infmods *tmp;

  nmodules++;
  if (infmods == NULL) {
    infmods = (struct infmods *)alcmem(sizeof(struct infmods)*10);
    modcount = 10;
  }

  if (nmodules > modcount) {
    tmp = infmods;
    modcount += 10;
    infmods = (struct infmods *)alcmem(sizeof(struct infmods)*(modcount+10));
    movmem(tmp,infmods,sizeof(struct infmods)*modcount);
    free(tmp);
    modcount += 10;
  }
  infmods[nmodules-1].mod = mod;
  infmods[nmodules-1].modno = modno;
  return(1);
}


VOID EXPORT inf_eventhandler(SHORT modno,struct event *et,SHORT eventno)
{
  SHORT i;

  for (i=0; i < nmodules; i++) {
    if (infmods[i].modno == modno) {
      if (infmods[i].mod->eventhandler != NULL) {
	      (*(infmods[i].mod->eventhandler))(et,eventno);
      }
      break;
    }
  }
}

VOID EXPORT endplxinf(VOID) {}


