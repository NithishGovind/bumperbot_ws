import serial
import time

PORT = '/dev/ttyACM0'   # Windows example: 'COM6'
BAUD = 115200

ser = serial.Serial(PORT, BAUD, timeout=1)
time.sleep(2)

print("Connected to Arduino")
print("Enter target ADC values for each link")
print("Type 'q' to quit\n")

def move(link_id, target_adc):
    ser.write(f"{link_id} {target_adc}\n".encode())

    while True:
        line = ser.readline().decode().strip()
        if line:
            print("<<", line)
        if line == f"LINK {link_id} DONE":
            break

try:
    while True:
        t1 = input("Link-1 target ADC (460-670): ")
        if t1.lower() == 'q':
            break

        t2 = input("Link-2 target ADC (150-440): ")
        if t2.lower() == 'q':
            break

        t3 = input("Link-3 target ADC (85-430): ")
        if t3.lower() == 'q':
            break

        print("\n--- Executing sequence ---")

        move(1, int(t1))
        move(2, int(t2))
        move(3, int(t3))

        print("✅ Sequence finished\n")

except KeyboardInterrupt:
    print("\nStopped by user")

finally:
    ser.close()
    print("Serial closed")
