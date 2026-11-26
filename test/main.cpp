#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>


const char* ssid = "CESJT";
const char* password = "itisjtsmg";

String tiempo_s="XXs",pausa_s="PAUSAR/CONTINUAR",estado_s="ESPERANDO";
String fondo_s="light-grey", txt_s="black", fondo_p_s="light-grey";
String refresh="";

bool contar=false, pausar=false;

unsigned int t=0;

// Servidor Asíncrono 
AsyncWebServer server(80);



// HTML -> no cambia
const char pagina_template[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">

  <meta http-equiv="refresh" content="__REFRESH__">

  <title>Controlador Temporizador</title>

  <style>

    body {
      background-color: __FONDO_PAG__;
      text-align: center;
      font-family: Arial, sans-serif;
      padding-top: 30px;
    }

    .titulo {
      font-family: Impact;
      font-weight: bold;
      font-size: 36px;
      color: #2c3e50;
    }

    .botones {
      margin: 30px;
    }

    .boton {
      width: 80px;
      height: 40px;
      color: black;
      font-weight: bold;
      border: 2px solid black;
      border-radius: 10px;
      margin: 5px;
      cursor: pointer;
    }

    .diez {
      background-color: yellow;
    }

    .treinta {
      background-color: orange;
    }

    .unminuto {
      background-color: green;
    }

    .display {
      display: inline-block;
      padding: 30px;
      border: 2px solid black;
      font-size: 32px;
      background-color: __FONDO__;
      color: __COLOR__;
      margin: 30px;
      min-width: 350px;
      border-radius: 12px;
    }

    .estado {
      font-size: 24px;
      margin: 20px;
    }

    .control {
      width: 180px;
      height: 50px;
      font-weight: bold;
      border: 2px solid black;
      border-radius: 10px;
      margin: 10px;
      cursor: pointer;
    }

    .pausa {
      background-color: #3498db;
      color: white;
    }

    .cancelar {
      background-color: #c0392b;
      color: white;
    }

  </style>
</head>

<body>

  <h1 class="titulo">CONTROLADOR TEMPORIZADOR</h1>

  <div class="botones">

    <a href="/10s">
      <button class="boton diez">10s</button>
    </a>

    <a href="/30s">
      <button class="boton treinta">30s</button>
    </a>

    <a href="/60s">
      <button class="boton unminuto">1min</button>
    </a>

  </div>

  <div class="display">
    Tiempo restante: __TIEMPO__
  </div>

  <div class="estado">
    ESTADO: <b>__ESTADO__</b>
  </div>

  <div>

    <a href="/pausa">
      <button class="control pausa">
        __TXT_P_S__
      </button>
    </a>

    <a href="/cancelar">
      <button class="control cancelar">
        CANCELAR
      </button>
    </a>

  </div>

</body>
</html>)rawliteral";

void setup() {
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
    String pagina = pagina_template; //hago una variable para no modificar a la original
    if((contar)){
      if(pausar){
        refresh="";
      }
      else{
      refresh="1";
      pausa_s="PAUSAR";
      estado_s="CONTANDO";
      t--;
      tiempo_s=t;
      if(t>10){ fondo_s="white"; txt_s="black"; }
      else if((t<=10)&&(t>5)) fondo_s="#f1c40f"; 
      else if ((t<=5) && (t>0)){
        if(t%2){ fondo_s="red";txt_s="black"; }
        else{ fondo_s="black";txt_s="red";}
      }
      else if(t==0){ 
      tiempo_s="TIEMPO FINALIZADO";
      refresh="";
      estado_s="ESPERANDO";
      txt_s="white";
      contar=false;
  }
      }
    }else{
      refresh="";
      tiempo_s="XXs";
      estado_s="ESPERANDO";
      fondo_s="white";
    }
    
    
    pagina.replace("__TIEMPO__",tiempo_s);
    pagina.replace("__ESTADO__",estado_s);
    pagina.replace("__REFRESH__",refresh);
    pagina.replace("__TXT_P_S__",pausa_s);
    pagina.replace("__FONDO__",fondo_s);
    pagina.replace("__COLOR__",txt_s);
    request->send(200, "text/html", pagina);
  });

  server.on("/10s", HTTP_GET, [](AsyncWebServerRequest *request) {
    t=10+1;
    contar=true;
    request->redirect("/"); //lo mando a la ruta (/)
  });
  
  server.on("/30s", HTTP_GET, [](AsyncWebServerRequest *request) {
    t=30+1;
    contar=true;
    request->redirect("/"); //lo mando a la ruta (/)
  });
  
  server.on("/60s", HTTP_GET, [](AsyncWebServerRequest *request) {
    contar=true;
    t=60+1;
    request->redirect("/"); //lo mando a la ruta (/)
  });

  server.on("/pausa", HTTP_GET, [](AsyncWebServerRequest *request) {
    if(pausa_s=="PAUSAR") {
      pausa_s="COMENZAR";
      estado_s="PAUSADO";
      pausar=true;
    }else {
      pausa_s="PAUSAR"; 
      estado_s="CONTANDO";
      pausar=false;
    }
    request->redirect("/"); //lo mando a la ruta (/)
  });
  server.on("/cancelar", HTTP_GET, [](AsyncWebServerRequest *request) {
    contar=false;
    request->redirect("/"); //lo mando a la ruta (/)
  });

  // Iniciar servidor
  server.begin();
}

void loop() {

}