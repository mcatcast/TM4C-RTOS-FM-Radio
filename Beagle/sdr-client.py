import serial
import threading
import time
import numpy as np
import socket
from rtlsdr import RtlSdr
import gpiod
import os
#-----------------------
UART_PORT = "/dev/ttyS4"
BAUD_RATE = 3000000
PACKET_SIZE = 10
#-----------------------

#-----------------------
SDR_SAMPLE_RATE = 226_000
CHUNK_SAMPLES = 2048
DECIMATE = 4
#-----------------------

#-----------------------
SERVER_IP = "192.168.7.1"
SERVER_PORT = 5005
MAX_UDP_PACKET = 1400

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
#-----------------------

#-----------------------
class Channel:
    def __init__(self, frequency, volume, modulation):
        self.frequency = frequency
        self.volume = volume
        self.modulation = modulation

# selected_ch = Channel(88100, 0xFFFF, "FM")
selected_ch = Channel(162475, 0x00FF, "FM")

sdr = None
sdr_lock = threading.Lock()
#-----------------------



#-----------------------
GPIO_NUM = "5"
GPIO_PATH = f"/sys/class/gpio/gpio{GPIO_NUM}"

if not os.path.exists(GPIO_PATH):
    with open("/sys/class/gpio/export", "w") as f:
        f.write(GPIO_NUM)
    time.sleep(0.1)

with open(f"{GPIO_PATH}/direction", "w") as f:
    f.write("in")

def gpio_read():
    with open(f"{GPIO_PATH}/value", "r") as f:
        return int(f.read().strip())
#-----------------------


# -----------------------
def modulation_from_bytes(mod_bytes: bytes) -> str:
    return mod_bytes.decode('ascii').strip()

def uart_command_listener():
    global selected_ch, sdr
    ser = serial.Serial(UART_PORT, BAUD_RATE, timeout=0.1)
    buf = bytearray()

    while True:
        data = ser.read(64)
        if data:
            buf.extend(data)
            while len(buf) >= PACKET_SIZE:
                if buf[0] == ord('c'):
                    
                    freq = buf[1] | (buf[2] << 8) | (buf[3] << 16) | (buf[4] << 24)
                    vol = buf[5] | (buf[6] << 8)
                    
                    mod = modulation_from_bytes(buf[7:10])
                    
                    if selected_ch.frequency != freq:
                        selected_ch.frequency = freq
                        retune(selected_ch.frequency)
                        
                    selected_ch.volume = vol
                    selected_ch.modulation = mod

                    buf = buf[PACKET_SIZE:]
                else:
                    buf.pop(0)
#-----------------------


def retune(channel_value):
    global sdr
    ch_mhz = channel_value / 1000.0
    if ch_mhz < 0 or ch_mhz > 999:
        print("Channel out of bounds!")
        return
    with sdr_lock:
        if sdr is None:
            sdr = RtlSdr()
            sdr.sample_rate = SDR_SAMPLE_RATE
            sdr.gain = 'auto'
        sdr.center_freq = ch_mhz * 1e6
        print(f"Retuned SDR to {ch_mhz:.6f} MHz")
        time.sleep(0.10)



# -----------------------
def apply_volume(audio: np.ndarray, volume: int) -> np.ndarray:
    vol = volume / 0xFFF
    vol_scaled = vol ** 0.5
    return audio * vol_scaled


def process_audio(samples: np.ndarray, channel: Channel) -> bytes:
    mod_type = channel.modulation.upper()
    if mod_type == "FM":
        angles = np.angle(samples[1:] * np.conj(samples[:-1]))
        audio = np.real(angles[::DECIMATE])
    elif mod_type == "AM":
        audio = np.abs(samples[::DECIMATE])
    elif mod_type == "AV":
        audio = np.abs(samples) 
        audio = audio - np.mean(audio) 
        audio = audio[::DECIMATE]
    elif mod_type == "SS":
        angles = np.angle(samples[1:] * np.conj(samples[:-1]))
        audio = np.real(angles[::DECIMATE])
    else:
        audio = np.real(samples[::DECIMATE])

    max_val = np.max(np.abs(audio))
    if max_val != 0:
        audio = audio / max_val

    audio = apply_volume(audio, channel.volume)
    return np.int16(audio * 32767).tobytes()
# -----------------------


# -----------------------
def sdr_audio_loop():
    global sdr
    retune(selected_ch.frequency)
    while True:
        if sdr is None:
            time.sleep(0.1)
            continue
        with sdr_lock:
            if gpio_read() == 0:
                time.sleep(0.01)
                continue
        
            try:
                samples = sdr.read_samples(CHUNK_SAMPLES)
            except:
                time.sleep(0.1)
                continue
        
        pcm_bytes = process_audio(samples, selected_ch)
        
        for i in range(0, len(pcm_bytes), MAX_UDP_PACKET):
            chunk = pcm_bytes[i:i+MAX_UDP_PACKET]
            try:
                sock.sendto(chunk, (SERVER_IP, SERVER_PORT))
            except:
                time.sleep(0.01)


# -----------------------
if __name__ == "__main__":
    threading.Thread(target=uart_command_listener, daemon=True).start()
    threading.Thread(target=sdr_audio_loop, daemon=True).start()
    print(f"Streaming raw PCM to {SERVER_IP}:{SERVER_PORT}")
    while True:
        time.sleep(1)
# -----------------------