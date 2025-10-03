#include <DHT.h>
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = ""; 

#define mqttServer "192.168.1.229"
#define mqttPort  1883
#define mqttUser  "test"
#define mqttPassword  "1234"
const char* mqtt_pub_topic = "topic/temp";

const int DHT_PIN = 15;
DHT dht(DHT_PIN, DHT22);

WiFiClient espClient;
PubSubClient mqttClient(espClient);

String msg;
float temp_str, hum_str;

void read_Sensor() {
    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    temp_str = temp;
    hum_str = hum;
}

void publishTemperature() {
    String payload_temp = String(temp_str, 2);
    String payload_hum = String(hum_str, 2);
    
    String json = "{\"temp\":" +  payload_temp + ",\"hum\":" + payload_hum + "}";

    if(mqttClient.publish(mqtt_pub_topic, json.c_str())){
      Serial.print("Published JSON : ");
      Serial.println(json);
    } else {
      Serial.println("JSON PUBLISH failed");
    }
    
}

void reconnect() {
  while (!mqttClient.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (mqttClient.connect("ESP32_Temp_Client", mqttUser, mqttPassword)) {
      Serial.println("connected!");
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" trying again in 5 seconds");
      delay(5000);
    }
  }
}


void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  dht.begin();    

  Serial.print("Connecting to WiFi ");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  //MQTT Broker
  mqttClient.setServer(mqttServer, mqttPort);
}

void loop() {
  reconnect();
  mqttClient.loop();
  publishTemperature();
  read_Sensor();

  Serial.println("Temp: " + String(temp_str, 2) + "°C");
  Serial.println("Humidity: " + String(hum_str, 1) + "%");
  Serial.println("---");
  delay(5000); 
}

/*void publishTemperature() {
    String payload_temp = String(temp_str, 2);
    String payload_hum = String(hum_str, 2);
    
    if(mqttClient.publish(mqtt_pub_topic, payload_temp.c_str())) {
        Serial.print("Published to topic: ");
        Serial.print(mqtt_pub_topic);
        Serial.print(" with data: ");
        Serial.println(payload_temp);
    } else {
        Serial.println("Temp MQTT Publish failed.");
    }

    if(mqttClient.publish(mqtt_pub_topic, payload_hum.c_str())) {
      Serial.print("Published to topic: ");
        Serial.print(mqtt_pub_topic);
        Serial.print(" with data: ");
        Serial.println(payload_hum);
    }
}*/