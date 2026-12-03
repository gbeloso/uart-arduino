int state = 0;
unsigned long tmp = 0;
const int maxPrograms = 10;
byte byte_to_send = 0b10101010;
//int firstTimeState[maxStates];
int programaEmExecucao;
int qtdeEntradas;
int entradasInseridas = 0;
int count = 0;
unsigned long received = 0;
uint16_t program = 0;
uint16_t response = 0;
int numProgramas = 0;
int numProgramasExecing = 0;
String programas[]{
  "SO",
  "Programa 1",
  "Programa 2",
  "Programa 3",
  "Programa 4",
  "Programa 5",
  "Programa 6",
  "Programa 7",
  "Programa 8",
  "Programa 9",
  "Programa 10",
};
int numEntradas [] = {0, 2, 2, 1, 1, 2};
unsigned long executing_program = 0;

const size_t TAM_MAX_FRASE = 80; // Até 79 caracteres + '\0'
char fraseRecebida[TAM_MAX_FRASE];
size_t idxFrase = 0;
bool frasePronta = false;

void lerFraseSerial() {
  while (Serial.available() > 0 && !frasePronta) {
    char c = (char)Serial.read();

    if (c == '\n') {
      fraseRecebida[idxFrase] = '\0'; // Encerra a string C
      idxFrase = 0;
      frasePronta = true;
    } else if (c != '\r') {
      if (idxFrase < TAM_MAX_FRASE - 1) {
        fraseRecebida[idxFrase++] = c;
      }
    }
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial3.begin(9600);
}

unsigned long recebe_processador(){
  tmp = 0;
  while(count < 4){
      if(Serial3.available()){
        tmp = Serial3.read();
        switch(count){
          case 0:
            received = tmp;
            count++;
          break;
          case 1:
            received = tmp << 8 | received;
            count++;
          break;
          case 2:
            received = tmp << 16 | received;
            count++;
          break;
          case 3:
            received = tmp << 24 | received;
            count++;
          break;
        }
      }
    }
    count = 0;
    return received;
}

void envia_ao_processador(int envia){
  envia = envia & 0xFF;
  Serial3.write(envia);
}

void loop() {
  // put your main code here, to run repeatedly:
  
  if(state == 0){
    tmp = recebe_processador();
    program = (uint16_t)(tmp >> 16);
    response = (uint16_t)(tmp & 0xFFFFUL);
    if(program == 0){
      Serial.print("SO reportou que existem ");
      Serial.print(response);
      Serial.println(" prontos para execucao.");
      numProgramas = response;
      state = 1;
    }
  }
  
  else if(state == 1){
    Serial.println("Digite 1 para escolher um programa para executar");
    Serial.println("Digite 2 para escolher mais de um programa para executar com preempcao");
    Serial.println("Digite 3 para mudar o nome de um programa");
    state = 2;
  }
  
  else if(state == 2){
    if(Serial.available()){
      tmp = Serial.parseInt();
      if(tmp == 1){
        envia_ao_processador(tmp);
        tmp = recebe_processador();
        program = (uint16_t)(tmp >> 16);
        response = (uint16_t)(tmp & 0xFFFFUL);
        if((program == 0) && (response == 1)){
          Serial.println("Selecione o programa que deseja executar");
          int i;
          for(i = 1; i <= numProgramas; i++){
            Serial.print(i);
            Serial.print(" - ");
            Serial.println(programas[i]);
          }
          state = 3;
        }
      }
      else if (tmp == 2){
        envia_ao_processador(tmp);
        tmp = recebe_processador();
        program = (uint16_t)(tmp >> 16);
        response = (uint16_t)(tmp & 0xFFFFUL);
        if((program == 0) && ((response >= 1)&&(response <= maxPrograms))){
          Serial.print("Insira a quantidade de programas que deseja executar (ate no maximo ");
          Serial.print(response);
          Serial.println(")");
          state = 6;
        }
      }
      else if (tmp == 3){
        Serial.println("Selecione o programa que deseja modificar o nome");
        state = 9;
      }
      else{
        Serial.println("Selecione uma opcao valida");
      }
    }
  }

  else if(state == 3){
    if(Serial.available()){
      tmp = Serial.parseInt();
      if((tmp >= 1)&&(tmp <= numProgramas)){
        envia_ao_processador(tmp);
        executing_program = tmp;
        state = 4;
      }
      else{
        Serial.println("Selecione uma opcao valida");
      }
    }
  }

  else if (state == 4){
    int i = 0;
    int j = 0;
    while(i < numEntradas[executing_program]){
      if(j == 0){
        Serial.print("Insira a entrada ");
        Serial.print(i+1);
        Serial.print(" do programa ");
        Serial.println(executing_program);
        j = 1;
      }
      if(Serial.available()){
        tmp = Serial.parseInt();
        envia_ao_processador(tmp);
        Serial.print("Enviado valor ");
        Serial.print(tmp);
        Serial.print(" ao programa ");
        Serial.println(executing_program);
        i++;
        j = 0;
      }
    }
    state = 5;
  }

  else if(state == 5){
    tmp = recebe_processador();
    program = (uint16_t)(tmp >> 16);
    response = (uint16_t)(tmp & 0xFFFFUL);
    Serial.print("Programa ");
    Serial.print(((program-400)/300)+1);
    Serial.print(" retornou ");
    Serial.println(response);
    state = 0;
  }

  else if(state == 6){
    if(Serial.available()){
        tmp = Serial.parseInt();
        numProgramasExecing = tmp;
        envia_ao_processador(tmp);
        state = 7;
        int i;
        for(i = 1; i <= numProgramas; i++){
          Serial.print(i);
          Serial.print(" - ");
          Serial.println(programas[i]);
        }
        Serial.println("Insira a ordem dos programas que deseja executar");
    }
  }

  else if(state == 7){
    int i = 0;
    while(i < numProgramasExecing){
      if(Serial.available()){
        tmp = Serial.parseInt();
        envia_ao_processador(tmp);
        i++;
      }
    }
    state = 8;
    count = 0;
  }

  else if (state == 8) {
    if(Serial.available()){
      tmp = Serial.parseInt();
      envia_ao_processador(tmp);
      Serial.print("Enviado valor ");
      Serial.print(tmp);
      Serial.print(" ao programa ");
      Serial.println(executing_program);
    }

    if(Serial3.available()){
      tmp = recebe_processador();
      program = (uint16_t)(tmp >> 16);
      response = (uint16_t)(tmp & 0xFFFFUL);
      if(program != 0){
        Serial.print("Programa ");
        Serial.print(executing_program);
        Serial.print(" enviou valor: ");
        Serial.println(response);
      }
      else{
        if(response != 11){
          Serial.print("SO escalonou programa ");
          response = (((response-400)/300)+1);
          Serial.println(response);
          executing_program = response;
        }
        else{
          Serial.println("SO informou que todos os programas ja executaram.");
          state = 0;
        }
      }
    }
  }

  else if(state == 9){
    if(Serial.available()){
      tmp = Serial.parseInt();
      Serial.println("Insira o novo nome do programa");
      state = 10;
    }
  }

  else if(state == 10){
    lerFraseSerial();

    if (frasePronta) {
      programas[tmp] = String(fraseRecebida);
      Serial.print("Nome do programa: ");
      Serial.print(tmp);
      Serial.print(" modificado para ");
      Serial.println(programas[tmp]);
      frasePronta = false; // Libera para ler a próxima frase
      state = 1;
    }
  }

}
