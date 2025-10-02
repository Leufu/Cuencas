
#include <WiFi.h>
#include <PubSubClient.h>

// ===== Configuración WiFi =====
const char* ssid = "Wifi_Leufulab";
const char* password = "LeufuWifi25";

// ===== Configuración MQTT =====
const char* mqtt_server = "168.232.167.231"; // o la IP/DNS de tu broker
const int   mqtt_port   = 1883;
const char* mqtt_user   = "cuencas";
const char* mqtt_pass   = "cuencas";

// ===== Objetos globales =====
WiFiClient espClient;
PubSubClient client(espClient);

// ===== Callback al recibir mensaje =====
void callback(char* topic, byte* message, unsigned int length) {
  Serial.print("Mensaje en [");
  Serial.print(topic);
  Serial.print("]: ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)message[i]);
  }
  Serial.println();
}

// ===== Conexión WiFi =====
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando a ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

	Wifi_init=true;
}

// ===== Conexión MQTT =====
void reconnect() {
  // Loop hasta que logre conectarse
  while (!client.connected()) {
    Serial.print("Intentando conexión MQTT...");
    // ID único para el cliente
    String clientId = "ESP32S3-" + String(random(0xffff), HEX);

    // Conectar con user/pass
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("conectado!");
      // Suscribirse a un topic
      client.subscribe("test/topic");
    } else {
      Serial.print("falló, rc=");
      Serial.print(client.state());
      Serial.println(" intentando de nuevo en 5s");
      delay(5000);
    }
  }
}


void InitWifiMqtt()
{
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback); 

  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Publicar cada 5s
  static unsigned long lastMsg = 0;
  //if (millis() - lastMsg > 5000) {
    //lastMsg = millis();
    String msg = "Hola desde ESP32-S3";
    client.publish("test/topic", msg.c_str());
  		Mqtt_init=true;
  //}

}
