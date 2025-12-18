#include <mcp2515.h> //Biblioteca mcp2515 para utilização da comunicação CAN
#include <SPI.h> //Biblioteca SPI para utilização da comunicação SPI
#define Botao 5
#define Botao2 4
struct can_frame canMsg1; //Dados definido como struct canMsg para armazenamento do formato de mensagem CAN
MCP2515 mcp2515(10);//Define qual o pino onde o SPI CS está conectado ao arduino que é o pino 10 por padrão
bool estado1 = 0;
void setup() {

 Serial.begin(9600);
 mcp2515.reset(); //Reseta o mcp2515
 mcp2515.setBitrate(CAN_500KBPS); //Define a taxa de transmissão em 500KBPS
 mcp2515.setNormalMode(); //Define atuação do mcp2515 em modo normal
 pinMode(Botao, INPUT_PULLUP); //Definindo o botão como entrada de sinal
 pinMode(Botao2,INPUT_PULLUP);
}
void loop() {
 if (!digitalRead(Botao)) {
 //antirebote
 while (!digitalRead(Botao)) {
 delay(10);
 }
   //Escravo 1
 canMsg1.can_id = 0x01;
 canMsg1.can_dlc = 1;
 //Mudança de estado
 estado1 = !estado1;
 //Modifica os dados do registrador [0] de acordo com o estado do botão
 if (estado1) {
 canMsg1.data[0] = 0x01;
 Serial.println("Botão 1 pressionado. Enviando: 0x01");
 }
 else {
 canMsg1.data[0] = 0x00;
 }
 //Envio de dados
 mcp2515.sendMessage(&canMsg1); //Instrução para envio de dados/mensagem ao barramento CAN BUS
 }
 /////////////////////////////////////////////////////////////////////////////////////////////////
 if (!digitalRead(Botao2)) {
 //antirebote
 while (!digitalRead(Botao2)) {
 delay(10);
 }
  // Escravo 2
 canMsg1.can_id = 0x02;
 canMsg1.can_dlc = 1;

 estado1 = !estado1;
 //Modifica os dados do registrador [0] de acordo com o estado do botão
 if (estado1) {
 canMsg1.data[0] = 0x01;
 Serial.println("Botão 2 pressionado. Enviando: 0x01");
 }
 else {
 canMsg1.data[0] = 0x00;
 }
 //Envio de dados
 mcp2515.sendMessage(&canMsg1); //Instrução para envio de dados/mensagem ao barramento CAN BUS
 }

 //Receber dados escravo COM4
 if(mcp2515.readMessage(&canMsg1) == MCP2515::ERROR_OK){
  if(canMsg1.can_id == 0x03){
        float temperatura_recebida,humidade_recebida;
        memcpy(&humidade_recebida, canMsg1.data, sizeof(humidade_recebida));
        memcpy(&temperatura_recebida, canMsg1.data + 4, sizeof(temperatura_recebida));
        Serial.print("Temperatura recebida: ");
        Serial.println(temperatura_recebida);
        Serial.print("Humidade recebida: ");
        Serial.println(humidade_recebida); 
  }
 }
}