###############################################################################
#####               This makefile generates PLXINF.DLL                     #####
###############################################################################
!include $(WGDEV)\src\gcrules.mak

!if $(OS) == DOS
!    if $(MODEL) == LARGE
!         error GALFIL not supported in Large Model under DOS!
!    endif
     DLLLIB = $(DLLLIB) $(COMPILER)\lib\mathh.lib
     PRODLL = $(PRODLL) $(DOSEXT)\bc5\lib\fpdmy
!else
     PARSEOPTS = $(PARSEOPTS)
!endif

!if $(OS) == WNT
DLLLIB = $(DLLLIB) wgserver.lib galgsbl.lib galme.lib 
DEFILE = 
PARSEOPTS = $(PARSEOPTS) -I. -DIS30
!endif

!if $(OS) == WG2
DLLLIB = $(DLLLIB) galme.lib wgserver.lib galgsbl.lib $(BORLAND)\lib\mathh.lib ${DOSEXT}\bc4\lib\phapi.lib
PRODLL = $(DOSEXT)\bc4\lib\fpdmy
DEFILE = $(WGLIBDIR)\mathdef.def
PARSEOPTS = $(PARSEOPTS) -I. 
!endif

VIRFILES =

OBJFILES =          \
     ${TEMPDIR}\plxinf.obj \
     ${TEMPDIR}\plxitim.obj \
     ${TEMPDIR}\plxiinq.obj \
     ${TEMPDIR}\plxirco.obj \
     ${TEMPDIR}\plxiico.obj \
     ${TEMPDIR}\plxiutl.obj \
     ${TEMPDIR}\plxicmd.obj \
     ${TEMPDIR}\plxiatt.obj \
     ${TEMPDIR}\plxiout.obj \
     ${TEMPDIR}\plxicom.obj \
     ${TEMPDIR}\plxicmp.obj \
     ${TEMPDIR}\plxicmb.obj \
     ${TEMPDIR}\plxirou.obj \
     ${TEMPDIR}\plxidef.obj \
     ${TEMPDIR}\plxiut2.obj


start:              \
     $(GCBUILD)     \
     plxinf.dll


plxinf.dll:          \
     $(GCBUILD)     \
     $(OBJFILES)    \
     $(DLLLIB)      \
     $(DEFILE)      \
     $(VIRFILES)
     $(LINK) $(LIBCMD) @&&|
$(PRODLL) ${MATHDLL} $(OBJFILES)
$(RUNDIR)\$&
$(RUNDIR)\$&
$(DLLLIB) $(LINKDLL)
$(DEFILE)
|
