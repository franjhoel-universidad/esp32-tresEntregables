#include <WiFi.h>
#include <WebServer.h>

// ----- ¡¡¡NO OLVIDES MODIFICAR ESTAS DOS LÍNEAS!!! -----
const char* ssid = "Fran Galaxy S22";      // El nombre de tu red WiFi
const char* password = "franJhoel1234";   // La contraseña de tu WiFi
// -----------------------------------------------------------

// Se crea el objeto servidor en el puerto 80
WebServer server(80);

// --- Función que construye y envía la página HTML ---
void handleRoot() {
  // Calculamos el tiempo que lleva encendido el ESP32 (Uptime)
  unsigned long uptimeMillis = millis();
  unsigned long seconds = uptimeMillis / 1000;
  unsigned long minutes = seconds / 60;
  unsigned long hours = minutes / 60;
  seconds %= 60;
  minutes %= 60;

  // Empezamos a construir la página HTML en una variable de tipo String
  String page = "<!DOCTYPE html><html><head>";
  page += "<meta charset='UTF-8'><meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  page += "<title>Servidor Web ESP32 - Fran Yapo</title>";
  
  // --- Estilos CSS para que se vea bien ---
  page += "<style>";
  page += "body { font-family: Arial, sans-serif; background-color: #f0f2f5; color: #333; display: flex; justify-content: center; align-items: center; height: 100vh; margin: 0; }";
  page += ".container { background-color: #ffffff; padding: 30px; border-radius: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); max-width: 500px; width: 100%; text-align: center; }";
  page += "h1 { color: #0056b3; }";
  page += "h2 { color: #555; border-bottom: 2px solid #0056b3; padding-bottom: 5px; margin-top: 20px;}";
  page += "p { line-height: 1.6; }";
  page += ".data { font-weight: bold; color: #007bff; }";
  page += "</style>";
  
  page += "</head><body>";
  
  // --- Contenido de la página ---
  page += "<div class='container'>";
  page += "<h1>Proyecto de Sistemas Embebidos</h1>";
  
  page += "<h2>Información del Estudiante</h2>";
  page += "<p><strong>Nombre:</strong> <span class='data'>Fran Jhoel Yapo</span></p>";
  page += "<p><strong>Código:</strong> <span class='data'>211818</span></p>";
  
  page += "<h2>Estado del Dispositivo ESP32</h2>";
  page += "<p><strong>Estado:</strong> <span class='data' style='color: green;'>Activo y en línea</span></p>";
  page += "<p><strong>Dirección IP:</strong> <span class='data'>" + WiFi.localIP().toString() + "</span></p>";
  page += "<p><strong>Dirección MAC:</strong> <span class='data'>" + WiFi.macAddress() + "</span></p>";
  page += "<p><strong>Tiempo Activo (Uptime):</strong> <span class='data'>" + String(hours) + "h " + String(minutes) + "m " + String(seconds) + "s</span></p>";
  
  page += "</div>";
  page += "</body></html>";

  // Se envía la página web completa al navegador
  server.send(200, "text/html", page);
}

void setup() {
  Serial.begin(115200);

  // Conexión a WiFi
  WiFi.begin(ssid, password);
  Serial.print("Conectando a la red");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n¡WiFi Conectado!");
  Serial.print("Dirección IP: ");
  Serial.println(WiFi.localIP());

  // Configuración y arranque del servidor web
  server.on("/", handleRoot); // Cuando se visite la página principal, se ejecuta la función handleRoot
  server.begin();
  Serial.println("Servidor HTTP iniciado.");
}

void loop() {
  // El servidor revisa constantemente si hay nuevas peticiones de un navegador
  server.handleClient();
}