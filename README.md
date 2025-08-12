An example program for a Pico 2 to stream data from a LSM6DSOX. The microcontroller switches between idling and streaming IMU data over serial when any single character is received. To allow for additional functionality (not implemented), the IMU's FIFO is used alongside a ping-pong buffer to burst data.

This is intended as an example project for several of the Pico's features.