#include <mcp2515.h> // Biblioteca mcp2515 para utilização da comunicação CAN
#include <SPI.h> // Biblioteca SPI para utilização da comunicação SPI
#define Led 5 // Pino do LED

struct can_frame canMsg; // Dados definido como struct canMsg para armazenamento do formato de mensagem CAN
MCP2515 mcp2515(53); // Define qual o pino onde o SPI CS está conectado ao arduino

void setup() {
    Serial.begin(9600);
    mcp2515.reset(); // Reseta o mcp2515
    mcp2515.setBitrate(CAN_125KBPS); // Define a taxa de transmissão em 125KBPS
    mcp2515.setNormalMode(); // Define atuação do mcp2515 em modo normal
    mcp2515.setFilter(MCP2515::RXF0, false, 0x0001);
    pinMode(Led, OUTPUT); // Definindo o LED como saída
}

void loop() {
    if (mcp2515.readMessage(&canMsg) == MCP2515::ERROR_OK) {
        Serial.print("ID Recebido: ");
        Serial.println(canMsg.can_id, HEX); // Imprimir o ID recebido
        
        Serial.print("Dados Recebidos: ");
        Serial.println(canMsg.data[0], HEX); // Imprimir os dados recebidos
        
        if (canMsg.can_id == 0x01) { // Verifica se o ID é o esperado
            // Processa a mensagem sabendo que é a que você quer
            if (canMsg.data[0] == 0x01) {
                digitalWrite(Led, HIGH); // Liga o LED
                delay(100); // Aguardar 100ms
            } else {
                digitalWrite(Led, LOW); // Desliga o LED
            }
        }
    } else {
        Serial.println("Erro ao ler a mensagem."); // Mensagem de erro
    }
    
}
