#ifndef MICROSD_H
#define MICROSD_H

///#include "MicroSD.h"
#include <SD.h>
#include <SPI.h>
#include <Arduino.h>
#include "RTC.h"
#include <stdio.h>
#define SD1_CS_PIN 48 //Pin CS para la SD en la esp32
#define SD2_CS_PIN 47 //Pin CS para la SD en la esp32

#define SD_MOSI   37
#define SD_MISO   35
#define SD_SCK    36
File dataFile;
// Declarar el objeto de archivo de la tarjeta SD
extern File dataFile;

void create_header_2()
{
	 
	 // Este pedazo de codigo es para crear una var llamada nombre
	 // en esta se guarda el valor actual para crear distintos csv cada vez
	 // que se use el dispositivo.
	 //
	Serial.println("ENtra en lafuncion ");
	//DateTime tiempo_actual_rtc = rtc.now();
	DateTime tiempo_actual_rtc(2025,10,1,12,134,56);
   char nombre[35];
	Serial.println("Se crea nombre");
	
   sprintf(nombre, "/%04d-%02d-%02d_%02d-hh-%02d-mm.csv", 
            tiempo_actual_rtc.year(), 
            tiempo_actual_rtc.month(), 
            tiempo_actual_rtc.day(),
            tiempo_actual_rtc.hour(), 
            tiempo_actual_rtc.minute());
	
   Serial.print("Nombre del archivo: ");
   Serial.println(nombre);
	 
	 //////////////////////////////////////////////////////////////////////

	 Serial.println("Tarjeta SD inicializada.");
	 
	 dataFile = SD.open(nombre, FILE_WRITE);
	 if (!dataFile) {
			 Serial.println("Error al abrir el archivo en la tarjeta SD.");
			 while (1);
	 }
	 Serial.println("Archivo de datos abierto.");

	 dataFile.println("////////Digitalizador de cuencas////////");
	 dataFile.println("/////////////////////by/////////////////");
	 dataFile.println("////////////////LeufuLab////////////////");
	 dataFile.println("////////////////////////////////////////");
	 dataFile.println("/////////Sample rate= ***///////////////");
	 dataFile.println("////////Fecha: /////////////////////////");
	 dataFile.println(nombre);
	 dataFile.println("////////////////////////////////////////");
	 dataFile.println("////////////////////////////////////////");
	 // Opcionalmente escribir encabezado
	 dataFile.println("Datos; Datos1; TimeSpan(microsSegundo)"); // Cambiado a coma como delimitador
	 dataFile.flush();

	 
}
void create_header()
{
	 
	 // Este pedazo de codigo es para crear una var llamada nombre
	 // en esta se guarda el valor actual para crear distintos csv cada vez
	 // que se use el dispositivo.
	 //
	Serial.println("ENtra en lafuncion ");
	//DateTime tiempo_actual_rtc = rtc.now();
	DateTime tiempo_actual_rtc(2025,10,1,12,134,56);
   char nombre[35];
	Serial.println("Se crea nombre");
	
   sprintf(nombre, "/%04d-%02d-%02d_%02d-hh-%02d-mm.csv", 
            tiempo_actual_rtc.year(), 
            tiempo_actual_rtc.month(), 
            tiempo_actual_rtc.day(),
            tiempo_actual_rtc.hour(), 
            tiempo_actual_rtc.minute());
	
   Serial.print("Nombre del archivo: ");
   Serial.println(nombre);
	 
	 //////////////////////////////////////////////////////////////////////

	 Serial.println("Tarjeta SD inicializada.");
	 
	 dataFile = SD.open(nombre, FILE_WRITE);
	 if (!dataFile) {
			 Serial.println("Error al abrir el archivo en la tarjeta SD.");
			 while (1);
	 }
	 Serial.println("Archivo de datos abierto.");

	 dataFile.println("////////Digitalizador de cuencas////////");
	 dataFile.println("/////////////////////by/////////////////");
	 dataFile.println("////////////////LeufuLab////////////////");
	 dataFile.println("////////////////////////////////////////");
	 dataFile.println("/////////Sample rate= ***///////////////");
	 dataFile.println("////////Fecha: /////////////////////////");
	 dataFile.println(nombre);
	 dataFile.println("////////////////////////////////////////");
	 dataFile.println("////////////////////////////////////////");
	 // Opcionalmente escribir encabezado
	 dataFile.println("Datos; Datos1; TimeSpan(microsSegundo)"); // Cambiado a coma como delimitador
	 dataFile.flush();

	 
}



///Ahora se mantiene abierta la tajeta SD
void initSD1() {
  Serial.println("Inicializando tarjeta SD...");
  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD1_CS_PIN);
  if (!SD.begin(SD1_CS_PIN)) {
	  Serial.println("Error al inicializar la tarjeta SD.");
	  while (1);
  }

  create_header();
	SD1_init =true;
}

//Ahora se mantiene abierta la tajeta SD
void initSD2() {
  Serial.println("Inicializando tarjeta SD...");
  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD2_CS_PIN); 
  if (!SD.begin(SD2_CS_PIN)) {
	  Serial.println("Error al inicializar la tarjeta SD.");
	  while (1);
  }
	
  create_header();
	SD2_init =true;
}










#endif // MICROSD_H
