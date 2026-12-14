#   
#   X-LIGHT COMPANION 1.0 BY XT LABS
#   
#   La aplicación para controlar X-LIGHT, creada con Python ;)
#   
#   Para poder utilizarla solo debemos de conectarnos al dispositivo
#   por Bluetooth y abrir el ejecutable de Python, después simplemente
#   podemos enviarle los distintos comandos, que podreis encontrar en el
#   manual de la app
#   
#   Se trata de una versión muy sencilla, creada en interfaz CLI, con el objetivo
#   de tener una primera aplicación funcional completamente diseñada por nosotros
# 
#   Con el tiempo puede que la mejoremos y hagamos más bonita visualmente, por el
#   momento os regalamos esta versión completamente funcional
#
#   WEB XT-LABS: https://xtlabsteam.infinityfreeapp.com/?i=1
#   LICENCIA DEL PROYECTO (GNU/GPL V3): https://www.gnu.org/licenses/gpl-3.0.html
#
#   MANUAL: https://drive.google.com/file/d/10F70mSqxZ_28C8LzK6UKUX3N9I1VPhqH/view?usp=sharing
#   X-LIGHT: https://github.com/xtlabsteam/xlight
#

# [CONFIGURACIÓN INICIAL DE LA APP]

import serial # Librería PySerial, necesaria para utilizar Bluetooth como SPP
import time # Librería time, necesaria para poder trabajar con delays en python
import os # Librería os, necesaria para poder trabajar con comandos del sistema en python

xlight_companion_cli_port = "SERIAL_BLUETOOTH_PORT" # Puerto serie Bluetooth que vamos a utilizar (COM)
xlight_companion_cli_speed = "115200" # Velocidad del puerto serie Bluetoth, por defecto la librería lo necesita, siempre serán 115200 (no afecta al código en nada, simplemente lo requiere)
xlight_companion_cli_command = "SERIAL_BLUETOOTH_COMMAND" # Comando que enviaremos por el puerto serie Bluetooth

# [FUNCIONES DEL SISTEMA]

# Función de limpieza de pantalla

def clear_screen():

    # 'nt' es para Windows, 'posix' es para Linux y macOS
    if os.name == 'nt':
        os.system('cls')
    else:
        os.system('clear')

# Función de bienvenida del sistema

def welcome_screen():

    print("XLIGHT COMPANION CLI") # Imprimimos el mensaje de bienvenida
    print("")
    print("V 1.0")
    print("")
    print("XT-LABS 2026©")

    time.sleep(4) # Pasados cuatro segundos, llamamos a la función de limpieza de pantalla
    clear_screen()

# Función de configuración del puerto serie Bluetooth del sistema

def serial_bt_config_screen():

    global xlight_companion_cli_port # Declaramos una variable global para poder acceder a la variable que almacenará el puerto serie Bluetooth 

    print("XLIGHT COMPANION CLI") # Imprimimos el mensaje indicador, indicando que introduzcamos el puerto serie Bluetooth a utilizar
    print("")
    print("Introduzca puerto serie bluetooth:")
    print("")

    xlight_companion_cli_port = input("") # Almacenamos el puerto serie seleccionado en la variable global antes declarada

    time.sleep(2) # Pasados dos segundos, llamamos a la función de limpieza de pantalla
    clear_screen()

    print("XLIGHT COMPANION CLI") # Imprimimos el mensaje indicador, mostrando el puerto serie que hemos configurado
    print("")
    print("Puerto serie Bluetooth configurado:")
    print("")
    
    print(xlight_companion_cli_port)

    time.sleep(2) # Pasados dos segundos, llamamos a la función de limpieza de pantalla
    clear_screen()

# Función de mostrar el puerto serie Bluetooth del sistema

def serial_bt_show_screen():

    print("XLIGHT COMPANION CLI") # Imprimimos el mensaje indicador, mostrando el puerto serie que hemos configurado
    print("")
    print("Puerto serie Bluetooth configurado:")
    print("")

    print(xlight_companion_cli_port)

    time.sleep(2) # Pasados dos segundos, llamamos a la función de limpieza de pantalla
    clear_screen()

# [CÓDIGO PRINCIPAL]

welcome_screen()  # Llamamos a la función de bienvenida
serial_bt_config_screen() # Inmediatamente, cuando esta se detiene, llamamos a la función de configuración del puerto serie Bluetooth

try: # Intentamos conectarnos al puerto serie Bluetooth configurado

    with serial.Serial(xlight_companion_cli_port, xlight_companion_cli_speed) as xlight_companion_cli_bluetooth: # Nos conectamos al puerto serie usando la sentencia with, para evitar que no se cierre correctamente al salir

        time.sleep(2) # Espera a que se estabilice la conexión

        while True:

            print("XLIGHT COMPANION CLI") # Imprimimos el mensaje indicador, indicando que introduzcamos el comando a ejecutar
            print("")
            print("Introduzca comando:")
            print("")

            xlight_companion_cli_command = input ("") # Almacenamos el puerto serie seleccionado en la variable global antes declarada

            clear_screen() # Llamamos a la función de limpieza de pantalla

            if xlight_companion_cli_command == "SYSTEM-EXIT": # Comando de salida del sistema

                time.sleep(2) # Pasados dos segundos, llamamos a la función de limpieza de pantalla
                clear_screen()

                break; # Finalizamos la ejecución del bucle del programa
            
            elif xlight_companion_cli_command == "SYSTEM-CONFIG": # Comando para configurar el puerto serie Bluetooth utilizado

                serial_bt_config_screen() # Llamamos a la función de configuración del puerto serie Bluetooth del sistema

            elif xlight_companion_cli_command == "SYSTEM-BT": # Comando para detectar el puerto serie Bluetooth utilizado
            
                serial_bt_show_screen() # Llamamos a la función de mostrar el puerto serie Bluetooth del sistema

            else: # Cualquier otro comando

                xlight_companion_cli_command_line = xlight_companion_cli_command + "\n" # Añadimos un salto de línea al comando (necesario para que el dispositivo lo detecte)
                xlight_companion_cli_bluetooth.write(xlight_companion_cli_command_line.encode("utf-8")) # Codificamos los datos para enviarselos al dispositivo como un String en UTF-8

except serial.SerialException: # Si se detecta un error de serial

    print("XLIGHT COMPANION CLI") # Imprimimos el mensaje indicador, mostrando el error en el puerto serie
    print("")
    print("ERROR PUERTO SERIE")

    time.sleep(2) # Pasados dos segundos, llamamos a la función de limpieza de pantalla
    clear_screen()


