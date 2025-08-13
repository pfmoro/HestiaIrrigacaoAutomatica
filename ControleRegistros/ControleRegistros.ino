#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <Servo.h>

// Configurações de Wi-Fi e MQTT
const char* ssid = "SEU_WIFI";
const char* password = "SUA_SENHA";
const char* mqtt_server = "SEU_BROKER_MQTT.cloud.com"; // Endereço do broker na nuvem
const int mqtt_port = 1883; // Porta padrão do MQTT
const char* mqtt_user = "SEU_USUARIO_MQTT"; // Usuário do broker
const char* mqtt_pass = "SUA_SENHA_MQTT"; // Senha do broker

// Cliente MQTT e Wi-Fi
WiFiClient espClient;
PubSubClient client(espClient);

// Servomotores e pinos
Servo registro1Servo;
Servo registro2Servo;
#define SERVO_PIN_1 D5 // Pino do Servomotor 1
#define SERVO_PIN_2 D6 // Pino do Servomotor 2

// Sensores de posição (Hall)
#define HALL_1_ABERTO D1 // Sensor Hall do Registro 1 (posição aberta)
#define HALL_1_FECHADO D2 // Sensor Hall do Registro 1 (posição fechada)
#define HALL_2_ABERTO D3 // Sensor Hall do Registro 2 (posição aberta)
#define HALL_2_FECHADO D4 // Sensor Hall do Registro 2 (posição fechada)

// Sensor de nível de água (contato) e Relé da Bomba
#define SENSOR_AGUA A0 // Pino do Sensor de Água
#define RELE_BOMBA D7 // Pino do Relé da Bomba
#define LIMITE_AGUA 500 // Limite de leitura analógica do sensor de água (ajuste conforme necessário)

// Tópicos MQTT
#define TOPIC_COMANDO "jardim/irrigacao/comando"
#define TOPIC_STATUS "jardim/irrigacao/status"

// Variáveis de controle
long tempoVazao = 10000; // Tempo de vazão em milissegundos (ex: 10 segundos)
unsigned long tempoInicioVazao = 0;
bool bombaAtiva = false;
int registroAtual = 0; // 0: nenhum, 1: registro 1, 2: registro 2

void setup() {
  Serial.begin(115200);
  pinMode(RELE_BOMBA, OUTPUT);
  digitalWrite(RELE_BOMBA, HIGH); // Relé em LOW = ativado, HIGH = desativado
  
  registro1Servo.attach(SERVO_PIN_1);
  registro2Servo.attach(SERVO_PIN_2);
  
  // Sensores Hall
  pinMode(HALL_1_ABERTO, INPUT_PULLUP);
  pinMode(HALL_1_FECHADO, INPUT_PULLUP);
  pinMode(HALL_2_ABERTO, INPUT_PULLUP);
  pinMode(HALL_2_FECHADO, INPUT_PULLUP);

  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
  
  // Lógica do temporizador de vazão
  if (bombaAtiva && (millis() - tempoInicioVazao >= tempoVazao)) {
    pararIrrigacao();
  }
}

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando em ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi conectado!");
  Serial.println("Endereço IP: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Tentando conexão MQTT...");
    if (client.connect("NodeMCUClient", mqtt_user, mqtt_pass)) {
      Serial.println("conectado!");
      client.subscribe(TOPIC_COMANDO);
    } else {
      Serial.print("falhou, rc=");
      Serial.print(client.state());
      Serial.println(" tentando novamente em 5 segundos...");
      delay(5000);
    }
  }
}

// Função de callback para mensagens MQTT recebidas
void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.print("Mensagem recebida no tópico: ");
  Serial.println(topic);
  Serial.print("Mensagem: ");
  Serial.println(message);

  if (String(topic) == TOPIC_COMANDO) {
    if (message == "REGISTRO1") {
      acionarIrrigacao(1);
    } else if (message == "REGISTRO2") {
      acionarIrrigacao(2);
    }
  }
}

// Função principal de acionamento da irrigação
void acionarIrrigacao(int registro) {
  int nivelAgua = analogRead(SENSOR_AGUA);
  if (nivelAgua < LIMITE_AGUA) {
    client.publish(TOPIC_STATUS, "ERRO: Nivel de agua baixo.");
    return;
  }
  
  if (registro == 1) {
    abrirRegistro(registro1Servo, HALL_1_ABERTO, HALL_1_FECHADO);
  } else if (registro == 2) {
    abrirRegistro(registro2Servo, HALL_2_ABERTO, HALL_2_FECHADO);
  } else {
    return;
  }

  // Acionar a bomba e iniciar o temporizador
  digitalWrite(RELE_BOMBA, LOW); // Liga a bomba
  bombaAtiva = true;
  tempoInicioVazao = millis();
  registroAtual = registro;
  
  client.publish(TOPIC_STATUS, "Irrigacao iniciada.");
}

void pararIrrigacao() {
  digitalWrite(RELE_BOMBA, HIGH); // Desliga a bomba
  bombaAtiva = false;

  if (registroAtual == 1) {
    fecharRegistro(registro1Servo, HALL_1_ABERTO, HALL_1_FECHADO);
  } else if (registroAtual == 2) {
    fecharRegistro(registro2Servo, HALL_2_ABERTO, HALL_2_FECHADO);
  }

  registroAtual = 0;
  client.publish(TOPIC_STATUS, "Irrigacao finalizada.");
}

// Funções de controle dos registros
void abrirRegistro(Servo& servo, int hallAberto, int hallFechado) {
  int pos = 0;
  for (pos = 0; pos <= 180; pos += 1) { // Gira o servo para 180 graus
    servo.write(pos);
    delay(15);
    if (digitalRead(hallAberto) == LOW) { // Confirmação pelo sensor Hall
      break;
    }
  }
  client.publish(TOPIC_STATUS, "Registro aberto.");
}

void fecharRegistro(Servo& servo, int hallAberto, int hallFechado) {
  int pos = 180;
  for (pos = 180; pos >= 0; pos -= 1) { // Gira o servo para 0 graus
    servo.write(pos);
    delay(15);
    if (digitalRead(hallFechado) == LOW) { // Confirmação pelo sensor Hall
      break;
    }
  }
  client.publish(TOPIC_STATUS, "Registro fechado.");
}

