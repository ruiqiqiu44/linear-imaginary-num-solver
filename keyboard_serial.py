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
            pico.write(0x48)
            print(b'\x1b[A'.hex())
        elif key == keyboard.Key.down:
            pico.write(0x50)
            print(b'\x1b[B'.hex())
        elif key == keyboard.Key.right:
            pico.write(0x4D)
            print(b'\x1b[C'.hex())
        elif key == keyboard.Key.left:
            pico.write(0x4B)
            print(b'\x1b[D'.hex())


with keyboard.Listener(on_press=on_press) as listener:
    listener.join()

pico.close()
