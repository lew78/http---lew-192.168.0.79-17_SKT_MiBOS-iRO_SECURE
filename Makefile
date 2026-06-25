# ------------------------------------------------------------------------
# ------------------------------------------------------------------------
#                                 Arbiter
# ------------------------------------------------------------------------
# ------------------------------------------------------------------------

# Version & Code for Download File
VERSION:=000000

# Project
PROJECT_NAME:=iro
MANUFACTURE_CODE:=TL
REPEATER_CODE:=IDR
FW_HEADER_CODE:=IRO-AR-APP
FW_BIN_EXT:=RSM

# Build Date
CURRUNT_DATE := $(shell date +"%Y_%m_%d")
CURRUNT_TIME := $(shell date +"%H_%M")

# Directory
TOPDIR := $(shell /bin/pwd)
DIR_APP_BIN:=$(TOPDIR)/bin
DIR_ROOTFS_BIN:=$(TOPDIR)/bin_rootfs
DIR_APP_IMG:=$(TOPDIR)/bin/jffs2
DIR_SHARE:=/tftpboot


# =======================================================================
# Tool Chain
# uclibc # eglibc # glibc # sourcery # linaro
# =======================================================================

CROSS_COMPILE_TYPE=uclibc

# =======================================================================

ifeq "$(CROSS_COMPILE_TYPE)" "uclibc"
    TOOLCHAIN_PREPIX=arm-buildroot-linux-uclibcgnueabi
    TOOLCHAIN_PREPIX_SYSROOT=arm-buildroot-linux-uclibcgnueabi
else ifeq "$(CROSS_COMPILE_TYPE)" "eglibc"
    TOOLCHAIN_PREPIX=arm-buildroot-linux-gnueabi
    TOOLCHAIN_PREPIX_SYSROOT=arm-buildroot-linux-gnueabi
else ifeq "$(CROSS_COMPILE_TYPE)" "glibc"
    TOOLCHAIN_PREPIX=arm-buildroot-linux-gnueabi
    TOOLCHAIN_PREPIX_SYSROOT=arm-buildroot-linux-gnueabi
else ifeq "$(CROSS_COMPILE_TYPE)" "sourcery"
    TOOLCHAIN_PREPIX=arm-none-linux-gnueabi
    TOOLCHAIN_PREPIX_SYSROOT=arm-buildroot-linux-gnueabi
else ifeq "$(CROSS_COMPILE_TYPE)" "linaro"
	TOOLCHAIN_PREPIX=arm-linux-gnueabihf
	TOOLCHAIN_PREPIX_SYSROOT=arm-buildroot-linux-gnueabihf
endif

TOOLCHAIN_PATH=/usr/local/arm/toolchain/tk-$(CROSS_COMPILE_TYPE)/usr

CROSS_COMPILE=$(TOOLCHAIN_PATH)/bin/$(TOOLCHAIN_PREPIX)-
CROSS_COMPILE_BIN_PATH=$(TOOLCHAIN_PATH)/bin
CROSS_COMPILE_SBIN_PATH=$(TOOLCHAIN_PATH)/sbin
CROSS_COMPILE_HOST_LIB_PATH=$(TOOLCHAIN_PATH)/lib

CROSS_COMPILE_LIB_PATH1=$(TOOLCHAIN_PATH)/$(TOOLCHAIN_PREPIX_SYSROOT)/sysroot/lib
CROSS_COMPILE_LIB_PATH2=$(TOOLCHAIN_PATH)/$(TOOLCHAIN_PREPIX_SYSROOT)/sysroot/usr/lib
CROSS_COMPILE_INCPATH=$(TOOLCHAIN_PATH)/$(TOOLCHAIN_PREPIX_SYSROOT)/usr/include

CC:=$(CROSS_COMPILE)gcc
STRIP:=$(CROSS_COMPILE)strip


# =======================================================================
# Compiler Options
# =======================================================================
# APP Directory
DIR_INCLUDE:=$(TOPDIR)/include
DIR_INCLUDE_AGENT:=$(TOPDIR)/agent/include
DIR_INCLUDE_AGENT_INFO:=$(TOPDIR)/agent/include/info

DIR_AGENT:=agent
DIR_FOUNDATION:=agent/foundation
DIR_AGENT_LIB:=agent/agent_lib
DIR_TRANSPORT:=transport
DIR_TRANSPORT_NET:=transport/network
DIR_TRANSPORT_SERIAL:=transport/serial
DIR_FRAMEWORK:=framework
DIR_DEVICE:=$(DIR_FRAMEWORK)/device
DIR_MANAGER:=manager

# Library Path
ifeq ($(strip $(LD_LIBRARY_PATH)),)
LD_LIBRARY_PATH:=$(CROSS_COMPILE_HOST_LIB_PATH)
else
LD_LIBRARY_PATH:=$(CROSS_COMPILE_HOST_LIB_PATH):$(LD_LIBRARY_PATH)
endif
export LD_LIBRARY_PATH

# Debug
DEBUG_OPT?=

# Dependency File
DEPEND_PATH=$(TOPDIR)/depend

# cflags & ldflags
ifeq "$(DEBUG_OPT)" "gdb"
CFLAGS+= -g
else
DEBUG_OPT=
CFLAGS+= -O2
endif
CFLAGS+= -I$(DIR_INCLUDE)
CFLAGS+= -I$(DIR_INCLUDE_AGENT)
CFLAGS+= -I$(DIR_INCLUDE_AGENT_INFO)
CFLAGS+= -DAPP_VERSION='"$(VERSION)"'
CFLAGS+= -DPRJ_NAME='"$(PROJECT_NAME)"'
CFLAGS+= -Wall

LDFLAGS+= -L $(CROSS_COMPILE_LIB_PATH1)
LDFLAGS+= -L $(CROSS_COMPILE_LIB_PATH2)
LDFLAGS+= -lpthread -lrt -lcrypt -lm

# Local Path export
export PATH:=$(PATH):.

# =======================================================================
# Output Information
# =======================================================================
# Application
APPLICATION_NAME=arbiter
APPFS=appfs_$(PROJECT_NAME).jffs2

FW_BIN_NAME=$(MANUFACTURE_CODE)$(REPEATER_CODE)$(VERSION).$(FW_BIN_EXT)
APP_SHARE_DIR=$(DIR_SHARE)/$(PROJECT_NAME)
APPFS_SHARE=$(APP_SHARE_DIR)/$(APPFS)
FW_BIN=$(DIR_APP_BIN)/$(FW_BIN_NAME)
FW_BIN_SHARE=$(APP_SHARE_DIR)/$(FW_BIN_NAME)

# =======================================================================
# obj
# =======================================================================
# ------------------------
# Agent
AGENT_SRC_ALL=

AGENT_FOUNDATION_SRC=

AGENT_AGENT_LIB_SRC=libprotocol.c \
					libsystem.c \
					libdownload.c \
					libdatetime.c \
					libdatabase.c \
                                        libvfd.c \
                                        libfft.c

AGENT_FW_SRC=	agent.c \
				agent_interface.c

AGENT_SNMP_LIB_SRC=

AGENT_SRC=	addon_digital.c \
			addon_rcu.c \
			alarm.c \
			amp_mimo.c \
			amp_siso.c \
			iro_dig_mimo.c \
			psu.c \
			gui.c \
			odu.c \
			qro_digital.c \
			qro_rcu.c \
			system.c \
			upnode.c \
			vfd.c \
                        compress_download.c

AGENT_SRC_ALL+= $(addprefix $(DIR_FOUNDATION)/, $(AGENT_FOUNDATION_SRC))
AGENT_SRC_ALL+= $(addprefix $(DIR_AGENT_LIB)/, $(AGENT_AGENT_LIB_SRC))
AGENT_SRC_ALL+= $(addprefix $(DIR_AGENT)/, $(AGENT_FW_SRC))
AGENT_SRC_ALL+= $(addprefix $(DIR_AGENT)/, $(AGENT_SRC))
AGENT_OBJ= $(addprefix $(TOPDIR)/,$(AGENT_SRC_ALL:.c=.o))

# ------------------------
# Transport DIR
TRANSPORT_SRC_ALL=
TRANSPORT_SRC=transport.c

TRANSPORT_SRC_ALL+= $(addprefix $(DIR_TRANSPORT)/, $(TRANSPORT_SRC))
TRANSPORT_OBJ= $(addprefix $(TOPDIR)/,$(TRANSPORT_SRC_ALL:.c=.o))

# ------------------------
# Transport Network DIR
NET_SRC_ALL=
NET_SRC=udp.c udp_io.c udp_debug.c tcp.c tcp_io.c

NET_SRC_ALL+= $(addprefix $(DIR_TRANSPORT_NET)/, $(NET_SRC))
NET_OBJ = $(addprefix $(TOPDIR)/,$(NET_SRC_ALL:.c=.o))

# ------------------------
# Transport Serail DIR
SERIAL_SRC_ALL=
SERIAL_SRC=	serial.c \
			serial_io.c

SERIAL_SRC_ALL+= $(addprefix $(DIR_TRANSPORT_SERIAL)/, $(SERIAL_SRC))
SERIAL_OBJ = $(addprefix $(TOPDIR)/,$(SERIAL_SRC_ALL:.c=.o))

# ------------------------
# Framework DIR
FRAMEWORK_SRC_ALL=
FRAMEWORK_SRC=	core_conf.c \
				framework.c \
				framework_conf.c \
				libsemaphore.c \
				util.c \
				queue.c \
				node_table.c \
				command.c \
				netconf.c \
				hash.c \
				update.c \
				debug.c

FRAMEWORK_SRC_DEBUG= 

OBJ_CLEAN=
OBJ_CLEAN_ALL= $(addprefix $(DIR_FRAMEWORK)/, $(FRAMEWORK_SRC_DEBUG))
OBJ_CLEAN+= $(addprefix $(TOPDIR)/,$(OBJ_CLEAN_ALL:.c=.o))

FRAMEWORK_SRC_ALL+= $(addprefix $(DIR_FRAMEWORK)/, $(FRAMEWORK_SRC))
FRAMEWORK_OBJ= $(addprefix $(TOPDIR)/,$(FRAMEWORK_SRC_ALL:.c=.o))

# ------------------------
# Manager DIR
MANAGER_SRC_ALL=
MANAGER_SRC=main.c

MANAGER_SRC_ALL+= $(addprefix $(DIR_MANAGER)/, $(MANAGER_SRC))
MANAGER_OBJ= $(addprefix $(TOPDIR)/,$(MANAGER_SRC_ALL:.c=.o))

# ------------------------
# DEVICE DIR
DEVICE_SRC_ALL=
DEVICE_SRC=	spi.c \
			adc.c \
			gpio.c \
			at24.c \
			gpio_expander.c \
			rtc.c \
			netmon.c

DEVICE_SRC_ALL+= $(addprefix $(DIR_DEVICE)/, $(DEVICE_SRC))
DEVICE_OBJ= $(addprefix $(TOPDIR)/,$(DEVICE_SRC_ALL:.c=.o))

# ------------------------
# All Object Files
ALL_OBJ=$(AGENT_OBJ) $(TRANSPORT_OBJ) $(NET_OBJ) $(SERIAL_OBJ) $(FRAMEWORK_OBJ) $(MANAGER_OBJ) $(DEVICE_OBJ)
OBJ_CLEAN+= $(ALL_OBJ)

# =======================================================================
# Target
# =======================================================================
all: $(APPLICATION_NAME)
	@$(MAKE) make_fs

$(APPLICATION_NAME):$(ALL_OBJ)
	# build sources of arbiter
	@mkdir -p $(DIR_APP_BIN)
	@rm -rf $(DIR_APP_BIN)/$(APPLICATION_NAME)
	$(CC) $(CFLAGS) $(ALL_OBJ) -o $(DIR_APP_BIN)/$(APPLICATION_NAME) $(LDFLAGS)
ifeq "$(DEBUG_OPT)" ""
	$(STRIP) $(DIR_APP_BIN)/$(APPLICATION_NAME)
endif

	@echo "============================================================================"
	@echo " Build Result :" $(DIR_APP_BIN)/$(APPLICATION_NAME)
	@echo "============================================================================"
	@echo " "

%.o:%.c
	@if ! [ -d $(DEPEND_PATH) ] ; then mkdir -p $(DEPEND_PATH); fi;
	$(CC) $(CFLAGS) -o $@ -c $<
	$(CC) -MM $(CFLAGS) $*.c > $*.d
	@mv -f $*.d $(DEPEND_PATH)/$(notdir $*).d.tmp
	@sed -e 's|.*:|$*.o:|' < $(DEPEND_PATH)/$(notdir $*).d.tmp > $(DEPEND_PATH)/$(notdir $*).d
	@sed -e 's/.*://' -e 's/\\$$//' < $(DEPEND_PATH)/$(notdir $*).d.tmp | fmt -1 | \
	  sed -e 's/^ *//' -e 's/$$/:/' >> $(DEPEND_PATH)/$(notdir $*).d
	@rm -f $(DEPEND_PATH)/$(notdir $*).d.tmp

-include $(addprefix $(DEPEND_PATH)/,$(notdir $(ALL_OBJ:.o=.d)))

make_fs: $(APPLICATION_NAME)
	@mkdir -p $(DIR_APP_IMG)
	@rm -rf $(DIR_APP_IMG)/*
	@rm -f $(DIR_APP_BIN)/${APPFS}
	@rm -f $(DIR_APP_BIN)/mkfs_${APPFS}
	@rm -f $(FW_BIN)

	@touch $(DIR_APP_IMG)/buildtime_$(CURRUNT_DATE)_$(CURRUNT_TIME)

	@touch $(DIR_APP_IMG)/version
	@chmod 666 $(DIR_APP_IMG)/version
	@echo -n $(VERSION) > $(DIR_APP_IMG)/version

	@cp -f $(DIR_APP_BIN)/$(APPLICATION_NAME) $(DIR_APP_IMG)
	@cp -f $(DIR_ROOTFS_BIN)/* $(DIR_APP_IMG)

	# Make File System
	@if PATH=./:${CROSS_COMPILE_BIN_PATH}:${CROSS_COMPILE_SBIN_PATH}:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin \
			${CROSS_COMPILE_SBIN_PATH}/mkfs.jffs2 \
			-r $(DIR_APP_IMG) \
			-o $(DIR_APP_BIN)/mkfs_${APPFS} \
			-e 0x20000 -s 0x800 -n -q ; then \
		echo "\nThe mkfs.jffs2 has just made a image." ; \
		${CROSS_COMPILE_SBIN_PATH}/sumtool \
			-i $(DIR_APP_BIN)/mkfs_${APPFS} \
			-o $(DIR_APP_BIN)/${APPFS} -e 0x20000 -p -n ; \
		echo "The sumtool has just made a image. \n" ; \
	else \
		echo "\nFailed to create a image file !! \n" ; \
		exit 1; \
	fi

	@echo -n $(FW_HEADER_CODE) > $(FW_BIN)
	@cat $(DIR_APP_BIN)/$(APPFS) >> $(FW_BIN)
	@if mkdir -p $(APP_SHARE_DIR) >/dev/null 2>&1 && \
		cp -f $(DIR_APP_BIN)/$(APPLICATION_NAME) $(APP_SHARE_DIR)/$(APPLICATION_NAME) && \
		cp -f $(DIR_APP_BIN)/$(APPFS) $(APPFS_SHARE) && \
		cp -f $(FW_BIN) $(FW_BIN_SHARE) ; then \
		echo " Share copy complete :" $(APP_SHARE_DIR) ; \
	else \
		echo " Skip share copy: cannot access" $(APP_SHARE_DIR) ; \
	fi

	@echo "============================================================================"
	@echo " APP File ( Local    ) :" $(DIR_APP_BIN)/$(APPFS)
	@echo " APP File ( Download ) :" $(FW_BIN)
	@echo "============================================================================"
	@echo " "

arbiter_share: $(APPLICATION_NAME)
# Build and copy a binary of arbiter to share directory
ifeq "$(DEBUG_OPT)" ""
	$(STRIP) $(DIR_APP_BIN)/*
endif
	@make share_copy

share_copy:
ifeq "$(DEBUG_OPT)" ""
	$(STRIP) $(DIR_APP_BIN)/$(APPLICATION_NAME)
endif
	@if mkdir -p $(APP_SHARE_DIR) >/dev/null 2>&1 && \
		cp $(DIR_APP_BIN)/$(APPLICATION_NAME) $(APP_SHARE_DIR)/ ; then \
		echo "======================================================" ; \
		echo "    Copy " $(APPLICATION_NAME) "to" $(APP_SHARE_DIR)/ ; \
		echo "======================================================" ; \
		echo " " ; \
	else \
		echo "Skip share copy: cannot access" $(APP_SHARE_DIR) ; \
	fi

clean:
	@rm -rf $(OBJ_CLEAN) $(DEPEND_PATH)
	@rm -rf $(DIR_APP_BIN)/*
	@echo " "
	@echo "============================================================================"
	@echo " All Clean Complete..."
	@echo "============================================================================"
	@echo " "

clean_share:
	@rm -f $(APPFS_SHARE) $(APP_SHARE_DIR)/${APPLICATION_NAME} $(FW_BIN_SHARE) 2>/dev/null || \
		sudo rm -f $(APPFS_SHARE) $(APP_SHARE_DIR)/${APPLICATION_NAME} $(FW_BIN_SHARE)
	@echo "======================================================"
	@echo " Remove all application file system at" $(APP_SHARE_DIR)
	@echo "======================================================"
	@echo " "

file_chmod:
	$(shell sudo find ./* -type f -exec chmod 644 {} +)
	$(shell sudo find ./* -type d -exec chmod 755 {} +)
	$(shell chmod 755 c m mw gdb)
