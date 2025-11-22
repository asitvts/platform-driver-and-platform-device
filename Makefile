KDIR ?= /lib/modules/$(shell uname -r)/build


obj-m += device.o driver.o


all:
	make -C $(KDIR) M=$(PWD) modules
	
clean:
	make -C $(KDIR) M=$(PWD) clean
