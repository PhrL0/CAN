#include <mcp2515.h> //Biblioteca mcp2515 para utilização da comunicação CAN
#include <SPI.h> //Biblioteca SPI para utilização da comunicação SPI
#define Led 5
#include "DHT.h"
#define DHTPIN 10
#define DHTTYPE DHT22 

DHT dht(DHTPIN, DHTTYPE);

struct can_frame canMsg; //Dados definido como struct canMsg para armazenamento do formato de mensagem CAN
MCP2515 mcp2515(53); //Define qual o pino onde o SPI CS está conectado ao arduino que é o pino 10 por padrão


void setup() {
  Serial.begin(9600);
 mcp2515.reset(); //Reseta o mcp2515
 mcp2515.setBitrate(CAN_500KBPS); //Define a taxa de transmissão em 125KBPS
 mcp2515.setNormalMode(); //Define atuação do mcp2515 em modo normal
 pinMode(Led, OUTPUT); //Definindo o botão como saída de sinal
 dht.begin();
}
void loop() {
 if (mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {
  if(canMsg.can_id == 0x01){
    if(canMsg.data[0] == 0x01){ //Modifica o estado do LED de acordo com o valor do registrador
      //Serial.print("Led acesso pelo botao 1");
      //digitalWrite(Led,HIGH); //Ativando o Led com estado de nível lógico alto

      float h = dht.readHumidity();
      float t = dht.readTemperature();

      canMsg.can_id = 0x03;
      canMsg.can_dlc = 8;

      memcpy(canMsg.data, &h, sizeof(t));  // Copiando a variável para os dados
      memcpy(canMsg.data + 4, &t,sizeof(h));
      // Enviar a mensagem
      MCP2515::ERROR err = mcp2515.sendMessage(&canMsg);
      if (err == MCP2515::ERROR_OK) {
          Serial.println("Mensagem enviada com sucesso!");
          Serial.println(t);
          Serial.println(h);
      } else {
          Serial.println("Erro ao enviar mensagem.");
      }


  } else{
      digitalWrite(Led,LOW); //Desativando o Led com estado de nível lógico baixo
  }
 }
 }
}