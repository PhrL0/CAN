#include <mcp2515.h> //Biblioteca mcp2515 para utilização da comunicação CAN
#include <SPI.h> //Biblioteca SPI para utilização da comunicação SPI
#define Led 5
struct can_frame canMsg; //Dados definido como struct canMsg para armazenamento do formato de mensagem CAN
MCP2515 mcp2515(53); //Define qual o pino onde o SPI CS está conectado ao arduino que é o pino 10 por padrão
void setup() {
  Serial.begin(9600);
 mcp2515.reset(); //Reseta o mcp2515
 mcp2515.setBitrate(CAN_500KBPS); //Define a taxa de transmissão em 125KBPS
 mcp2515.setFilter(MCP2515::RXF0, false, 0x100); 
 mcp2515.setNormalMode(); //Define atuação do mcp2515 em modo normal
 pinMode(Led, OUTPUT); //Definindo o botão como saída de sinal
}
void loop() {
 if (mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {
  if(canMsg.can_id == 0x02){
    if(canMsg.data[0] == 0x01){ //Modifica o estado do LED de acordo com o valor do registrador
      Serial.print("Led acesso pelo botao 2");
      digitalWrite(Led,HIGH); //Ativando o Led com estado de nível lógico alto
  } else{
      digitalWrite(Led,LOW); //Desativando o Led com estado de nível lógico baixo
  }
 }
 }
}