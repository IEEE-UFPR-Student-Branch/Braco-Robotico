
enum ESTADO {
  PARADO,
  FRENTE,
  TRAS
};

ESTADO estadoAtual = PARADO;

// Pinos que controlam o motor driver
const int MotorDriver1 = 13;
const int MotorDriver2 = 14;

// Variáveis do contador
unsigned long tempoInicio = 0;
unsigned long duracaoMovimento = 0;
unsigned long contador = 0;

void setup() {

  pinMode(MotorDriver1, OUTPUT);
  pinMode(MotorDriver2, OUTPUT);

  Serial.begin(115200);
  delay(1000);
  Serial.println("Set up pronto");
  Serial.println("Digite: frente 100 ou tras 100");
}

void loop() {

  // (0) Avaliação das enums e contagem do tempo
  if (estadoAtual != PARADO) {

    contador = millis() - tempoInicio;

    if (contador >= duracaoMovimento) {

      MudarDeEstado(PARADO);

      // Reseta o contador
      contador = 0;
      duracaoMovimento = 0;

      Serial.println("Tempo esgotado. Voltando ao estado PARADO.");
    }
  }

  // (i) Só aceita comandos novos quando estiver PARADO
  if (estadoAtual == PARADO && Serial.available() > 0) {

    String mensagem = Serial.readStringUntil('\n');
    mensagem.trim();

    if (mensagem.length() > 0) {

      Serial.print("Comando recebido: ");
      Serial.println(mensagem);

      // Separa o comando do valor
      int espacoIndex = mensagem.indexOf(' ');

      if (espacoIndex != -1) {

        String comando = mensagem.substring(0, espacoIndex);
        String valorStr = mensagem.substring(espacoIndex + 1);

        comando.trim();
        valorStr.trim();

        long valor = valorStr.toInt();

        if (valor > 0) {

          // Interpreta o texto e identifica o estado correspondente
          ESTADO proximoEstado = interpretarComando(comando);

          if (proximoEstado != PARADO) {

            // Inicia o contador
            duracaoMovimento = valor;
            tempoInicio = millis();
            contador = 0;

            MudarDeEstado(proximoEstado);

            Serial.print("Movimento iniciado por ");
            Serial.print(duracaoMovimento);
            Serial.println(" ms");

          } else {
            Serial.println("Comando desconhecido.");
          }

        } else {
          Serial.println("Informe um tempo valido.");
        }

      } else {
        Serial.println("Use o formato: frente 100 ou tras 100");
      }
    }
  }

  // Descarta comandos enviados durante o movimento
  if (estadoAtual != PARADO) {
    while (Serial.available() > 0) {
      Serial.read();
    }
  }
}

// Interpreta o texto do comando e devolve o estado correspondente
ESTADO interpretarComando(String comando) {

  comando.toLowerCase();

  if (comando == "frente") return FRENTE;
  if (comando == "tras") return TRAS;

  return PARADO;
}

// Muda o estado e controla os pinos do motor driver
void MudarDeEstado(ESTADO estadoNovo) {

  estadoAtual = estadoNovo;

  if (estadoAtual == PARADO) {
    digitalWrite(MotorDriver1, LOW);
    digitalWrite(MotorDriver2, LOW);
    Serial.println("comando parar");
  }
  else if (estadoAtual == FRENTE) {
    digitalWrite(MotorDriver1, HIGH);
    digitalWrite(MotorDriver2, LOW);
    Serial.println("comando frente");
  }
  else if (estadoAtual == TRAS) {
    digitalWrite(MotorDriver1, LOW);
    digitalWrite(MotorDriver2, HIGH);
    Serial.println("comando tras");
  }
}
