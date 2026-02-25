Smart Blind Stick – ESP32

Overview
This project is an ESP32-based assistive system designed for visually impaired users. It performs real-time obstacle detection and sends emergency alerts 
with GPS location through GSM.

Features
Ultrasonic-based obstacle detection (HC-SR04)
Buzzer alert for nearby objects
Emergency switch trigger (one-time activation logic)
GSM-based SMS alert using SIM900A
GPS location tracking using TinyGPS++
Google Maps link generation

Hardware Components
ESP32
HC-SR04 Ultrasonic Sensor
SIM900A GSM Module
NEO-6M GPS Module
Buzzer
Push Button Switch

System Working
The ultrasonic sensor continuously measures distance.
If the detected distance is below a defined threshold, the buzzer alerts the user.
When the emergency switch is pressed:
GPS coordinates are read.
A Google Maps link is generated.
SMS containing location link is sent via GSM module.
System prevents repeated SMS unless reset.

Communication Interfaces
UART (GSM and GPS modules)
Digital GPIO (Ultrasonic, Buzzer, Switch)

Key Learning Outcomes
UART communication handling
Sensor interfacing
GSM AT command usage
GPS data parsing using TinyGPS++
Embedded system logic control

Author
Avadhut

Pin configuration:-

---------------------GSM-------------------

GSM TX → GPIO 16

GSM RX → GPIO 17


--------------------GPS----------------------------


GPS TX → GPIO 4

GPS RX → Not connected


----------------EMERGENCY SW-----------------------

SW →  GPIO 25


---------------------ULTRASONIC SENSOR----------------------

TRIG → GPIO5  

ECHO → GPIO18  


----------------------SOIL MOISTURE SENSOR-----------------------------

AO → GPIO 34


-----------------------buzzer---------------------------------

GPIO 27


---------------------------VOICEPLAYBACK MODULE-------------------------


playl:-gpio25(ultrasonic) 

