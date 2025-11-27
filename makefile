build:
	idf.py build

flash:
	idf.py flash

monitor:
	idf.py monitor

flash-monitor: flash monitor

clean:
	idf.py fullclean

menuconfig:
	idf.py menuconfig

erase:
	idf.py erase-flash

all:
	idf.py
	idf.py -p /dev/ttyUSB0 flash
