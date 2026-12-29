
#---------------------------------------------------------------------------------------------------------------------
# ECO MORTO - Game Boy Advance
# Capitulo 01: A Familia do Silencio
#---------------------------------------------------------------------------------------------------------------------

TARGET          :=  $(notdir $(CURDIR))
BUILD           :=  build
LIBBUTANO       :=  ../butano
PYTHON          :=  python3

SOURCES         :=  src
INCLUDES        :=  include
DATA            :=
GRAPHICS        :=  graphics
AUDIO           :=  audio
AUDIOBACKEND    :=  maxmod
AUDIOTOOL       :=
DMGAUDIO        :=  dmg_audio
DMGAUDIOBACKEND :=  default

ROMTITLE        :=  ECO MORTO
ROMCODE         :=  ECOM

USERFLAGS       :=
USERCXXFLAGS    :=
USERASFLAGS     :=
USERLDFLAGS     :=
USERLIBDIRS     :=
USERLIBS        :=
DEFAULTLIBS     :=
STACKTRACE      :=
USERBUILD       :=
EXTTOOL         :=

#---------------------------------------------------------------------------------------------------------------------
# Export absolute Butano path
#---------------------------------------------------------------------------------------------------------------------

ifndef LIBBUTANOABS
    export LIBBUTANOABS := $(realpath $(LIBBUTANO))
endif

#---------------------------------------------------------------------------------------------------------------------
# Include Butano main makefile
#---------------------------------------------------------------------------------------------------------------------

include $(LIBBUTANOABS)/butano.mak
