// Código "Buscador de LED"
// Intentará hacer parpadear el LED en los pines más comunes

// Lista de pines donde podría estar el LED
const int ledPins[] = {2, 5, 12, 13, 16}; 
const int numLeds = sizeof(ledPins) / sizeof(int);

void setup() {
  // Configura todos los pines de la lista como salidas
  for (int i = 0; i < numLeds; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
  
  Serial.begin(115200);
  Serial.println("Buscador de LED iniciado. Parpadeando en varios pines.");
}

void loop() {
  // Enciende todos los LEDs
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(ledPins[i], HIGH);
  }
  delay(1000); // Espera un segundo
  
  // Apaga todos los LEDs
  for (int i = 0; i < numLeds; i++) {
    digitalWrite(ledPins[i], LOW);
  }
  delay(1000); // Espera un segundo
}