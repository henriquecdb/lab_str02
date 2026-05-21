#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <semphr.h>

static SemaphoreHandle_t cont_sem;
static SemaphoreHandle_t mutex;
static int disponivel;
static uint8_t atual = 0; 
static uint8_t anterior = 0;

void vTaskLED(void *pvParameters) {
  int pino = (int)((int *)pvParameters);
  pinMode(pino, OUTPUT);
  
  while (1) {
    if (xSemaphoreTake(cont_sem, 1000 / portTICK_PERIOD_MS) == pdTRUE) {
      xSemaphoreTake(mutex, portMAX_DELAY);
      disponivel--;
      xSemaphoreGive(mutex);
      Serial.println("Ligando LED ");
      for (int i = 0; i < 10; i++) {
        digitalWrite(pino, HIGH);
        vTaskDelay(300 / portTICK_PERIOD_MS);
        digitalWrite(pino, LOW);
        vTaskDelay(300 / portTICK_PERIOD_MS);
      }
      xSemaphoreTake(mutex, portMAX_DELAY);
      disponivel++;
      xSemaphoreGive(mutex);
    } else {
      Serial.print("Esperando LED ");
      Serial.println(pino);
    }
  }
}

void vTaskChave(void *pvParameters) {
  pinMode(4, INPUT);

  while (1) {
    atual = digitalRead(4);
    if ((atual == 1) && (anterior == 0)) {
      xSemaphoreTake(mutex, portMAX_DELAY);
      if (disponivel > 0) {
        if (xSemaphoreGive(cont_sem) == pdTRUE) {
          Serial.println("Liberado .....");
        } else {
          Serial.println("Nenhum disponivel .....");
        }
      } else {
        Serial.println("Nenhum disponível .....");
      }
      xSemaphoreGive(mutex);
    }

    anterior = atual;
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void setup() {
  Serial.begin(9600);

  disponivel = 4;
  cont_sem = xSemaphoreCreateCounting(disponivel, 0);

  mutex = xSemaphoreCreateMutex();

  xTaskCreate(vTaskLED, "LED5", 128, (void *)5, 1, NULL);
  xTaskCreate(vTaskLED, "LED6", 128, (void *)6, 1, NULL);
  xTaskCreate(vTaskLED, "LED7", 128, (void *)7, 1, NULL);
  xTaskCreate(vTaskLED, "LED8", 128, (void *)8, 1, NULL);
  xTaskCreate(vTaskChave, "chave", 128, NULL, 2, NULL);
}

void loop() {}
