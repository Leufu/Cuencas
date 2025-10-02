#ifndef TASKS_g
#define TASKS_H

#include <Arduino.h>

//#include "Tasks.h"
#include "ADS.h"
#include "MicroSD.h"
#include "RTC.h" // Incluir el archivo de inicialización del RTC
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

//#include <RTClib.h>
#include <RTClib.h>
#include <cstdint>


#define QUEUE_LENGTH 1024 * 1//Prueba de la queue entre leer y escribir
#define SAMPLE_RATE_HZ 1600  
#define numero_de_muestras 1600
// Manejo global de la cola
QueueHandle_t dataQueue;
TaskHandle_t mqtt_handle;

typedef struct 
{
    int16_t adcValue1;    // Valor del ADC1 Canal 0-1
    int16_t adcValue2;    // Valor del ADC1 Canal 2-3
    //int16_t adcValue3;    // Valor del ADC2 Canal 0-1
    uint32_t timestamp;   // Marca de tiempo (en milisegundos) Puede ir el RTC 
} DataSample;

//variable para tomar un dato de ADC que no se guardará
int16_t Var_basura;

/////////////////////////

// Prototipos de funciones para tareas
void vTaskADS(void *pvParameters);
void vTaskSD(void *pvParameters);
void vTaskMqtt(void*pvParameters);
//Función para calcular el tiempo de 860 muestras
void calcularTiempoCada860Muestras() {
  static unsigned long startTime = micros();  // Tiempo de inicio de la medición
  static int muestraContador = 0;  // Contador de muestras

  muestraContador++;

  // Verifica si hemos alcanzado 860 muestras
  if (muestraContador >= numero_de_muestras)
  {
    unsigned long endTime = micros();  // Tiempo actual
    float tiempoSegundos = (endTime - startTime) / 1e6;  // Convertir de microsegundos a segundos

    // Mostrar el tiempo transcurrido en segundos
    Serial.print("Tiempo para 860 muestras: ");
    Serial.print(tiempoSegundos, 5);  //5 decimales
    Serial.println(" segundos");

    // Reiniciar el contador de muestras y el tiempo de inicio
    muestraContador = 0;
    startTime = micros();
  }
}

void initTasks() {
  Serial.println("Creando cola de datos...");
  // Crear la cola
  // se modifica el sizeof para que tenga el tamaño del struct 
  dataQueue = xQueueCreate(QUEUE_LENGTH, sizeof(DataSample));
  //by pp
  //////////////////////////////////////////////////////////////
  if (dataQueue == NULL) {
    Serial.println("Error al crear la cola de datos.");
    while (1);
  }
  Serial.println("Cola de datos creada.");

  // Crear tareas
  Serial.println("Creando tareas...");
  xTaskCreatePinnedToCore(vTaskADS, "TaskADS", 4096*2, NULL, 10, &adcTaskHandle, 0); //Core 0, 4096 tamaño del stack de la tarea
  xTaskCreatePinnedToCore(vTaskMqtt, "TaskMqtt", 4096*2, NULL, 10, &mqtt_handle, 0); //Core 0, 4096 tamaño del stack de la tarea
  //xTaskCreatePinnedToCore(vTaskSD, "TaskSD", 4096*2, NULL, 5, NULL, 1); //Core 1
  Serial.println("Tareas creadas.");
}

//Task send data to Mqqt server
void vTaskMqtt(void*pvParameters)
{
  Serial.println("vTaskMqtt iniciada.");
	DataSample sample;
	while(1)
	{
    	if (xQueueReceive(dataQueue, &sample, portMAX_DELAY) == pdPASS) 
		{
			
    		client.publish("test/adc1", String(sample.adcValue1).c_str());
    		client.publish("test/adc2", String(sample.adcValue2).c_str());
    		client.publish("test/timestamp", String(sample.timestamp).c_str());
		
		}
		vTaskDelay(pdMS_TO_TICKS(100));		
	}

}


// Tarea de lectura
void vTaskADS(void *pvParameters) {
  Serial.println("vTaskADS iniciada.");
  (void)pvParameters;
  /*const TickType_t xFrequency = pdMS_TO_TICKS(1);  // 1ms de delay (menor tiempo no se puede con el delay de software)
  TickType_t xLastWakeTime = xTaskGetTickCount();*/

  while (1) 
  {
	  //ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
	  //
     // Leer el valor del ADC
  	  //adc_1.setConvRate(ADS1015_3300_SPS);
	  DataSample sample;
	  //sample.timestamp = millis();  // Registrar marca de tiempo(opcional)
     sample.adcValue1 = readRawChannel(adc_1, ADS1015_COMP_0_1); // Canal 0-1 del ADC 1
      sample.adcValue2 = readRawChannel(adc_1, ADS1015_COMP_2_3); // Canal 2-3 del ADC 1
        //sample.adcValue3 = readRawChannel(adc_2, ADS1015_COMP_0_1); // Canal 0-1 del ADC 2
    		//Var_basura= readRawChannel(adc_2, ADS1015_COMP_0_3);
		sample.timestamp=esp_timer_get_time();	

    //calcularTiempoCada860Muestras();

       // Enviar el valor a la cola
      if (xQueueSend(dataQueue, &sample, portMAX_DELAY) != pdPASS) {Serial.println("La cola de datos está llena. Muestra perdida.");}
		
    // Esperar para el siguiente ciclo
   // vTaskDelayUntil(&xLastWakeTime, xFrequency);
  }
}

// Tarea de escritura
void vTaskSD(void *pvParameters) {
  Serial.println("vTaskSD iniciada.");
  (void)pvParameters;
  const size_t BUFFER_SIZE = 512*1;  // Prueba del buffer con 512bytes
  DataSample buffer[BUFFER_SIZE];  // Buffer para almacenar muestras antes de escribir
  size_t index = 0;

  while (1) {
    
    DataSample sample;
    // Recibir datos de la cola
    if (xQueueReceive(dataQueue, &sample, portMAX_DELAY) == pdPASS) {
   
      // Guardar en el buffer
      buffer[index++] = sample;

   // Si el buffer está lleno, escribir en la tarjeta SD
      if (index >= BUFFER_SIZE) {
        Serial.println("Buffer lleno. Escribiendo en tarjeta SD...");
        // Escribir datos en la tarjeta SD
        for (size_t i = 0; i < BUFFER_SIZE; i++) {
           dataFile.print(buffer[i].adcValue1);
           dataFile.print(";");
           dataFile.print(buffer[i].adcValue2);
           dataFile.print(";");
			  dataFile.print(buffer[i].timestamp);
           dataFile.println(";");


           //dataFile.println(buffer[i].adcValue3);
         // dataFile.println(buffer[i]);    // Valor del ADC     
        }
        dataFile.flush();  // Asegurar que los datos se escriben en la tarjeta SD
        Serial.println("Datos escritos en la tarjeta SD.");


        // Reiniciar índice
        index = 0;
      }
    }
  }
}


#endif // TASKS_H
