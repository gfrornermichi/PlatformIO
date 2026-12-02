#include <Wire.h>
#include <Adafruit_MLX90640.h>
#include <TFT_eSPI.h>

Adafruit_MLX90640 mlx;
TFT_eSPI tft = TFT_eSPI();

// Farbpalette für das Wärmebild
uint16_t colorMap[16] = {
    TFT_BLACK, TFT_NAVY, TFT_BLUE, TFT_CYAN, TFT_GREEN, TFT_YELLOW, 
    TFT_ORANGE, TFT_RED, TFT_MAROON, TFT_PINK, TFT_PURPLE, TFT_WHITE,
    TFT_LIGHTGREY, TFT_OLIVE, TFT_BROWN, TFT_DARKGREY
};


// Skalierungsfaktoren für Interpolation
const float SCALE_X = TFT_WIDTH / 32.0;
const float SCALE_Y = TFT_HEIGHT / 24.0;

void displayThermalImage(float *frame);

void setup() {
    Serial.begin(115200);
    Wire.begin(27, 22);

    // MLX90640 initialisieren
    if (!mlx.begin(MLX90640_I2CADDR_DEFAULT, &Wire)) {
        Serial.println("MLX90640 nicht gefunden!");
        while (1);
    }
    mlx.setMode(MLX90640_INTERLEAVED);
    mlx.setRefreshRate(MLX90640_8_HZ);

    // TFT initialisieren
    tft.init();
    tft.setRotation(0);
    tft.fillScreen(TFT_BLACK);
}

void loop() {
    float frame[32 * 24]; // MLX90640 Temperaturwerte
    if (mlx.getFrame(frame)) {
        displayThermalImage(frame);
    } else {
        Serial.println("Fehler beim Lesen des MLX90640.");
    }

    delay(100);
}

// ** Bilineare Interpolation **
void displayThermalImage(float *frame) {
    float minTemp = 999, maxTemp = -999;

    // Min/Max Temperatur berechnen
    for (int i = 0; i < 32 * 24; i++) {
        if (frame[i] < minTemp) minTemp = frame[i];
        if (frame[i] > maxTemp) maxTemp = frame[i];
    }
    float range = maxTemp - minTemp;
    if (range == 0) range = 1;

    // Zeichnen mit Interpolation
    for (int y = 0; y < TFT_HEIGHT; y++) {
        for (int x = 0; x < TFT_WIDTH; x++) {
            // Berechnung der Ursprungskoordinaten (32x24)
            float gx = x / SCALE_X;
            float gy = y / SCALE_Y;
            int x0 = (int)gx;
            int y0 = (int)gy;
            int x1 = min(x0 + 1, 31);
            int y1 = min(y0 + 1, 23);

            // Temperaturwerte der 4 umgebenden Punkte
            float TL = frame[y0 * 32 + x0];  // Top-Left
            float TR = frame[y0 * 32 + x1];  // Top-Right
            float BL = frame[y1 * 32 + x0];  // Bottom-Left
            float BORI = frame[y1 * 32 + x1];  // Bottom-Right

            // Interpolation in X-Richtung
            float top = TL + (TR - TL) * (gx - x0);
            float bottom = BL + (BORI - BL) * (gx - x0);

            // Interpolation in Y-Richtung
            float interpolatedTemp = top + (bottom - top) * (gy - y0);

            // Temperatur auf Farbskala umrechnen
            int colorIndex = (int)((interpolatedTemp - minTemp) / range * 15);
            colorIndex = constrain(colorIndex, 0, 15);

            // Zeichne Punkt auf TFT
            tft.drawPixel(x, y, colorMap[colorIndex]);
        }
    }
}
