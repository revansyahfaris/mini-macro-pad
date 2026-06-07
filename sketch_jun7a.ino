#include <SPI.h>
#include <TFT_eSPI.h>
#include <AnimatedGIF.h>
#include "gambar_gif.h" 

TFT_eSPI tft = TFT_eSPI();

// --- INI KUNCI UTAMANYA: Membuat objek layar virtual ---
TFT_eSprite spr = TFT_eSprite(&tft); 

AnimatedGIF gif;

void GIFDraw(GIFDRAW *pDraw) {
  uint8_t *s;
  uint16_t usTemp[320]; 
  int x, y, iWidth;

  iWidth = pDraw->iWidth;
  if (iWidth > 320) iWidth = 320; 

  s = pDraw->pPixels;
  uint16_t *usPalette = pDraw->pPalette;
  
  // --- MESIN COLOR GRADING (WHITE BALANCE) ---
  // Kita buat palet modifikasi di dalam memori
  uint16_t customPalette[256];
  for (int i = 0; i < 256; i++) {
    uint16_t c = usPalette[i];
    
    // 1. Ekstrak RGB menggunakan manipulasi Bitwise (RGB565)
    int r = (c >> 11) & 0x1F; // Red (Max 31)
    int g = (c >> 5) & 0x3F;  // Green (Max 63)
    int b = c & 0x1F;         // Blue (Max 31)

    // 2. PROSES KALIBRASI (Atur angka di bawah ini sesuai selera estetika)
    
    // Angkat Merah (Boost)
    r = r + 4; 
    if (r > 31) r = 31; // Kunci di 31 agar warna tidak bocor (clipping)

    // Angkat Hijau (Boost)
    g = g + 6;
    if (g > 63) g = 63; // Kunci di 63

    // Tekan Biru (Kurangi intensitasnya 30%)
    b = b * 0.70; 

    // 3. Rakit kembali menjadi format 16-bit dan simpan ke palet baru
    customPalette[i] = (r << 11) | (g << 5) | b;
  }
  // ------------------------------------------
  
  int xCenter = (320 - pDraw->iWidth) / 2;
  int yCenter = (240 - pDraw->iHeight) / 2;
  y = pDraw->iY + pDraw->y; 

  // Terjemahkan warna menggunakan PALET HASIL GRADING
  for (x = 0; x < iWidth; x++) {
    usTemp[x] = customPalette[*s++]; // Perhatikan kita pakai customPalette di sini
  }

  // Tembak ke layar virtual (Double Buffering)
  spr.pushImage(pDraw->iX + xCenter, y + yCenter, iWidth, 1, usTemp);
}


void setup() {
  tft.init();
  delay(200); 
  tft.setRotation(3); 
  tft.fillScreen(TFT_BLACK);

  // --- ALOKASI MEMORI RAM UNTUK LAYAR VIRTUAL ---
  // Kita sisihkan ~153 KB RAM dari RP2040 khusus untuk menampung gambar full screen
  spr.createSprite(320, 240); 
  spr.setSwapBytes(true); // Penawar warna mabuk sekarang dipindah ke virtual

  gif.begin(LITTLE_ENDIAN_PIXELS);
}

void loop() {
  if (gif.open((uint8_t *)animasi_gif, sizeof(animasi_gif), GIFDraw)) {
    
    // --- KONTROL KECEPATAN (Ubah angka ini!) ---
    // 166 = Normal (6 FPS)
    // 111 = 1.5x Lebih Cepat (9 FPS)
    // 83  = 2.0x Lebih Cepat (12 FPS)
    // 55  = 3.0x Lebih Cepat (18 FPS)
    int targetFrameTime = 83; // Kita set ke 2x lebih cepat dulu!
    
    while (true) {
      unsigned long startFrame = millis(); 
      
      int result = gif.playFrame(false, NULL); 
      if (result == 0) break; 
      
      spr.pushSprite(0, 0); 
      
      unsigned long timeTaken = millis() - startFrame;
      
      // Metronom sekarang menyesuaikan dengan target kecepatanmu
      if (timeTaken < targetFrameTime) {
        delay(targetFrameTime - timeTaken); 
      }
    }
    
    gif.close();
  }
}