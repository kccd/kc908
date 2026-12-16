KC_SUBDIRS := $(shell ls -l | grep ^d | awk '{print $$9}')
KC_CUR_SOURCE := update.c
ifeq ($(strip $(KC908_RECEIVER_SDK)),)
KC_CUR_SOURCE += tea.c
else
SDK_OBJS := sdk_decoder.o sdk_tea.o
SDK_FLAGS := $(filter-out -std=%,$(CFLAGS)) -std=c++11 -fno-exceptions -fno-rtti -fno-strict-aliasing -I$(KC908_RECEIVER_SDK)
endif
KC_CUR_OBJS := $(patsubst %.c,%.o,${KC_CUR_SOURCE})

all: ${KC_SUBDIRS} ${KC_CUR_OBJS} $(SDK_OBJS)

ifneq ($(strip $(KC908_RECEIVER_SDK)),)
sdk_decoder.o: sdk_decoder.cpp $(KC908_RECEIVER_SDK)/tea.h
	$(CROSS_COMPILE)g++ $(SDK_FLAGS) -c $< -o $(KC_ROOTDIR)/$(KC_OBJSDIR)/$@

sdk_tea.o: $(KC908_RECEIVER_SDK)/tea.cpp $(KC908_RECEIVER_SDK)/tea.h
	$(CROSS_COMPILE)g++ $(SDK_FLAGS) -c $< -o $(KC_ROOTDIR)/$(KC_OBJSDIR)/$@
endif

${KC_SUBDIRS}:ECHO
	make -C ${@}

${KC_CUR_OBJS}:%.o:%.c
	${CC} ${CFLAGS} -iquote "$(if $(PROOT),$(PROOT),$(KC_ROOTDIR)/../../../../..)/components/u-boot/u-boot-plnx-sdr/board/xilinx/zynq" -c $^ -o ${KC_ROOTDIR}/${KC_OBJSDIR}/${@}

ECHO:
	@echo ${KC_SUBDIRS}
