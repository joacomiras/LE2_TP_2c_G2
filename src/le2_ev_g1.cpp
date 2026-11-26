#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "CESJT";
const char* password = "itisjtsmg";

#define ROJO 0
#define AMARILLO 1
#define VERDE 2

AsyncWebServer server(80);

String fondo_s="lightgrey", txt_acc_s="XXXX", tiempo_s="XXs", refresh="";
int leds[3]={32,33,25};
bool alarma=false, led_prendido=false;
int t_act=0,t_ant=0,t_delay=500;
int t=10+1;
const char pagina_template[] PROGMEM= R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset= 'utf-8'>
<meta http-equiv="refresh" content="__REFRESH__">
<title> Controlador de Acceso </title>
<style>
  body{
    background-color: lightgrey;
    text-align: center;
    font-family: Impact, Haettenschweiler, 'Arial Narrow Bold', sans-serif;
    }
    .titulo{
    font-size: 36px;
    text-align: center;
    padding-top: 36px;
    }      
    button{
      width: 110px;
      height: 40px;
      font-weight:bold;
      border-radius: 12px  ;
      text-align: center;
      
    }
    .boton1{
    background-color:red;
    }
    .boton2{
    background-color: green;
    }
    .boton3{
    background-color: orange;
    }
    .estado{
    display: inline-block;
      padding: 30px;
      border: 2px solid black;
      font-size: 32px;
      margin: 30px;
      min-width: 350px;
      border-radius: 12px;
      background-color: __FONDO_DIV__;
    }
    </style>
    </head>
    <body>
    <h1 class= "titulo"> CONTROL DE ACCESO </h1>

    <p>
        <a href= "/cerrar">
        <button class="boton1">CERRAR</button>
        </a>
        <a href= "/habilitar">
        <button class= "boton2">HABILITAR</button>
        </a>

        <a href= "/alarma">
        <button class= "boton3">ALARMA</button>
        </a>

      </p>
      <div class="estado">
        <p> ACCESO: __TXT_ACCESO__</p>
        <p> CIERRE AUTOMATICO EN: __TIEMPO__</p>
      </div>
  </body>
    <html>)rawliteral";

void setup (){
    for(int i=0;i<3;i++) pinMode(leds[i],OUTPUT);
    Serial.begin(115200);
    Serial.print("Conectando a ");
    Serial.println(ssid);
    WiFi.begin(ssid, password);
    // Conexion wifi como antes
    int timeout = 20;
    while (WiFi.status() != WL_CONNECTED && timeout > 0) {
        delay(500);
        Serial.print(".");
        timeout--;
    }

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("\nFallo la conexion. Reiniciando...");
        delay(1000);
        ESP.restart();
    }
    Serial.println("\nWiFi conectado!");
    Serial.print("Dirección IP: http://");
    Serial.println(WiFi.localIP());
    
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        String pagina=pagina_template;
        if(txt_acc_s=="HABILITAR"){
            t--;
            tiempo_s=t;
            if(t==0){
                txt_acc_s="CERRADO";
                refresh="";
                tiempo_s="XXs";
                fondo_s="red";
            }
        }
        pagina.replace("__FONDO_DIV__", fondo_s);
        pagina.replace("__TXT_ACCESO__", txt_acc_s);
        pagina.replace("__TIEMPO__", tiempo_s);
        pagina.replace("__REFRESH__", refresh);

        request->send(200, "text/html", pagina);
    });
    server.on("/cerrar", HTTP_GET, [](AsyncWebServerRequest *request) {
        digitalWrite(leds[ROJO],HIGH);
        digitalWrite(leds[AMARILLO],LOW);
        digitalWrite(leds[VERDE],LOW);
        alarma=false;
        fondo_s="red";
        txt_acc_s="CERRAR";
        refresh="";
        request->redirect("/");
    });
    server.on("/habilitar", HTTP_GET, [](AsyncWebServerRequest *request) {
        digitalWrite(leds[ROJO],LOW);
        digitalWrite(leds[AMARILLO],LOW);
        digitalWrite(leds[VERDE],HIGH);
        alarma=false;
        fondo_s="green";
        txt_acc_s="HABILITAR";
        refresh="1";
        request->redirect("/");
    });
    server.on("/alarma", HTTP_GET, [](AsyncWebServerRequest *request) {
        alarma=true;
        digitalWrite(leds[ROJO],LOW);
        digitalWrite(leds[VERDE],LOW);
        t_ant=t_act;
        fondo_s="yellow";
        txt_acc_s="ALARMA";
        refresh="";
        request->redirect("/");
    });
    server.begin();
}

void loop(){
    t_act=millis();
    if(alarma){
        if(t_act-t_ant>=t_delay){
            t_ant=t_act;
            if(led_prendido){
                digitalWrite(leds[AMARILLO],LOW);
                led_prendido=false;
            }else{
                digitalWrite(leds[AMARILLO],HIGH);
                led_prendido=true;
            }
        }
    }
}