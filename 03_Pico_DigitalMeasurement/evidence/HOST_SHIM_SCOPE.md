# Host shim only

From host_qa folder: g++ -std=c++17 -I. -Wall -Wextra -Werror measure_test.cpp -o host_test && ./host_test

Simplified digital pins, timestamp progression, serial/analog stand-ins. Directly includes actual sketch; not AVR/Pico compilation, Wokwi simulator or physical hardware testing. No host test constitutes native simulation PASS.
