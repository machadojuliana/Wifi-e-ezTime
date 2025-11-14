#include <Arduino.h>
#include <WiFi.h>
#include <ezTime.h>

//prototipar as funcoes
void conexaoWifi();
void reconexaoWifi();

const char *SSID = "SALA 25";
const char *SENHA = "info@134";
const unsigned long tempoEsperaConexao = 5000;
const unsigned long tempoEsperaReconexao = 5000;

Timezone sp;

void setup() {
  Serial.begin(115200);

  conexaoWifi();

  waitForSync();

  sp.setLocation("America/Sao_Paulo");
  //sp.setPosix("UTC-3");

   Serial.println(sp.dateTime("\\H\\o\\j\\e é l, d \\d\\e F \\d\\e Y, \\a\\g\\o\\r\\a \\s\\a\\o H:i:s - a/A T"));

   if (minuteChanged())
 {
   Serial.println(sp.dateTime("\\H\\o\\j\\e é l, d \\d\\e F \\d\\e Y, \\a\\g\\o\\r\\a \\s\\a\\o H:i:s - a/A T"));
 }
}

void loop() {
  reconexaoWifi();
}

void conexaoWifi() {
    Serial.printf("Conectando ao Wifi: %s", SSID);

    WiFi.begin(SSID, SENHA);

    unsigned long tempoInicialWifi = millis();

    while (WiFi.status() != WL_CONNECTED && millis () - tempoInicialWifi < tempoEsperaConexao)
    {
      Serial.print(".");
      delay(500);
    }

    if (WiFi.status() == WL_CONNECTED)
    {
      Serial.println("Wifi conectado com sucesso!");
      Serial.print("Endereço IP: ");
      Serial.println(WiFi.localIP());
    }else
    {
      Serial.println("Falha ao se conectar");
    }
  }

 void reconexaoWifi(){
  unsigned long tempoAtual = millis ();
  unsigned long tempoUltimaConexao = 0;

  if (tempoAtual - tempoUltimaConexao > tempoEsperaReconexao)
  {
    if(WiFi.status() != WL_CONNECTED)
    {
      Serial.println("Conexao Wifi perdida");
      conexaoWifi();
    }
    tempoUltimaConexao = tempoAtual;
  }
 }