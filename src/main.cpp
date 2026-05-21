#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <semphr.h>
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

typedef struct {
  unsigned char pin;
  unsigned char linhaLCD;
  SemaphoreHandle_t semEspera;
  SemaphoreHandle_t semLibera;
} parametros_t;

static parametros_t parametros[3] = {
  { A0, 0, NULL, NULL },
  { A1, 1, NULL, NULL },
  { A2, 2, NULL, NULL }
};

static hd44780_I2Cexp lcd;

void vTaskADC(void *pvParameters) {
  parametros_t *params = (parametros_t *) pvParameters;
  unsigned char pinoADC = params->pin;
  unsigned char linha = params->linhaLCD;

  while (true) {
    xSemaphoreTake(params->semEspera, portMAX_DELAY);

    int valorLido = analogRead(pinoADC);
    const char *nomeDaTarefa = pcTaskGetName(NULL);

    Serial.print(nomeDaTarefa);
    Serial.print(": ");
    Serial.println(valorLido);

    lcd.setCursor(0, linha);
    lcd.print(nomeDaTarefa);
    lcd.print(": ");
    lcd.print(valorLido);

    lcd.print("    ");

    xSemaphoreGive(params->semLibera);
  }
}

void setup() {
	Serial.begin(9600);
  int status = lcd.begin(16, 4);
  
  if (status){
    hd44780::fatalError(status);
  }

  SemaphoreHandle_t semA0 = xSemaphoreCreateBinary();
  SemaphoreHandle_t semA1 = xSemaphoreCreateBinary();
  SemaphoreHandle_t semA2 = xSemaphoreCreateBinary();

  parametros[0].semEspera = semA0;
  parametros[0].semLibera = semA1;

  parametros[1].semEspera = semA1;
  parametros[1].semLibera = semA2;

  parametros[2].semEspera = semA2;
  parametros[2].semLibera = semA0;

  xSemaphoreGive(semA0);

  xTaskCreate(vTaskADC, "A0", 128, &parametros[0], 1, NULL);
  xTaskCreate(vTaskADC, "A1", 128, &parametros[1], 1, NULL);
  xTaskCreate(vTaskADC, "A2", 128, &parametros[2], 1, NULL);
}

void loop() {}
