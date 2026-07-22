obj-m := ssd1306_drv.o

KDIR ?= /lib/modules/$(shell uname -r)/build
KMOD_DIR := $(shell dirname $(realpath $(lastword $(MAKEFILE_LIST))))

all:
	$(MAKE) -C $(KDIR) M=$(KMOD_DIR) modules

clean:
	$(MAKE) -C $(KDIR) M=$(KMOD_DIR) clean
