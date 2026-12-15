# Reproduce V15 even when the filesystem enumerates objects differently.
built := $(wildcard obj/*.o)
baseline := $(shell cat v15-link-order.txt)
ordered := $(filter $(built),$(baseline)) $(sort $(filter-out $(baseline),$(built)))

KC_OUTFLAGS := -pthread -L../../../../../../components/libs/liquid_dsp/liquid/usr/lib


${KC_ROOTDIR}/${KC_BINDIR}/${APP}:$(ordered)
	${CC} $(LDFLAGS) ${KC_OUTFLAGS} -o $@ $^ $(LDLIBS) -ldl -lm -lliquid
