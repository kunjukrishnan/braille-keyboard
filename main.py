import serial
import pyautogui
from time import sleep

arduino = serial.Serial('/dev/ttyACM0', 9600)  # Confirm your port  # Change to your port
print("Connecting to Braille Keyboard...")

# Wait for READY signal
while True:
    if arduino.in_waiting:
        line = arduino.readline().decode().strip()
        if line == "READY":
            print("Keyboard connected. Ready to type!")
            break

# Main loop
try:
    caps_lock = False  # Track Caps Lock state
    
    while True:
        if arduino.in_waiting:
            line = arduino.readline().decode().strip()
            
            # Handle Dot presses (optional feedback)
            if line.startswith("DOT:"):
                dot_num = line.split(":")[1]
                print(f"Dot {dot_num} pressed")
                
            # Handle Letters with Caps Lock support
            elif line.startswith("LETTER:"):
                letter = line.split(":")[1]
                if caps_lock and letter.islower():
                    letter = letter.upper()
                elif not caps_lock and letter.isupper():
                    letter = letter.lower()
                pyautogui.typewrite(letter)
                print(f"Typed: {letter}")
                
            # Handle Backspace
            elif line == "BACKSPACE":
                pyautogui.press('backspace')
                print("Backspace pressed")
                
            # Handle Caps Lock toggle
            elif line.startswith("CAPS:"):
                caps_lock = (line.split(":")[1] == "ON")
                status = "ON" if caps_lock else "OFF"
                print(f"Caps Lock {status}")
                
except KeyboardInterrupt:
    arduino.close()
    print("\nDisconnected safely")
