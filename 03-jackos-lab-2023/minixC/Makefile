##
## MJackOS Project, main Makefile, compile all the source files
##
## @author: pulk66-s
## last update: 2023.09.20
##

# Includes
include mk/config.mk

# first rule: building everything
all: build_everything

# Build everything in the project
build_everything:
	@echo -e "${GREEN}Building everything${NC}"
	@$(MAKE) -C src
	@echo -e "${GREEN}Building everything done${NC}"

# Cleaning the whole project
clean:
	@echo -e "${GREEN}Cleaning everything${NC}"
	rm -rf $(BIN_DIR)/*
	@$(MAKE) -C src clean
	@echo -e "${GREEN}Cleaning everything done${NC}"

# Rebuilding the whole project
re: clean all

# Run the project with default software
run: run_qemu

# run default debug
run_debug: run_qemu_debug

# Run the project with qemu
run_qemu: build_everything
	$(QEMU) $(QEMU_FLAGS) -drive format=raw,file=$(KERNEL_IMG)

# Run the project with qemu in debug mode
run_qemu_debug:
	$(QEMU) $(QEMU_FLAGS) $(QEMU_DEBUG_FLAGS) -drive format=raw,file=$(KERNEL_IMG)

.PHONY: all build_everything clean re run run_debug run_qemu run_qemu_debug
