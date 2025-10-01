#!/bin/bash

BUILD_DIR="./build_dir"


# copy all the files from this dir into a new dir, then build everything

rm -rf $BUILD_DIR
mkdir $BUILD_DIR
cd $BUILD_DIR
cmake .. -DPICO_BOARD=pico2
# cmake . -DPICO_BOARD=pico2 -DPICO_PLATFORM=rp2350
make -j8

pid=$! # Capture the PID of the background process
echo "Waiting for PID $pid completion..."
wait $pid # Wait for the specific process with PID $pid


# Run open ocd to connect to a debug proble and upload the .elf program to is
openocd -f interface/cmsis-dap.cfg -f target/rp2350.cfg -c "adapter speed 4000" -c "program my_target.elf verify reset exit"
pid=$! # Capture the PID of the background process
echo "Waiting for PID $pid completion..."
wait $pid # Wait for the specific process with PID $pid

sudo chmod 777 /dev/ttyACM0
sudo chmod 777 /dev/ttyACM1
