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

# CFLAGS += -std=gnu99 -Wall -O0 -g

CFLAGS += -std=gnu99 -Wall -O1 -fno-omit-frame-pointer -rdynamic 
LDFLAGS += -fno-omit-frame-pointer

APP = kcsdr_system

export CC APP KC_OBJSDIR KC_BINDIR KC_ROOTDIR CFLAGS LDFLAGS LDLIBS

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
	sed -i '/^PS[01]:.*getty /{s/^PS[01]:/PS1:/;s/[0-9][0-9]* ttyPS[01]/460800 ttyPS1/;}' "$(TARGETDIR)/etc/inittab"
ifneq ($(strip $(KC908_ENTITLEMENTS_PROVIDER)),)
	$(TARGETINST) -d -p 0755 "$(KC908_ENTITLEMENTS_PROVIDER)" /usr/lib/kc908/entitlements.so
endif
	$(TARGETINST) -d $(APP) /bin/$(APP)
	$(TARGETINST) -d -p 0755 ./netlink /bin/netlink
	$(TARGETINST) -d -p 0755 ./insmod.sh /etc/init.d/insmod.sh
	$(TARGETINST) -s /etc/init.d/insmod.sh /etc/rc5.d/S98insmod.sh


help:
	@echo ""
	@echo "Quick reference for various supported build targets for $(INSTANCE)."
	@echo "----------------------------------------------------"
	@echo "  clean                  clean out build objects"
	@echo "  all                    build $(INSTANCE) and install to rootfs host copy"
	@echo "  build                  build subsystem"
	@echo "  install                install built objects to rootfs host copy"
