## create an new ESP-IDF project
```bash
idf.py create-project led_blink
```

## set target chip
```bash
cd led_blink
idf.py set-target esp32
```

## build
```bash
idf.py build
```

# connect ESP32 via USB
## check port
```bash
ls /dev/ttyUSB*
idf.py -p /dev/ttyUSB0 flash
```

## clean and rebuild
```bash
cd ESP32_experiment/led_blink
source ~/esp-idf/export.sh
idf.py fullclean
idf.py set-target esp32
idf.py build
idf.py flash monitor
```