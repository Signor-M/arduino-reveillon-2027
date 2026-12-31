#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int BUZZER_PIN = 12;
const int BUTTON_PIN = 13;

void dessinerDoubleCadre()
{
    display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
    display.drawRect(2, 2, SCREEN_WIDTH - 4, SCREEN_HEIGHT - 4, SSD1306_WHITE);
}

void afficherCentre(const char *texte, int y, int taille)
{
    int largeurTexte = (int)strlen(texte) * 6 * taille;
    int margeMin = 6;
    int x = (SCREEN_WIDTH - largeurTexte) / 2;
    if (x < margeMin)
        x = margeMin;

    display.setTextSize(taille);
    display.setCursor(x, y);
    display.print(texte);
}

void setup()
{
    Serial.begin(9600);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(BUZZER_PIN, OUTPUT);

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
    {
        Serial.println(F("Erreur OLED SSD1306"));
        for (;;)
            ;
    }

    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(false);
    afficherAccueil();
}

void loop()
{
    if (digitalRead(BUTTON_PIN) == LOW)
    {
        delay(50);
        if (digitalRead(BUTTON_PIN) == LOW)
        {
            lancerCompteARebours();
            lancerFeuArtificeEtVoeux();
            afficherAccueil();
        }
    }
}

void afficherAccueil()
{
    display.clearDisplay();
    dessinerDoubleCadre();
    afficherCentre("REVEILLON 2026", 9, 1);
    afficherCentre("CAP 2027!", 24, 2);
    afficherCentre("Appuie sur le bouton", 48, 1);
    display.display();
}

void lancerCompteARebours()
{
    for (int i = 10; i >= 1; i--)
    {
        display.clearDisplay();
        dessinerDoubleCadre();
        afficherCentre("COMPTE A REBOURS", 8, 1);

        char buf[4];
        snprintf(buf, sizeof(buf), "%d", i);
        afficherCentre(buf, 24, 4);
        display.display();

        int frequence = (i <= 3) ? 1000 : 600;
        tone(BUZZER_PIN, frequence, 150);
        delay(1000);
    }

    tone(BUZZER_PIN, 1500, 600);
}

void dessinerExplosion(int x, int y, int rayon)
{
    for (int r = 2; r <= rayon; r += 4)
    {
        display.clearDisplay();
        for (int angle = 0; angle < 360; angle += 45)
        {
            float rad = angle * 3.14159 / 180.0;
            int x1 = x + cos(rad) * (r - 2);
            int y1 = y + sin(rad) * (r - 2);
            int x2 = x + cos(rad) * r;
            int y2 = y + sin(rad) * r;
            display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
            display.drawPixel(x2 + 1, y2, SSD1306_WHITE);
        }
        display.display();
        delay(35);
    }
}

void lancerFeuArtificeEtVoeux()
{
    int positionsX[] = {32, 96, 64, 40, 88};
    int positionsY[] = {24, 20, 30, 18, 28};
    int notes[] = {523, 659, 784, 1046, 1318};

    for (int i = 0; i < 5; i++)
    {
        tone(BUZZER_PIN, notes[i], 120);
        dessinerExplosion(positionsX[i], positionsY[i], 18);
        delay(80);
    }

    // 1. Bonne Année 2027 dans le cadre
    display.clearDisplay();
    dessinerDoubleCadre();
    afficherCentre("BONNE ANNEE", 12, 1);
    afficherCentre("2027", 29, 3);
    display.display();

    int melodie[] = {523, 659, 784, 1046, 784, 1046};
    int durees[] = {150, 150, 150, 300, 150, 500};
    for (int i = 0; i < 6; i++)
    {
        tone(BUZZER_PIN, melodie[i], durees[i]);
        delay(durees[i] + 50);
    }
    delay(2000);

    // 2. Meilleurs Voeux centrés dans le cadre
    display.clearDisplay();
    dessinerDoubleCadre();
    afficherCentre("* * * * * * * *", 7, 1);
    afficherCentre("MEILLEURS", 20, 2);
    afficherCentre("VOEUX !", 37, 2);
    afficherCentre("* * * * * * * *", 53, 1);
    display.display();

    delay(4000);
}