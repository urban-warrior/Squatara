# convenience Makefile for PlatformIO project

ENV ?= feather_esp32s3_revtft
PIO ?= pio

.DEFAULT_GOAL := squatara

.PHONY: squatara upload clean help

squatara:
	$(PIO) run -e $(ENV)

upload:
	$(if $(strip $(PORT)),,$(error Must specify PORT=<device port> to upload))
	#@if ! esptool -p $(PORT) chip-id;then \
	#	echo "Bad port '$(PORT)'"; \
	#	exit 2; \
	#fi
	$(PIO) run -e $(ENV) -t upload --upload-port $(PORT)

clean:
	$(PIO) run -e $(ENV) -t clean

help:
	@printf "%s\n" "make -- build squatara (default target)"
	@printf "%s\n" "make upload PORT=<port> -- upload code to device on port"
	@printf "%s\n" "make clean -- clean for complete build"
