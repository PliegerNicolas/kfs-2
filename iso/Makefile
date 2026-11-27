#* *************************************************************************** *#
#* *                                    ID                                   * *#
#* *************************************************************************** *#

# Project
NAME                 := kfs-2

# Artefacts
ARTEFACT_NAME        := $(NAME).iso

# Inputs
KERNEL_BIN           ?= ../kernel/$(NAME)
GRUB_CFG             ?= grub/grub.cfg

# Staging directory: its content becomes the root of the ISO.
STAGING_DIR          := staging
STAGING_BOOT_DIR     := $(STAGING_DIR)/boot
STAGING_GRUB_DIR     := $(STAGING_BOOT_DIR)/grub

# Staged files: their paths must match grub/grub.cfg.
STAGED_KERNEL_BIN    := $(STAGING_BOOT_DIR)/$(NAME).bin
STAGED_GRUB_CFG      := $(STAGING_GRUB_DIR)/grub.cfg

# Toolchain
ISO_TOOLCHAIN_RUNNER ?=

# ISO tools
GRUB_MKRESCUE        := $(ISO_TOOLCHAIN_RUNNER) grub-mkrescue
GRUB_MKRESCUE_FLAGS  ?=

#* *************************************************************************** *#
#* *                                  FILES                                  * *#
#* *************************************************************************** *#

#* *************************************************************************** *#
#* *                                  UTILS                                  * *#
#* *************************************************************************** *#

include ../mk/ansi-codes.mk
include ../mk/messages.mk

#* *************************************************************************** *#
#* *                                  RULES                                  * *#
#* *************************************************************************** *#

.PHONY: all
all: $(ARTEFACT_NAME)

$(ARTEFACT_NAME): $(STAGED_KERNEL_BIN) $(STAGED_GRUB_CFG)
	@$(call messages.packaging,$@)
	@$(GRUB_MKRESCUE) $(GRUB_MKRESCUE_FLAGS) -o $@ $(STAGING_DIR)
	@$(call messages.success)

$(STAGED_KERNEL_BIN): $(KERNEL_BIN)
	mkdir -p $(@D)
	cp $< $@

$(STAGED_GRUB_CFG): $(GRUB_CFG)
	mkdir -p $(@D)
	cp $< $@

.PHONY: clean
clean:
	@$(call messages.clean)
	@rm -rf $(STAGING_DIR)

.PHONY: fclean
fclean:
	@$(call messages.fclean)
	@rm -f $(ARTEFACT_NAME)

.PHONY: re
re: fclean
	@$(MAKE) all
