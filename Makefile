#
#  Makefile for CPU-R project
#
#  (c) 2026 TDolphin
#

#
# note: for cross compilation requires 'jlha-utils' under linux
#

SUB_PROJECTS = app
APP_DRAWER_NAME = CPU-R

DIST_PATH = dist
DIST_APP_PATH = $(DIST_PATH)/$(APP_DRAWER_NAME)

include app/appversion.txt

help: all

all:
	@echo "make cross_aros_x86 - AROS linux-i386 build (cross compilation on linux)"
	@echo "make cross_aros_x86_64 - AROS x86_64 build (cross compilation on linux)"
	@echo "make cross_aros - AROS linux-i386 and x86_64 (cross compilation on linux)"
	@echo "make clean.obj - remove all obj files"
	@echo "make clean - remove all obj files and executable files"

.PHONY: all cross_aros cross_aros_x86 cross_aros_x86_64 rebuild_cross_aros_x86 rebuild_cross_aros_x86_64 \
	sub_projects_build build_dist build_dist_exe clean.obj clean

cross_aros_x86:
	$(MAKE) sub_projects_build BUILD_TARGET=cross_aros_x86
	$(MAKE) AROS_SUB_BUILD_PATH=aros/x86 build_dist

cross_aros_x86_64:
	$(MAKE) sub_projects_build BUILD_TARGET=cross_aros_x86_64
	$(MAKE) AROS_SUB_BUILD_PATH=aros/x86_64 build_dist

cross_aros:
	$(MAKE) sub_projects_build BUILD_TARGET=cross_aros_x86
	$(MAKE) sub_projects_build BUILD_TARGET=cross_aros_x86_64
	$(MAKE) build_dist_exe
	$(MAKE) build_dist_copy_assets
	$(MAKE) build_dist_pack

sub_projects_build:
	@echo "------------------------------------------------"
	@date
	@for dir in $(SUB_PROJECTS); do \
		$(MAKE) $(BUILD_TARGET) -C $$dir; \
	done
	@date
	@echo "------------------------------------------------"

build_dist:
	mkdir -p $(DIST_APP_PATH)
	@for dir in $(SUB_PROJECTS); do \
		echo "copy ... " $$dir/out/$(AROS_SUB_BUILD_PATH)/"*" $(DIST_APP_PATH); \
		cp -R $$dir/out/$(AROS_SUB_BUILD_PATH)/* $(DIST_APP_PATH); \
	done
	cp data/icons/CPU-R.info $(DIST_APP_PATH)
	$(MAKE) build_dist_copy_assets
	$(MAKE) build_dist_pack

build_dist_exe:
	mkdir -p $(DIST_APP_PATH)
	cp app/out/aros/x86/$(APP_DRAWER_NAME) $(DIST_APP_PATH)/$(APP_DRAWER_NAME).i386
	cp app/out/aros/x86_64/$(APP_DRAWER_NAME) $(DIST_APP_PATH)/$(APP_DRAWER_NAME).x86_64
	cp data/icons/CPU-R.info $(DIST_APP_PATH)/$(APP_DRAWER_NAME).i386.info
	cp data/icons/CPU-R.info $(DIST_APP_PATH)/$(APP_DRAWER_NAME).x86_64.info

build_dist_copy_assets:
	mkdir -p $(DIST_APP_PATH)/images
	cp -r data/images/* $(DIST_APP_PATH)/images
	cp docs/header.readme $(DIST_APP_PATH)/CPU-R.readme
	sed -i "s/%VERSION%/$(APP_VERSION)/g" $(DIST_APP_PATH)/CPU-R.readme
	fold -w78 -s docs/CPU-R.readme >> $(DIST_APP_PATH)/CPU-R.readme
	cp data/icons/CPU-R.drawer.info $(DIST_PATH)/CPU-R.info
	cp data/icons/CPU-R.readme.info $(DIST_APP_PATH)
	cp LICENSE $(DIST_APP_PATH)
	cp data/icons/LICENSE.info $(DIST_APP_PATH)
	rm -f $(DIST_APP_PATH)/$(APP_DRAWER_NAME)_*

build_dist_pack:
	cd $(DIST_PATH); lha a $(APP_DRAWER_NAME).lha $(APP_DRAWER_NAME) $(APP_DRAWER_NAME).info

clean.obj:
	@for dir in $(SUB_PROJECTS); do \
		$(MAKE) clean.obj -C $$dir; \
	done

clean: clean.obj
	rm -f -R $(DIST_PATH)/*
	@for dir in $(SUB_PROJECTS); do \
		$(MAKE) clean -C $$dir; \
	done

rebuild_cross_aros_x86:
	$(MAKE) clean
	$(MAKE) cross_aros_x86

rebuild_cross_aros_x86_64:
	$(MAKE) clean
	$(MAKE) cross_aros_x86_64

AOSCPP_PATH ?= ../AmigaOS.cpp.wrapper
MUICPP_PATH ?= ../AmigaOS.MUI.cpp.wrapper

check:
	cppcheck --enable=all --inconclusive \
		--suppress=missingInclude --suppress=missingIncludeSystem \
		--suppress=*:$(AOSCPP_PATH)/wrappers/* \
		--suppress=*:$(MUICPP_PATH)/* \
		--suppress=*:/gg/os-include/* \
		--suppress=unusedFunction:app/src/AppContext.cpp \
		--suppress=functionStatic:app/src/AppContext.hpp \
		--suppress=useStlAlgorithm:app/src/Components/Tabs/OSTab.cpp \
		-I app/src \
		-I $(AOSCPP_PATH)/wrappers/src \
		-I $(MUICPP_PATH)/wrappers/src \
		-I $(MUICPP_PATH)/components/src \
		-I /gg/os-include \
		-D__AROS__ \
		app/src

.NOTPARALLEL: build_dist