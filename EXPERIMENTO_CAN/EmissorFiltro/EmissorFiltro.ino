#include <mcp2515.h> //Biblioteca mcp2515 para utilização da comunicação CAN
#include <SPI.h> //Biblioteca SPI para utilização da comunicação SPI
#define Botao 5
struct can_frame canMsg1; //Dados definido como struct canMsg para armazenamento do formato de mensagem CAN
MCP2515 mcp2515(10);//Define qual o pino onde o SPI CS está conectado ao arduino que é o pino 10 por padrão
bool estado = 0;
void setup() {
 canMsg1.can_id = 0x01;
 canMsg1.can_dlc = 1;
 canMsg1.data[0] = 0x00;
 mcp2515.reset(); //Reseta o mcp2515
 mcp2515.setBitrate(CAN_125KBPS); //Define a taxa de transmissão em 125KBPS
 mcp2515.setNormalMode(); //Define atuação do mcp2515 em modo normal
 pinMode(Botao, INPUT_PULLUP); //Definindo o botão como entrada de sinal
}
void loop() {
 if (!digitalRead(Botao)) {
 //antirebote
 while (!digitalRead(Botao)) {
 delay(10);
 }
 //Mudança de estado
 estado = !estado;
 //Modifica os dados do registrador [0] de acordo com o estado do botão
 if (estado) {
 canMsg1.data[0] = 0x01;
 }
 else {
 canMsg1.data[0] = 0x00;
 }
 //Envio de dados
 mcp2515.sendMessage(&canMsg1); //Instrução para envio de dados/mensagem ao barramento CAN BUS
 }
}