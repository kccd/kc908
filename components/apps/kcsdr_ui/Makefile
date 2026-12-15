ifndef PETALINUX
$(error "Error: PETALINUX environment variable not set.  Change to the root of your PetaLinux install, and source the settings.sh file")
endif

include apps.common.mk

KC_SUBDIRS := $(shell ls -l | grep ^d | awk '{if($$9 != "debug") print $$9}')
KC_ROOTDIR := $(shell pwd)
KC_OBJSDIR := debug/obj
KC_BINDIR := debug/bin
KC_CUR_SOURCE = $(wildcard *.c)
KC_CUR_OBJS = $(patsubst %.c,%.o,$(KC_CUR_SOURCE))
CFLAGS += -std=gnu99  -fno-omit-frame-pointer -Wall -O1 #-std=c99 -Wall -O0
LDFLAGS += -fno-omit-frame-pointer -lpng
KC_OUTFLAGS := -pthread
APP = kcsdr_ui

export CC APP KC_OBJSDIR KC_BINDIR KC_ROOTDIR CFLAGS KC_OUTFLAGS LDFLAGS LDLIBS

all: build install
	
	@echo "*********************"
	@echo "make completed,install to rootfs! ^_^"
	@echo "*********************"

build : ${APPS}

${APP}:${KC_SUBDIRS} ${KC_CUR_OBJS} DEBUG
	@echo "*********************"
	@echo "make completed! ^_^"
	@echo "*********************"

${KC_SUBDIRS}:ECHO
	make -C ${@}

DEBUG: $(KC_SUBDIRS) $(KC_CUR_OBJS) ECHO
	make -C debug
	cp ${KC_BINDIR}/${APP} ${KC_ROOTDIR}

$(KC_CUR_OBJS): | ECHO
$(KC_CUR_OBJS):%.o:%.c
	${CC} ${CFLAGS} -c $^ -o ${KC_ROOTDIR}/${KC_OBJSDIR}/${@}

ECHO:
	@mkdir -p $(KC_ROOTDIR)/$(KC_OBJSDIR) $(KC_ROOTDIR)/$(KC_BINDIR)
	@echo ${KC_SUBDIRS}

clean:
	rm -f ${KC_OBJSDIR}/*.o
	rm -rf ${KC_BINDIR}/*
	rm -f ${APP}

.PHONY: install image

install: $(APP)
	$(TARGETINST) -d $(APP) /bin/$(APP)
	#$(TARGETINST) -d -p 0755 kcsdr_ui /etc/init.d/kcsdr_ui
	#$(TARGETINST) -s /etc/init.d/kcsdr_ui /etc/rc5.d/S99kcsdr_ui

help:
	@echo ""
	@echo "Quick reference for various supported build targets for $(INSTANCE)."
	@echo "----------------------------------------------------"
	@echo "  clean                  clean out build objects"
	@echo "  all                    build $(INSTANCE) and install to rootfs host copy"
	@echo "  build                  build subsystem"
	@echo "  install                install built objects to rootfs host copy"
