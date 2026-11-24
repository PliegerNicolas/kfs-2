#* *************************************************************************** *#
#* *                                    ID                                   * *#
#* *************************************************************************** *#

# Project
NAME                                 := kfs-2

# Docker: Compilation-toolchain
COMPILATION_TOOLCHAIN_CONTAINER_NAME := $(NAME)-compilation-toolchain
TARGET_TRIPLET                       := i386-elf
# Rootful:  $(id -u):$(id -g)
# Rootless: 0:0
COMPILATION_TOOLCHAIN_USER           ?= $(shell id -u):$(shell id -g)

# Docker: Iso-toolchain
ISO_TOOLCHAIN_CONTAINER_NAME         := $(NAME)-iso-toolchain
GRUB_PLATFORM                        := i386-pc
# Rootful:  $(id -u):$(id -g)
# Rootless: 0:0
ISO_TOOLCHAIN_USER                   ?= $(shell id -u):$(shell id -g)

#* *************************************************************************** *#
#* *                                  DOCKER                                 * *#
#* *************************************************************************** *#

include docker/compilation-toolchain/compilation-toolchain.mk
include docker/iso-toolchain/iso-toolchain.mk

KERNEL_TOOLCHAIN_RUNNER := $(call compilation_toolchain.run,kernel)
ISO_TOOLCHAIN_RUNNER    := $(call iso_toolchain.run,iso)

#* *************************************************************************** *#
#* *                                  RULES                                  * *#
#* *************************************************************************** *#

# Must be explicited as 'all' is not the first rule to appear.
# include docker/**/*.mk includes other rules.
.DEFAULT_GOAL := all

.PHONY: all
all: compilation-toolchain.up iso-toolchain.up
	@$(MAKE) -C kernel COMPILATION_TOOLCHAIN_RUNNER="$(KERNEL_TOOLCHAIN_RUNNER)"
	@$(MAKE) -C iso ISO_TOOLCHAIN_RUNNER="$(ISO_TOOLCHAIN_RUNNER)"

.PHONY: clean
clean: compilation-toolchain.down iso-toolchain.down
	@$(MAKE) -C kernel $@
	@$(MAKE) -C iso $@

.PHONY: fclean
fclean: compilation-toolchain.down iso-toolchain.down
	@$(MAKE) -C kernel $@
	@$(MAKE) -C iso $@

.PHONY: re
re: fclean
	@$(MAKE) -C kernel all
	@$(MAKE) -C iso all

.PHONY: purge
purge: compilation-toolchain.purge iso-toolchain.purge
	@$(MAKE) -C kernel fclean
	@$(MAKE) -C iso fclean
