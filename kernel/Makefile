#* *************************************************************************** *#
#* *                                    ID                                   * *#
#* *************************************************************************** *#

# Project
NAME                := kfs-2

# Compilation toolchain
COMPILATION_TOOLCHAIN_RUNNER ?=

# Compilation flags and utils
CC                  := $(COMPILATION_TOOLCHAIN_RUNNER) gcc
CFLAGS              := -m32 -std=gnu23 \
                       -ffreestanding -fno-builtin -nostdlib -nodefaultlibs \
                       -fno-stack-protector \
                       -no-pie \
                       -Wall -Wextra -Werror -O3

AS                  := $(COMPILATION_TOOLCHAIN_RUNNER) as
ASFLAGS             := --32

# Linkage
LD_FLAGS            := -T sources/arch/i386/linker/kernel.ld

# Artefact
ARTEFACT_NAME       := $(NAME)

#* *************************************************************************** *#
#* *                                  FILES                                  * *#
#* *************************************************************************** *#

#* SOURCES (.c, .s, ...) *#
SOURCES_DIR_PATH    := sources
SOURCES_FILE_NAMES  := arch/i386/target_guard.c \
					   arch/i386/lifecycle/boot.s \
					   arch/i386/lifecycle/multiboot.s \
					   arch/i386/lifecycle/halt.c \
					   arch/i386/lifecycle/reboot.c \
					   arch/i386/control_registers/cr0.c \
					   arch/i386/stack/stack.c \
					   arch/i386/stack/stack.s \
					   arch/i386/gdt/gdt.c \
					   arch/i386/gdt/gdt_register.c \
					   arch/i386/gdt/gdt_segment_descriptor.c \
					   arch/i386/gdt/gdt_segment_registers.c \
					   main.c \
					   kernel/printk.c \
					   kernel/shell/run.c \
					   kernel/shell/readline.c \
					   kernel/shell/parseline.c \
					   kernel/shell/exec.c \
					   kernel/shell/prompt.c \
					   kernel/shell/color.c \
					   kernel/shell/error.c \
					   kernel/shell/builtin/builtins.c \
					   kernel/shell/builtin/help.c \
					   kernel/shell/builtin/reboot.c \
					   kernel/shell/builtin/shutdown.c \
					   kernel/shell/builtin/halt.c \
					   kernel/shell/builtin/clear.c \
					   kernel/shell/builtin/echo.c \
					   kernel/shell/builtin/gdt.c \
					   kernel/shell/builtin/stack.c \
					   drivers/video/vga.c \
					   drivers/input/keyboard.c \
					   drivers/tty/tty.c \
					   lib/memcmp.c \
					   lib/memcpy.c \
					   lib/memmove.c \
					   lib/memset.c \
					   lib/strcmp.c \
					   lib/strncmp.c \
					   lib/strlen.c \
					   lib/strnlen.c \
					   lib/isspace.c

define sources.files_in_directory
    $(foreach file,$(2),$(if $(filter $(1),$(dir $(file))),$(file)))
endef
define sources.sort_by_directory
    $(foreach directory,$(sort $(dir $(1))),$(sort $(call sources.files_in_directory,$(directory),$(1))))
endef

SOURCES             := $(addprefix $(SOURCES_DIR_PATH)/,$(call sources.sort_by_directory,$(SOURCES_FILE_NAMES)))

#* INCLUDES (.h) *#
INCLUDES_DIR_PATH   := includes
INCLUDE_FLAGS       := $(addprefix -I ,$(INCLUDES_DIR_PATH))

#* OBJECT (.o) *#
OBJECTS_DIR_PATH    := objects
OBJECTS             := $(patsubst $(SOURCES_DIR_PATH)/%,$(OBJECTS_DIR_PATH)/%.o,$(SOURCES))

#* DEPENDENCIES (.d) *#
DEPENDENCIES        := $(OBJECTS:%.o=%.d)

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

$(ARTEFACT_NAME): $(OBJECTS)
	@$(call messages.link,$@)
	@$(CC) $(CFLAGS) $(INCLUDE_FLAGS) -o $@ $(OBJECTS) $(LD_FLAGS)
	@$(call messages.success)

-include $(DEPENDENCIES)
$(OBJECTS_DIR_PATH)/%.c.o: $(SOURCES_DIR_PATH)/%.c
	@$(call messages.compiling_once)
	@mkdir -p $(@D)
	@$(call messages.build_object,$<)
	@$(CC) $(CFLAGS) -MMD -MP -MF $(@:%.o=%.d) $(INCLUDE_FLAGS) -c $< -o $@

$(OBJECTS_DIR_PATH)/%.s.o: $(SOURCES_DIR_PATH)/%.s
	@$(call messages.compiling_once)
	@mkdir -p $(@D)
	@$(call messages.build_object,$<)
	@$(AS) $(ASFLAGS) -MD $(@:%.o=%.d) $(INCLUDE_FLAGS) $< -o $@

.PHONY: clean
clean:
	@$(call messages.clean)
	@rm -rf $(OBJECTS_DIR_PATH)

.PHONY: fclean
fclean:
	@$(call messages.fclean)
	@rm -rf $(OBJECTS_DIR_PATH)
	@rm -f $(ARTEFACT_NAME)

.PHONY: re
re: fclean
	@$(MAKE) all
