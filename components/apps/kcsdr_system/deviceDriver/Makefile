KC_SUBDIRS := $(shell ls -l | grep ^d | awk '{print $$9}')
KC_CUR_SOURCE := $(wildcard *.c)
KC_CUR_OBJS := $(patsubst %.c,%.o,${KC_CUR_SOURCE})
ifeq (${CC}, gcc)
KC_INCLUDE_PATH := 
else
KC_INCLUDE_PATH := -I../../../../../../components/libs/iio/iio/usr/include \
-I../../../../../../components/libs/liquid_dsp/liquid/usr/include/ \
-I../../../../../../components/libs/alsalib/alsa/usr/include/
endif

all: ${KC_SUBDIRS} ${KC_CUR_OBJS}

${KC_SUBDIRS}:ECHO
	make -C ${@}

${KC_CUR_OBJS}:%.o:%.c
	${CC} ${CFLAGS} -c ${KC_INCLUDE_PATH} $^ -o ${KC_ROOTDIR}/${KC_OBJSDIR}/${@}

ECHO:
	@echo ${KC_SUBDIRS}
