// Définir les broches des lignes (souvent les cathodes)
#define ROW_1 2
#define ROW_2 3
#define ROW_3 4
#define ROW_4 5
#define ROW_5 6
#define ROW_6 7
#define ROW_7 8
#define ROW_8 9

// Définir les broches des colonnes (souvent les anodes)
#define COL_1 10
#define COL_2 11
#define COL_3 12
#define COL_4 13
#define COL_5 A0
#define COL_6 A1
#define COL_7 A2
#define COL_8 A3

// Définir les broches du joystick
#define JOY_X A4
#define JOY_Y A5

// Tableaux pour les lignes et colonnes
const byte rows[8] = {ROW_1, ROW_2, ROW_3, ROW_4, ROW_5, ROW_6, ROW_7, ROW_8};
const byte cols[8] = {COL_1, COL_2, COL_3, COL_4, COL_5, COL_6, COL_7, COL_8};

void setup() {
  Serial.begin(9600);

  // Initialiser les broches de la matrice
  for (int i = 0; i < 8; i++) {
    pinMode(rows[i], OUTPUT);
    pinMode(cols[i], OUTPUT);
  }

  clearMatrix();
}

void loop() {
  // Lire les valeurs du joystick
  int xValue = analogRead(JOY_X);
  int yValue = analogRead(JOY_Y);

  // Afficher dans le moniteur série pour débogage
  Serial.print("X: ");
  Serial.print(xValue);
  Serial.print(" | Y: ");
  Serial.println(yValue);

  // Exemple simple : allumer une LED centrale qui "bouge"
  int row = map(yValue, 0, 1023, 0, 7);  // joystick haut/bas = lignes
  int col = map(xValue, 0, 1023, 0, 7);  // joystick gauche/droite = colonnes

  clearMatrix();

  digitalWrite(rows[row], LOW);
  digitalWrite(cols[col], HIGH);

  delay(100); // petite pause pour éviter un clignotement trop rapide
}

void clearMatrix() {
  for (int i = 0; i < 8; i++) {
    digitalWrite(rows[i], HIGH); // désactive ligne
    digitalWrite(cols[i], LOW);  // désactive colonne
  }
}
