#
#  MakeFile for CPU-R
#
#  (c) 2026 TDolphin
#

include appversion.txt

export APP_DATE = `date +%d.%m.%Y`
export APP_FILE_NAME = CPU-R
export APP_BUILD_COMMIT_HASH = `git rev-parse HEAD`

.PHONY: all cross_aros_x86 cross_aros_x86_64 mui_wrapper build clean.obj clean

all:
	@echo "make cross_aros_x86"
	@echo "make cross_aros_x86_64"

cross_aros_x86: TARGET="cross AROS x86"
cross_aros_x86: SUB_BUILD_PATH=aros/x86
cross_aros_x86: CPPC=i386-aros-g++
cross_aros_x86: CC=i386-aros-gcc
cross_aros_x86: AR=i386-aros-ar
cross_aros_x86: STRIP=i386-aros-strip
cross_aros_x86: OBJDUMP=i386-aros-objdump
cross_aros_x86: AROS_BUILD_SYSROOT=$(AROS_SYSROOT)
cross_aros_x86: AROS_OPT_PATH=/opt/aros
cross_aros_x86: mui_wrapper build
.NOTPARALLEL: cross_aros_x86

cross_aros_x86_64: TARGET="cross AROS x86_64"
cross_aros_x86_64: SUB_BUILD_PATH=aros/x86_64
cross_aros_x86_64: CPPC=x86_64-aros-g++
cross_aros_x86_64: CC=x86_64-aros-gcc
cross_aros_x86_64: AR=x86_64-aros-ar
cross_aros_x86_64: STRIP=x86_64-aros-strip
cross_aros_x86_64: OBJDUMP=x86_64-aros-objdump
cross_aros_x86_64: AROS_BUILD_SYSROOT=$(AROS_64_SYSROOT)
cross_aros_x86_64: AROS_OPT_PATH=/opt/aros64
cross_aros_x86_64: mui_wrapper build
.NOTPARALLEL: cross_aros_x86_64

# Sysroots for the hosted AROS targets. The 32-bit linux-i386 sysroot is
# installed under /opt/aros; x86_64 remains separately configurable.
AROS_SYSROOT ?= /opt/aros/Development
AROS_64_SYSROOT ?= /opt/aros64/Development

build:
	mkdir -p out/$(SUB_BUILD_PATH)
	@echo "# Build for $(TARGET) ..."
	$(MAKE) -f makefile.generic.gcc.mk SUB_BUILD_PATH=$(SUB_BUILD_PATH) \
	AOSCPP_PATH=../../AmigaOS.cpp.wrapper \
	MUICPP_PATH=../../AmigaOS.MUI.cpp.wrapper \
	CPPC=$(CPPC) CC=$(CC) AR=$(AR) STRIP=$(STRIP) OBJDUMP=$(OBJDUMP) \
	MORE_CPP_FLAGS="-std=gnu++17 --sysroot=$(AROS_BUILD_SYSROOT)" \
	MORE_LFLAGS="--sysroot=$(AROS_BUILD_SYSROOT)" \
	MORE_IPATHS="-I$(AROS_OPT_PATH)/gen/buildsdks/private/include" \
	all

mui_wrapper:
	$(MAKE) -C ../../AmigaOS.MUI.cpp.wrapper $(if $(filter aros/x86,$(SUB_BUILD_PATH)),cross_aros_x86,cross_aros_x86_64) $(if $(filter aros/x86,$(SUB_BUILD_PATH)),AROS_SYSROOT,AROS_SYSROOT)=$(AROS_BUILD_SYSROOT)

clean.obj:
	rm -f -R ../../AmigaOS.cpp.wrapper/wrappers/obj/*
	rm -f -R ../../AmigaOS.MUI.cpp.wrapper/components/obj/*
	rm -f -R obj/*

clean: clean.obj
	rm -f -R out/*

rebuild : clean all
