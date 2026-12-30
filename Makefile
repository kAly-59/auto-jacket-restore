SHELL := /bin/bash
CC := gcc
LD := ld
BUILD := .build
DLL := dist/AutoJacketRestore.dll
CFLAGS := -Os -Wall -Wextra -Werror -Wno-misleading-indentation -ffreestanding -fno-stack-protector -fno-asynchronous-unwind-tables -fno-unwind-tables -mno-red-zone -fPIC -fno-ident
PEFLAGS := -mi386pep --dll --entry DllMain --image-base 0x180000000 --no-insert-timestamp --dynamicbase --nxcompat --high-entropy-va --enable-reloc-section -s

.PHONY: all test verify clean
all: $(DLL)
$(BUILD) dist:
	mkdir -p $@
$(BUILD)/ajr.o: src/ajr.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@
$(BUILD)/hook.o: src/hook.S | $(BUILD)
	$(CC) -c $< -o $@
$(BUILD)/kernel32.S: tools/kernel32.def | $(BUILD)
	awk 'NR>2 && NF {print ".globl "$$1"\n"$$1":\n ret"}' $< > $@
$(BUILD)/kernel32.o: $(BUILD)/kernel32.S
	$(CC) -c $< -o $@
# The temporary stub is only used to generate the Windows import archive.
# It is never included in the release or loaded by the mod.
$(BUILD)/libkernel32.a: $(BUILD)/kernel32.o tools/kernel32.def
	$(LD) -mi386pep --dll --entry 0 --out-implib $@ -o $(BUILD)/import-stub.dll $^
$(DLL): $(BUILD)/ajr.o $(BUILD)/hook.o $(BUILD)/libkernel32.a | dist
	$(LD) $(PEFLAGS) -o $@ $^
$(BUILD)/mock_loader: tests/mock_loader.c | $(BUILD)
	$(CC) -O2 $< -o $@
$(BUILD)/wardrobe_core: tests/wardrobe_core.c src/ajr.c | $(BUILD)
	$(CC) -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections $< -o $@
verify: $(DLL)
	python3 tools/verify_pe.py $(DLL)
test: verify $(BUILD)/mock_loader $(BUILD)/wardrobe_core
	bash tests/run.sh $(DLL) $(BUILD)/mock_loader
	$(BUILD)/wardrobe_core
clean:
	rm -rf $(BUILD) dist
