# Reproduce V15 even when the filesystem enumerates objects differently.
built := $(wildcard obj/*.o)
baseline := $(shell cat v15-link-order.txt)
ordered := $(filter $(built),$(baseline)) $(sort $(filter-out $(baseline),$(built)))
ifeq (${CC}, gcc)
KC_OUTFLAGS := -pthread -L../../../../components/libs/liquid_dsp/Ne10/build/modules
else
KC_OUTFLAGS := -pthread -L../../../../../../components/libs/alsalib/alsa/usr/lib \
-L../../../../../../components/libs/liquid_dsp/liquid/usr/lib \
-L../../../../../../components/libs/liquid_dsp/Ne10/build/modules \
-L../../../../../../components/libs/iio/iio/usr/lib \
-L../../../../../../components/libs/mp3/usr/lib
endif

${KC_ROOTDIR}/${KC_BINDIR}/${APP}:$(ordered)
	${CC} $(LDFLAGS) ${KC_OUTFLAGS} -o $@ $^ $(LDLIBS) -ldl -lm -lasound  -lliquid -liio \
	-lsndfile -lNE10 -lmp3lame -lrt
