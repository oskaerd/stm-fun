import serial
import threading

PORT = '/dev/ttyACM0'  # Change as needed
BAUD = 115200

def read_from_device(ser):
    while True:
        line = ser.readline()
        if line:
            print("Device:", line.decode(errors='ignore').strip())

with serial.Serial(PORT, BAUD, timeout=0.1) as ser:
    threading.Thread(target=read_from_device, args=(ser,), daemon=True).start()
    while True:
        try:
            user_input = input()
            if user_input:
                ser.write((user_input + '\n').encode())
        except (KeyboardInterrupt, EOFError):
            break
