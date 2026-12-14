
/*

X-LIGHT 1.0 

Bienvenido al proyecto X-LIGHT, en primer lugar te explicaremos de que se trata:

La idea del proyecto es diseñar una luz rgb personalizable basada en el ESP32 en el ecosistema
de Arduino/PlatformIO, se trata de una sencilla decoración DIY que puedes añadir a tu setup gaming
para que luzca mejor ( o tener más fps ;) ). Se trata de un proyecto completamente libre y de código
abierto, por lo que os invitamos a indagar en el código o añadir otras funciones por vuestra cuenta

X-LIGHT COMPANION

Además del dispositivo, contamos con una app diseñada en Python que nos permitirá controlarlo de forma
más sencilla, se trata de una app en formato CLI que nos permitirá controlar el dispositivo de una forma 
personalizada y especialmente diseñada por nosotros. También es código abierto, por supuesto

Sin más detalle, os dejo con el código, espero que lo disfruteis tanto como yo creándolo

WEB XT-LABS: https://xtlabsteam.infinityfreeapp.com/?i=1
LICENCIA DEL PROYECTO: https://www.gnu.org/licenses/gpl-3.0.html

MANUAL: https://drive.google.com/file/d/10F70mSqxZ_28C8LzK6UKUX3N9I1VPhqH/view?usp=sharing
ESQUEMÁTICOS: https://www.hackster.io/xtlabsteam/x-light-cce378
X-LIGHT COMPANION: https://github.com/xtlabsteam/xlight

*/

//{ ----- CONFIGURACIÓN PRE-INICIO DEL DISPOSITIVO ----- }

#include <Arduino.h> // Incluimos la librería de Arduino, necesaria para trabajar con este framework en PIO
#include "BluetoothSerial.h" // Incluimos la librería BluetoothSerial, necesaria para trabajar con la conexión Bluetooth del ESP32

// VARIABLES DE CONFIGURACIÓN PRE-INICIO DEL DISPOSITIVO

int device_led_red = 13; // Led R
int device_led_green = 12; // Led G
int device_led_blue = 14; // Led B

int device_buzzer = 27; // Zumbador integrado

String device_color_mode = "DEFAULT"; // Variable auxiliar que utilizaremos para seleccionar el modo de color del dispositivo
String device_bluetooth_command = "DEFAULT"; // Variable auxiliar que utilizaremos para detectar los distintos comandos del dispositivo

// CONFIGURACIÓN PRE-INICIO BLUETOOTH SERIAL 

BluetoothSerial SerialBT; // Declaramos nuestro puerto serie Bluetooth, al que llamaremos SerialBT

/* 

{ ----- FUNCIONES DEL SISTEMA ----- }

En este apartado del programa encontraremos las funciones básicas del sistema como versión instalada o
la secuencia de inicio del dispositivo. Se trata de funciones genéricas para mostrar distintos elementos 
del dispositivo, especialmente en el arranque de este y cuando el usuario lo solicite (version del sistema)

*/

// Pantalla de versión del sistema

void system_version_screen(){

  Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando la versión del sistema
  Serial.println("");
  Serial.println("Versión del sistema -> v1.0");

}

// Secuencia de inicio del dispositivo (Mostramos un mensaje y los led parpadearán tres veces en blanco, acompañado de un pitido)

void system_initial_secuence(){

  Serial.println("X-LIGHT 1.0 BY XT-LABS"); // Mostramos el mensaje de inicio del dispositivo

  digitalWrite(device_led_red,HIGH); //Encendemos los led para crear el color blanco
  digitalWrite(device_led_green,HIGH);
  digitalWrite(device_led_blue,HIGH);

  delay(1000); // Esperamos un segundo

  digitalWrite(device_led_red,LOW); // Apagamos todos los led
  digitalWrite(device_led_green,LOW);
  digitalWrite(device_led_blue,LOW);

  delay(1000); // Esperamos un segundo

  digitalWrite(device_led_red,HIGH); //Encendemos los led para crear el color blanco
  digitalWrite(device_led_green,HIGH);
  digitalWrite(device_led_blue,HIGH);

  delay(1000); // Esperamos un segundo

  digitalWrite(device_led_red,LOW); // Apagamos todos los led
  digitalWrite(device_led_green,LOW);
  digitalWrite(device_led_blue,LOW);

  delay(1000); // Esperamos un segundo

  digitalWrite(device_led_red,HIGH); //Encendemos los led para crear el color blanco
  digitalWrite(device_led_green,HIGH);
  digitalWrite(device_led_blue,HIGH);

  delay(1000); // Esperamos un segundo

  digitalWrite(device_led_red,LOW); // Apagamos todos los led
  digitalWrite(device_led_green,LOW);
  digitalWrite(device_led_blue,LOW);

  digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
  delay(1000); // Esperamos un segundo
  digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

  Serial.println("Sistema iniciado correctamente"); // Mostramos un mensaje indicando que el sistema se ha iniciado correctamente

}

/* 

{ ----- APPS X-LIGHT ----- }

En este apartado del programa encontraremos las aplicaciones propias del dispositivo X-LIGHT, 
aquí estarán las distintas funciones del dispositivo. Como el selector de color con sus colores 
correspondientes, entre otras futuras aplicaciones/funciones del dispositivo que se vayan creando.

*/

// [ SELECTOR DE COLOR X-LIGHT (MODOS DE COLOR + APP) ]

// EFECTOS STANDARD (COLORES NORMALES Y EFECTO FADE DE ESTOS)

// Fixed-White (Blanco fijo)

void cselector_fixed_white(){

  analogWrite(device_led_red,255); // Encendemos todos los led del dispositivo para crear el color blanco
  analogWrite(device_led_green,255);
  analogWrite(device_led_blue,255);

}

// Blink-White (Parpadeo blanco)

void cselector_blink_white(){

  analogWrite(device_led_red,255); // Encendemos todos los led del dispositivo para crear el color blanco
  analogWrite(device_led_green,255);
  analogWrite(device_led_blue,255);

  delay(500); // Esperamos 500  milisegundos

  analogWrite(device_led_red,0); // Apagamos todos los led del dispositivo
  analogWrite(device_led_green,0);
  analogWrite(device_led_blue,0);

  delay(500); // Esperamos 500  milisegundos

}

// Fade-White (Efecto fade blanco)

void cselector_fade_white(){

  for(int i = 0; i <= 255; i++){ // Bucle for para activar el color blanco

    analogWrite(device_led_red, i);
    analogWrite(device_led_green, i);
    analogWrite(device_led_blue, i);

    delay(10); // Esperamos 10 milisegundos

  }

  delay(1000); // Esperamos un segundo

  for(int i = 255; i >= 0; i--){ // Bucle for para apagar el color blanco

    analogWrite(device_led_red, i);
    analogWrite(device_led_green, i);
    analogWrite(device_led_blue, i);

    delay(10); // Esperamos 10 milisegundos

  }

  delay(1000); // Esperamos un segundo

}

// Fixed-Purple (Morado fijo)

void cselector_fixed_purple(){

  analogWrite(device_led_red,255); // Encendemos los led rojo y azul del dispositivo para crear el color morado
  analogWrite(device_led_green,0);
  analogWrite(device_led_blue,255);

}

// Blink-Purple (Parpadeo morado)

void cselector_blink_purple(){

  analogWrite(device_led_red,255); // Encendemos los led rojo y azul del dispositivo para crear el color morado
  analogWrite(device_led_green,0);
  analogWrite(device_led_blue,255);

  delay(500); // Esperamos 500  milisegundos

  analogWrite(device_led_red,0); // Apagamos todos los led del dispositivo
  analogWrite(device_led_green,0);
  analogWrite(device_led_blue,0);

  delay(500); // Esperamos 500  milisegundos

}

// Fade-Purple (Efecto fade Morado)

void cselector_fade_purple(){

  analogWrite(device_led_green,0); // Mantenemos apagado el led verde del dispositivo

  for(int i = 0; i <= 255; i++){ // Bucle for para activar el color morado

    analogWrite(device_led_red, i);
    analogWrite(device_led_blue, i);

    delay(10); // Esperamos 10 milisegundos

  }

  delay(1000); // Esperamos un segundo

  for(int i = 255; i >= 0; i--){ // Bucle for para apagar el color morado

    analogWrite(device_led_red, i);
    analogWrite(device_led_blue, i);

    delay(10); // Esperamos 10 milisegundos

  }

  delay(1000); // Esperamos un segundo

}

// EFECTOS ESPECIALES (COMBINACIONES DE COLORES)

// RGB

void cselector_rgb_mode(){

  analogWrite(device_led_red,255); // Encendemos led rojo
  delay(500); // Esperamos 500  milisegundos
  analogWrite(device_led_red,0); // Apagamos led rojo

  delay(500); // Esperamos 500  milisegundos
 
  analogWrite(device_led_green,255); // Encendemos led verde
  delay(500); // Esperamos 500  milisegundos
  analogWrite(device_led_green,0); // Apagamos led verde

  delay(500); // Esperamos 500  milisegundos
 
  analogWrite(device_led_blue,255); // Encendemos led azul
  delay(500); // Esperamos 500  milisegundos
  analogWrite(device_led_blue,0); // Apagamos led azul

  delay(500); // Esperamos 500  milisegundos

}

// Semaforo

void cselector_traffic_light(){

  analogWrite(device_led_red, 255); //Apagamos todos los led y encendemos el led rojo
  analogWrite(device_led_green, 0);
  analogWrite(device_led_blue, 0);

  delay(1000); // Esperamos un segundo

  analogWrite(device_led_red, 255); //Apagamos el led azul y encendemos los led rojo y verde para formar amarillo
  analogWrite(device_led_green, 255);
  analogWrite(device_led_blue, 0);

  delay(1000); // Esperamos un segundo

  digitalWrite(device_led_red, 0); //Apagamos todos los led y encendemos el led verde
  digitalWrite(device_led_green, 255);
  digitalWrite(device_led_blue, 0);

  delay(1000); // Esperamos un segundo

}

// Purple Dream

void cselector_purple_dream(){

  analogWrite(device_led_red, 255);
  analogWrite(device_led_blue, 255);

  for(int i = 0; i <= 255; i++){ // Bucle for para activar el verde y convertir los colores a blanco

    analogWrite(device_led_green, i);

    delay(10); // Esperamos 10 milisegundos

  }

  delay(1000); // Esperamos un segundo

  for(int i = 255; i >= 0; i--){ // Bucle for para apagar el color verde y convertir los colores a morado

    analogWrite(device_led_green, i);

    delay(10); // Esperamos 10 milisegundos

  }

  delay(1000); // Esperamos un segundo

}

// Heart Beat

void cselector_heart_beat(){

  analogWrite(device_led_green,0); // Mantenemos apagado el led verde del dispositivo
  analogWrite(device_led_blue,0); // Mantenemos apagado el led azul del dispositivo

  for(int i = 0; i <= 255; i++){ // Bucle for para activar el color rojo

    analogWrite(device_led_red, i);

    delay(10); // Esperamos 10 milisegundos

  }

  delay(1000); // Esperamos un segundo

  for(int i = 255; i >= 0; i--){ // Bucle for para apagar el color rojo

    analogWrite(device_led_red, i);

    delay(10); // Esperamos 10 milisegundos

  }

  delay(1000); // Esperamos un segundo

}

//Selector de color X-LIGHT

void xlight_apps_cselector(){

  // Función de lectura de comandos

  if(SerialBT.available() > 0){

      String device_bluetooth_command = SerialBT.readStringUntil('\n'); // Leemos hasta detectar un salto de línea y lo almacenamos en una variable de tipo String
      device_bluetooth_command.trim(); // Eliminamos posibles espacios en blanco

      if(device_bluetooth_command == "SYSTEM-VERSION"){ // Si recibimos el comando "System-Version"

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Mostrando versión del sistema");
      
        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        system_version_screen(); // Llamamos a la función de versión del sistema

      }else if (device_bluetooth_command == "LED-OFF"){ // Si recibimos el comando "Led-Off"

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Apagando dispositivo");

        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        device_color_mode = "LED-OFF"; // Establecemos el modo de color del dispositivo

      } if(device_bluetooth_command == "FIXED-WHITE"){ // Si recibimos el comando "Fixed-White"

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Modo Fixed-White activado");
      
        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        device_color_mode = "FIXED-WHITE"; // Establecemos el modo de color del dispositivo

      }else if(device_bluetooth_command == "BLINK-WHITE"){ // Si recibimos el comando "Blink-White"

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Modo Blink-White activado");
      
        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        device_color_mode = "BLINK-WHITE"; // Establecemos el modo de color del dispositivo

      }else if(device_bluetooth_command == "FADE-WHITE"){

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Modo Fade-White activado" );
      
        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        device_color_mode = "FADE-WHITE"; // Establecemos el modo de color del dispositivo

      }else if(device_bluetooth_command == "FIXED-PURPLE"){ // Si recibimos el comando "Fixed-Purple"

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Modo Fixed-Purple activado");
      
        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        device_color_mode = "FIXED-PURPLE"; // Establecemos el modo de color del dispositivo

      }else if(device_bluetooth_command == "BLINK-PURPLE"){ // Si recibimos el comando "Blink-Purple"

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Modo Blink-Purple activado");
      
        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        device_color_mode = "BLINK-PURPLE"; // Establecemos el modo de color del dispositivo

      }else if(device_bluetooth_command == "FADE-PURPLE"){

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Modo Fade-Purple activado");
      
        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        device_color_mode = "FADE-PURPLE"; // Establecemos el modo de color del dispositivo

      }else if(device_bluetooth_command == "RGB-MODE"){ // Si recibimos el comando "RGB-Mode"

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Modo RGB activado");

        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        device_color_mode = "RGB-MODE"; // Establecemos el modo de color del dispositivo

      }else if(device_bluetooth_command == "TRAFFIC-LIGHT"){ // Si recibimos el comando "Traffic-Light"

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Modo Traffic-Light activado");

        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        device_color_mode = "TRAFFIC-LIGHT"; // Establecemos el modo de color del dispositivo

      }else if(device_bluetooth_command == "PURPLE-DREAM"){ // Si recibimos el comando "Purple-Dream"

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Modo Purple-Dream activado");

        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo

        device_color_mode = "PURPLE-DREAM"; // Establecemos el modo de color del dispositivo

      }else if(device_bluetooth_command == "HEART-BEAT"){ // Si recibimos el comando "Heart-Beat"

        Serial.println("X-LIGHT DEBUG"); // Mostramos un mensaje por el puerto serie indicando el comando recibido
        Serial.println("");
        Serial.println("Modo Heart-Beat activado");

        digitalWrite(device_buzzer,HIGH); // Encendemos el zumbador del dispositivo, para emitir un pitido
        delay(500); // Esperamos 500 milisegundos
        digitalWrite(device_buzzer, LOW); // Apagamos el zumbador del dispositivo

        delay(1000); // Esperamos un segundo
        
        device_color_mode = "HEART-BEAT"; // Establecemos el modo de color del dispositivo

      }
    }

  // Función selectora de color

  if(device_color_mode == "LED-OFF"){ // Si el modo de color es Led Off

    analogWrite(device_led_red,0); //Apagamos todos los led del dispositivo
    analogWrite(device_led_green,0);
    analogWrite(device_led_blue,0);

  } else if(device_color_mode == "FIXED-WHITE"){ // Si el modo de color es Fixed-White

    cselector_fixed_white(); // Llamamos a la función "Fixed-White" del dispositivo

  }else if(device_color_mode == "BLINK-WHITE"){ // Si el modo de color es Blink-White

    cselector_blink_white(); // Llamamos a la función "Blink-White" del dispositivo

  }else if(device_color_mode == "FADE-WHITE"){ // Si el modo de color es Fade-White

    cselector_fade_white(); // Llamamos a la función "Fade-White" del dispositivo

  }else if(device_color_mode == "FIXED-PURPLE"){ // Si el modo de color es Fixed-Purple

    cselector_fixed_purple(); // Llamamos a la función "Fixed-Purple" del dispositivo

  }else if(device_color_mode == "BLINK-PURPLE"){ // Si el modo de color es Blink-Purple

    cselector_blink_purple(); // Llamamos a la función "Blink-White" del dispositivo

  }else if(device_color_mode == "FADE-PURPLE"){ // Si el modo de color es Fade-Purple

    cselector_fade_purple(); // Llamamos a la función "Fade-Purple" del dispositivo

  }else if(device_color_mode == "RGB-MODE"){ // Si el modo de color es RGB

    cselector_rgb_mode(); // Llamamos a la función "RGB Mode" del dispositivo

  }else if(device_color_mode == "TRAFFIC-LIGHT"){ // Si el modo de color es Traffic-Light

    cselector_traffic_light(); // Llamamos a la función "Traffic Light" del dispositivo

  }else if(device_color_mode == "PURPLE-DREAM"){ // Si el modo de color es Purple-Dream

    cselector_purple_dream(); // Llamamos a la función "Purple-Dream" del dispositivo

  }else if(device_color_mode == "HEART-BEAT"){ // Si el modo de color es Heart-Beat

    cselector_heart_beat(); // Llamamos a la función "Heart-Beat" del dispositivo

  }

}

//{ ----- VOID SETUP Y VOID LOOP DEL PROGRAMA ----- }

void setup() {

  Serial.begin(115200); // Iniciamos el puerto serie a una velocidad de 115200, lo usaremos para realizar funciones de debug 
  SerialBT.begin("X-LIGHT"); // Iniciamos el puerto serie Bluetooth con el nombre X-LIGHT, este será nuestro dispositivo Bluetooth al que debemos conectarnos desde la app

  pinMode(device_led_red,OUTPUT); // Declaramos el led R como salida
  pinMode(device_led_green,OUTPUT); // Declaramos el led G como salida
  pinMode(device_led_blue,OUTPUT); // Declaramos el led B como salida

  pinMode(device_buzzer,OUTPUT); // Declaramos el zumbador como salida

  system_initial_secuence(); // Llamamos a la función de inicio del dispositivo

}

void loop() {

  xlight_apps_cselector(); // Llamamos a la app de selector de color del dispositivo

  delay(100); //Pequeña pausa para evitar problemas con el loop 

}