KC_SUBDIRS := $(shell ls -l | grep ^d | awk '{print $$9}')
KC_CUR_SOURCE := $(wildcard *.c)
KC_CUR_OBJS := $(patsubst %.c,%.o,${KC_CUR_SOURCE})

all: ${KC_SUBDIRS} ${KC_CUR_OBJS}

${KC_SUBDIRS}:ECHO
	make -C ${@}

${KC_CUR_OBJS}:%.o:%.c
	${CC} ${CFLAGS} -I ../../../ -c  $^ -o ${KC_ROOTDIR}/${KC_OBJSDIR}/${@}

ECHO:
	@echo ${KC_SUBDIRS}
