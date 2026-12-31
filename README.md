# 🎆 Projet Arduino - Réveillon 2027 (Compte à rebours & Feux d'artifice)

Projet Arduino festif réalisé sur une carte **Arduino UNO R3** : compte à rebours interactif de 10 à 1 avec bips sonores, animation de feux d'artifice et affichage des vœux de **Bonne Année 2027** sur un écran OLED SSD1306.

---

## 📸 Aperçu et Démonstration

| Simulation Wokwi |
| :---: |
| ![Capture du projet Wokwi](wokwi-capture.png) |

🔗 **Tester la simulation en ligne sur Wokwi :** [Ouvrir la simulation Arduino Réveillon 2027](https://wokwi.com/projects/484932838817238017)

---

## 🧰 Matériel utilisé

- **1x** Carte Arduino UNO R3 (avec câble USB)
- **1x** Breadboard (plaque d'essai)
- **1x** Écran OLED SSD1306 (128x64, I2C, adresse `0x3C`)
- **1x** Buzzer passif (broche 12)
- **1x** Bouton-poussoir (broche 13, pull-up interne)
- **Câbles** de connexion DuPont (mâle-mâle)

---

## 🔌 Câblage et Montage

1. **Alimentation de la breadboard** : relier **5V** de l'Arduino au rail **`+`** et **GND** au rail **`-`**.
2. **Écran OLED SSD1306 (I2C)** :
   - **VCC** ➔ **5V**
   - **GND** ➔ **GND**
   - **SDA** ➔ **A4**
   - **SCL** ➔ **A5**
3. **Buzzer** : relier la patte positive à la **broche numérique 12** (`Pin 12`) et l'autre patte à **GND**.
4. **Bouton-poussoir** : relier une borne à la **broche numérique 13** (`Pin 13`) et l'autre à **GND** *(résistance `INPUT_PULLUP` interne activée dans le code)*.

### Récapitulatif du circuit :
- **5V / GND** ➔ Rails `+` / `-` breadboard
- **OLED (0x3C)** ➔ VCC (`5V`), GND (`GND`), SDA (`A4`), SCL (`A5`)
- **Pin 12** ➔ Buzzer ➔ GND
- **Pin 13** ➔ Bouton-poussoir (`INPUT_PULLUP`) ➔ GND

---

## 💻 Code Source

Le code source du projet est disponible dans le fichier [`reveillon_2027.ino`](reveillon_2027.ino).

### Bibliothèques requises
- `Wire` (intégrée à Arduino IDE)
- `Adafruit_GFX`
- `Adafruit_SSD1306`

---

## 🚀 Comment tester le projet ?

1. Connecter la carte Arduino UNO à l'ordinateur via le câble USB (ou utiliser le lien Wokwi ci-dessus).
2. Ouvrir le logiciel **Arduino IDE** et installer les bibliothèques `Adafruit GFX` et `Adafruit SSD1306`.
3. Sélectionner la carte **Arduino Uno** et le port COM approprié.
4. Téléverser le fichier `reveillon_2027.ino` sur la carte.
5. Appuyer sur le bouton-poussoir pour lancer le compte à rebours, les feux d'artifice et les vœux **2027** !