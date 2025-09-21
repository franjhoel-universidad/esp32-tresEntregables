#include <WiFi.h>

// ----- ¡¡¡MUY IMPORTANTE: MODIFICA ESTAS DOS LÍNEAS!!! -----
const char* ssid = "Fran Galaxy S22";     // Pon aquí el nombre exacto de tu red WiFi
const char* password = "franJhoel1234";  // Pon aquí la contraseña de tu WiFi
// ---------------------------------------------------------

void setup() {
  // Inicia la comunicación con la computadora para poder ver mensajes
  Serial.begin(115200);
  delay(10); // Una pequeña pausa

  Serial.println();
  Serial.print("Conectando a la red: ");
  Serial.println(ssid);

  // Inicia la conexión WiFi
  WiFi.begin(ssid, password);

  // Bucle de espera: se queda aquí hasta que se conecta
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print("."); // Imprime un punto cada medio segundo para mostrar que está trabajando
  }

  Serial.println("");
  Serial.println("¡WiFi Conectado!");
  Serial.println("La dirección IP de mi ESP32 es: ");
  Serial.println(WiFi.localIP()); // Imprime la dirección IP que le dio el router
}

void loop() {
  // Dejamos el loop vacío por ahora. La conexión ya está hecha.
}