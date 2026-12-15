KC_SUBDIRS := $(shell ls -l | grep ^d | awk '{print $$9}')
KC_CUR_SOURCE := $(wildcard *.c)
KC_CUR_OBJS := $(patsubst %.c,%.o,${KC_CUR_SOURCE})

ifeq (${CC}, gcc)
KC_INCLUDE_PATH := -I/usr/local/include/lame/
else
KC_INCLUDE_PATH := -I../../../../../../components/libs/mp3/usr/include/lame/ \
-I../../../../../../components/libs/liquid_dsp/liquid/usr/include/
endif

all: ${KC_SUBDIRS} ${KC_CUR_OBJS}

${KC_SUBDIRS}:ECHO
	make -C ${@}

${KC_CUR_OBJS}:%.o:%.c
	${CC} ${CFLAGS} ${KC_INCLUDE_PATH} -c $^ -o ${KC_ROOTDIR}/${KC_OBJSDIR}/${@}

ECHO:
	@echo ${KC_SUBDIRS}
