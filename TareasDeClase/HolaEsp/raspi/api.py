# HolaEsp: API web en la Raspberry Pi con bottle.
# Al abrir /on o /off en el navegador, la Raspberry envía la orden al ESP por el puerto serie.
#
# Instalar en la Raspberry:  sudo apt install python3-bottle python3-serial
# Ejecutar:                  python3 api.py
# Probar desde el navegador: http://IP_DE_LA_RASPBERRY:8080/on

from bottle import route, run
import serial

ser = serial.Serial('/dev/serial0', 9600, timeout=1)


def enviar(orden):
    ser.write((orden + "\n").encode('utf-8'))


@route('/')
def inicio():
    return '<h1>HolaEsp</h1><p><a href="/on">Encender</a> · <a href="/off">Apagar</a></p>'


@route('/on')
def encender():
    enviar("on")
    return '<p>LED encendido</p><p><a href="/off">Apagar</a></p>'


@route('/off')
def apagar():
    enviar("off")
    return '<p>LED apagado</p><p><a href="/on">Encender</a></p>'


# host='0.0.0.0' para que se pueda abrir desde otros equipos de la red
run(host='0.0.0.0', port=8080)
