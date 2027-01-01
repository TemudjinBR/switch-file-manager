# Switch File Manager — build sem alterações nos fontes
.SUFFIXES:
ifeq ($(strip $(DEVKITPRO)),)
$(error "Defina DEVKITPRO no ambiente.")
endif

TOPDIR ?= $(CURDIR)
include $(DEVKITPRO)/libnx/switch_rules

TARGET := SwitchFileManager
BUILD := build
SOURCES := src/app src/core src/ui src/storage src/storage/rofs src/cloud src/network src/archives src/diagnostics src/security src/store src/updates third_party/miniz third_party/qrcodegen third_party/lzma third_party/bzip2 \
           src/install third_party/tinwoo/source/install third_party/tinwoo/source/nx third_party/tinwoo/source/nx/ipc \
           third_party/tinwoo/source/data third_party/tinwoo/source/util third_party/usbcomms \
           third_party/libusbhsfs/source third_party/libusbhsfs/source/fatfs third_party/libusbhsfs/source/sxos
DATA := data
INCLUDES := include include/archives third_party/miniz third_party/qrcodegen third_party/stb \
            include/install_compat third_party/tinwoo/include third_party/tinwoo/include/util \
            third_party/usbcomms third_party/libusbhsfs/include

APP_TITLE := Switch File Manager
APP_AUTHOR := TemudjinBR
override APP_VERSION := $(shell python3 $(TOPDIR)/scripts/version.py)
ifeq ($(strip $(APP_VERSION)),)
$(error VERSION inválido ou indisponível)
endif

ARCH := -march=armv8-a+crc+crypto -mtune=cortex-a57 -mtp=soft -fPIE
CFLAGS := -g -Wall -O2 -ffunction-sections $(ARCH) $(DEFINES)
CFLAGS += $(INCLUDE) -D__SWITCH__ -DSFM_7Z_FOLDER_HOOK -DBZ_NO_STDIO
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions -std=gnu++17
ASFLAGS := -g $(ARCH)
LDFLAGS = -specs=$(DEVKITPRO)/libnx/switch.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map)
LIBS := -lcurl -lz -lzstd -lmbedcrypto -lnx
export SFM_UNRAR_DIR
ifneq ($(strip $(SFM_UNRAR_DIR)),)
RAR_ARCHIVE := $(SFM_UNRAR_DIR)/libunrar.a
CFLAGS += -DSFM_WITH_RAR
# CXXFLAGS já foi copiado de CFLAGS acima (:=): o C++ precisa da flag também.
CXXFLAGS += -DSFM_WITH_RAR
INCLUDES += $(SFM_UNRAR_DIR)
LIBS := $(SFM_UNRAR_DIR)/libunrar.a -lcurl -lz -lzstd -lmbedcrypto -lnx
endif
LIBDIRS := $(PORTLIBS) $(LIBNX)

ifneq ($(BUILD),$(notdir $(CURDIR)))
export OUTPUT := $(CURDIR)/$(TARGET)
export TOPDIR := $(CURDIR)
export VPATH := $(foreach dir,$(SOURCES),$(CURDIR)/$(dir))
export DEPSDIR := $(CURDIR)/$(BUILD)
CFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.c)))
CPPFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.cpp)))
ifeq ($(strip $(SFM_UNRAR_DIR)),)
CPPFILES := $(filter-out rar_preflight.cpp rar_extract.cpp,$(CPPFILES))
endif
ifneq ($(words $(CPPFILES) $(CFILES)),$(words $(sort $(CPPFILES) $(CFILES))))
$(error Nomes de fontes duplicados entre módulos; use nomes únicos.)
endif
SFILES := $(foreach dir,$(SOURCES),$(notdir $(wildcard $(dir)/*.s)))
ifeq ($(strip $(CPPFILES)),)
export LD := $(CC)
else
export LD := $(CXX)
endif
export OFILES := $(CPPFILES:.cpp=.o) $(CFILES:.c=.o) $(SFILES:.s=.o)
export INCLUDE := $(foreach dir,$(INCLUDES),-I$(abspath $(dir))) \
                  $(foreach dir,$(LIBDIRS),-I$(dir)/include) \
                  -I$(CURDIR)/$(BUILD)/generated
export LIBPATHS := $(foreach dir,$(LIBDIRS),-L$(dir)/lib)
export APP_ICON := $(if $(wildcard $(CURDIR)/assets/icon.jpg),$(CURDIR)/assets/icon.jpg,$(DEVKITPRO)/libnx/default_icon.jpg)
export NROFLAGS += --icon=$(APP_ICON) --nacp=$(CURDIR)/$(TARGET).nacp

.PHONY: $(BUILD) clean all
all: $(BUILD)
ifeq ($(TARGET),SwitchFileManager)
	@$(MAKE) --no-print-directory TARGET=SfmUpdateHelper BUILD=build-helper SOURCES="tools/updater src/updates src/core src/network src/security src/diagnostics src/cloud" CPPFILES="updater_main.cpp update_core.cpp logger.cpp" CFILES="" INCLUDES="include build/generated" APP_TITLE="Atualizador do Switch File Manager"
endif
$(BUILD):
	@python3 $(CURDIR)/scripts/prepare.py
	@[ -d $@ ] || mkdir -p $@
	@$(MAKE) --no-print-directory -C $(BUILD) -f $(CURDIR)/Makefile
clean:
	@rm -fr $(BUILD) $(TARGET).nro $(TARGET).nacp $(TARGET).elf build-helper SfmUpdateHelper.nro SfmUpdateHelper.nacp SfmUpdateHelper.elf
else
.PHONY: all
DEPENDS := $(OFILES:.o=.d)
# Motor de instalação de jogos (Tinfoil/TinWoo) usa exceções e RTTI; fica isolado
# nestes objetos e src/install/game_install.cpp converte tudo em resultado simples.
INSTALL_ENGINE_OFILES := game_install.o install_crypto.o sdmc_package.o remote_package.o install.o install_nsp.o \
    install_xci.o nsp.o xci.o simple_filesystem.o ncm.o content_meta.o nca_writer.o fs.o \
    buffered_placeholder_writer.o byte_buffer.o byte_stream.o title_util.o file_util.o
# libnx atual não define mais PACKED, usado pelos cabeçalhos importados.
$(INSTALL_ENGINE_OFILES): CXXFLAGS += -fexceptions -frtti -include $(TOPDIR)/include/install_compat/packed_compat.h
es.o ns_ext.o: CFLAGS += -include $(TOPDIR)/include/install_compat/packed_compat.h
# LZMA SDK (7z e ZIP com senha): cabeçalhos só para quem usa, sem sombrear outros nomes.
zipx.o sevenz.o: CXXFLAGS += -I$(TOPDIR)/third_party/lzma -I$(TOPDIR)/third_party/bzip2
# libusbhsfs (versão ISC: FAT/exFAT), com as opções do próprio projeto.
USBHSFS_OFILES := usbhsfs_drive.o usbhsfs_log.o usbhsfs_manager.o usbhsfs_mount.o usbhsfs_request.o \
    usbhsfs_scsi.o usbhsfs_utils.o diskio.o ff.o ff_dev.o ffsystem.o ffunicode.o usbfs.o usbfs_dev.o
# EXT/NTFS só leitura: leitor próprio do SFM (src/storage/rofs, MIT) ligado à
# libusbhsfs ISC por SFM_ROFS; nenhuma parte GPL entra no build.
USBHSFS_OFILES += rofs_dev.o
$(USBHSFS_OFILES): CFLAGS += -std=c23 -D_GNU_SOURCE -DLIB_TITLE=\"libusbhsfs\" -DBUILD_TIMESTAMP=\"SFM\" -Wno-implicit-fallthrough -Wno-unused-function \
    -DSFM_ROFS -I$(TOPDIR)/src/storage/rofs -I$(TOPDIR)/third_party/libusbhsfs/source
all: $(OUTPUT).nro
$(OUTPUT).nro: $(OUTPUT).elf $(OUTPUT).nacp
$(OUTPUT).elf: $(OFILES) $(RAR_ARCHIVE)
.PHONY: FORCE_NACP
# Conferir o conteúdo em todo build também cobre arquivos copiados com timestamps antigos.
$(OUTPUT).nacp: FORCE_NACP $(TOPDIR)/VERSION $(TOPDIR)/scripts/version.py
	@nacptool --create "$(APP_TITLE)" "$(APP_AUTHOR)" "$(APP_VERSION)" $@.tmp
	@if cmp -s $@.tmp $@; then rm $@.tmp; else mv $@.tmp $@; fi
-include $(DEPENDS)
endif
