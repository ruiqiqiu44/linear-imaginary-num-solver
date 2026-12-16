import serial
from pynput import keyboard

pico = serial.Serial('COM4', 115200, timeout=0.1)

def on_press(key):
    try:
        # Send standard alphanumeric characters
        pico.write(key.char.encode('utf-8'))
    except AttributeError:
        # Handle special keys (e.g., Enter, Space, Esc)
        if key == keyboard.Key.enter:
            pico.write(b'\n')
        elif key == keyboard.Key.space:
            pico.write(b' ')
        elif key == keyboard.Key.esc:
            return False  # Stop listener
        elif key == keyboard.Key.up:
            pico.write(b'\x48')
        elif key == keyboard.Key.down:
            pico.write(b"\x50")
        elif key == keyboard.Key.right:
            pico.write(b"\x4D")
        elif key == keyboard.Key.left:
            pico.write(b"\x4B")


with keyboard.Listener(on_press=on_press) as listener:
    listener.join()

pico.close()
