import serial
import time

# Configuración del puerto serie (ajustar según el puerto de tu Arduino)
arduino = serial.Serial('/dev/cu.usbserial-110', 9600, timeout=1)
time.sleep(2)  # Esperar a que se establezca la conexión

print("Sistema de Control de Acceso - Lectura desde Arduino")

try:
    while True:
        if arduino.in_waiting > 0:
            dato = arduino.readline().decode().strip()
            print(f"Código ingresado: {dato}")
except KeyboardInterrupt:
    print("Cerrando conexión...")
    arduino.close()