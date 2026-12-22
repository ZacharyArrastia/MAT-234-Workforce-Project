import serial, sys, time

port, out = sys.argv[1], sys.argv[2]
ser = serial.Serial(port, 115200, timeout=1)

time.sleep(2)

with open(out, "a") as f:
    while True:
        line = ser.readline().decode(errors="ignore").strip()
        if line:
            print(line)
            f.write(line + "\n")
            f.flush()
