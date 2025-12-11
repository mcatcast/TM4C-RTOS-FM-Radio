import socket
import numpy as np
import pyaudio
from scipy.signal import lfilter
from scipy.signal import resample_poly

SDR_SAMPLE_RATE = 226000
DECIMATE = 4
MAX_UDP_PACKET = 1400
UDP_IP = "0.0.0.0"
UDP_PORT = 5005
AUDIO_RATE = SDR_SAMPLE_RATE // DECIMATE  
CHUNK_SIZE = 2048

b = [0.05]
a = [1, -0.95]

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind((UDP_IP, UDP_PORT))

p = pyaudio.PyAudio()
stream = p.open(format=pyaudio.paInt16,
                channels=1,
                rate=AUDIO_RATE,
                output=True,
                frames_per_buffer=CHUNK_SIZE)

print("Receiving UDP audio...")


BUFFER_SAMPLES = CHUNK_SIZE*4
buffer = bytearray()

while True:
    data, addr = sock.recvfrom(1400)
    buffer.extend(data)
    while len(buffer) >= BUFFER_SAMPLES*2:
        audio = np.frombuffer(buffer[:BUFFER_SAMPLES*2], dtype=np.int16).astype(np.float32)
        audio_filtered = lfilter(b, a, audio)
        pcm = np.int16(audio_filtered)
        stream.write(pcm.tobytes())
        buffer = buffer[BUFFER_SAMPLES*2:]
