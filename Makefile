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
$(BUILD)/ajr.o: src/ajr.c src/defer.h src/signal.h | $(BUILD)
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
$(DLL): $(BUILD)/ajr.o $(BUILD)/hook.o $(BUILD)/libkernel32.a marker.def | dist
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
	$(CC) -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections tests/guard.c -o $(BUILD)/test_guard
	$(BUILD)/test_guard
	$(CC) -O2 vise/test.c -o $(BUILD)/test_vise
	$(BUILD)/test_vise
clean:
	rm -rf $(BUILD) dist

.PHONY: vise
vise: $(DLL) | $(BUILD) dist
	$(CC) $(CFLAGS) -fno-builtin -c vise/guard.c -o $(BUILD)/guard.o
	$(CC) -c vise/kernel.S -o $(BUILD)/guard-kernel.o
	$(LD) -mi386pep --dll --entry 0 --out-implib $(BUILD)/guard.a -o $(BUILD)/guard-stub.dll $(BUILD)/guard-kernel.o vise/kernel.def
	$(LD) $(PEFLAGS) -o dist/AJR-ClothingGuard.asi $(BUILD)/guard.o $(BUILD)/guard.a vise/export.def
