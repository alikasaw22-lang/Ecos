# Template mínimo. Se seu template Butano já possui Makefile/butano.mak,
# prefira manter os arquivos do template e copiar src/ e graphics/.
NAME := eco_morto_demo
GAME_TITLE := ECO MORTO
GAME_CODE := EM01
MAKER_CODE := 01
SOURCES := src
GRAPHICS := graphics

include $(DEVKITPRO)/butano/butano.mak
