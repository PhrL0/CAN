//MEDIDOR FREQUENCIA FFT
//DATA:09/04/2024
//PROGRAMADOR: WILLIAN GUSTAVO
#define sinal A0
const float pi2=6.2831853;
float compare=0;
//sinal 30,5Hz
int leituras[128]={
512,930,993,647,186,3,252,722,1014,879,432,53,64,456,895,1009,700,231,1,205,670,1000,916,488,81,40,401,856,1019,751,280,6,162,616,981,948,544,113,21,346,812,1023,799,331,17,123,560,956,974,600,151,9,294,765,1021,844,385,34,89,504,925,995,655,193,2,245,715,1012,885,440,57,60,448,890,1011,708,238,2,199,662,998,921,496,85,37,393,850,1020,758,287,7,156,608,978,952,552,118,19,339,806,1023,806,339,19,118,552,952,978,608,156,7,287,758,1020,850,393,37,85,496,921,998,662,199,2,238,708,1011,890
};
const byte samples=64;
float X[samples]={0};
float Xj[samples]={0};
unsigned long time;
byte a=0;
byte b=0;
byte atual;

float dt=0.005;
float frequencia=0;
#define LED_PIN 13
bool blinkState = false;

void setup() {
Serial.begin(115200);
Serial.println("Initializing I2C devices...");
Serial.println("Testing device connections...");
}

//FUNÇÃO PARA RETORNAR A POSIÇÃO DO MAIOR NUMERO DE UM ARRAY
int maior(float *array2){
byte maxIndex = 0;
int maxValue = 0;
for(byte i = 0; i < samples/2; i++)
{
    if(array2[i] > maxValue) {
        maxValue = array2[i];
        maxIndex = i;
    }
}
return maxIndex;
}
//###########################################################


void loop() {
  time=micros();
  b=0;
  while(b<samples) {
    if(micros()>=(time+(dt*1000000))){
    leituras[b] = analogRead(sinal);
    time=micros();
    b++;
    }
  };
      //hanning window
      for(b=0;b<samples;b++){
        leituras[b]=leituras[b]*(0.5-(0.5*cos((2*pi2*b)/samples)));
      }
        for(b=0;b<samples;b++){//zerar zerar array
        //X[b]=0;
        //Xj[b]=0;
        }
        for(b=0;b<samples;b++){
          for(a=0;a<samples;a++){
            X[b]+=leituras[a]*cos(-pi2*a*b/samples);
            Xj[b]+=leituras[a]*sin(-pi2*a*b/samples);
          }
        }
        
        for(b=0;b<samples;b++){
          Xj[b]=sqrt(pow(X[b],2)+pow(Xj[b],2)); // frequency magnitude is the square root of the sum of the squares of the real and imaginary parts of a vector
        }

        for(b=0;b<samples/2;b++){
          Xj[b]+=Xj[samples-b];
        }
        Xj[0]=0;
        Xj[1]=0;


        //3 dominant bins
        atual=maior(Xj);
        compare=Xj[atual+1]-Xj[atual-1];
        
        if (compare>1){
          compare=1;
          }else if(compare<-1){
          compare=-1;
          }
        compare+=1;
       
        if(compare<=0){
          frequencia=(((Xj[atual]/Xj[atual-1])-2.)/((Xj[atual]/Xj[atual-1])+1.))+atual;
        }else if(compare==1){
          frequencia=atual;
        }else if(compare>=2){
          frequencia=((2.-(Xj[atual]/Xj[atual+1]))/((Xj[atual]/Xj[atual+1])+1.))+atual;
        }

    frequencia=frequencia*((1./dt)/samples);
    
    Serial.println(frequencia,1);


    // blink LED to indicate activity
    blinkState = !blinkState;
    digitalWrite(LED_PIN, blinkState);
}
