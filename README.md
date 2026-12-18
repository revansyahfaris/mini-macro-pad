# Mini Macro Pad – Animated Display

Display module for a DIY mini macro pad: an **RP2040** board plays a full-screen animated GIF on a **320×240 SPI TFT** screen.

## Features

- **Smooth playback with double buffering:** each frame is drawn to a 320×240 sprite in RAM (about 153 KB) and pushed to the screen at once, so there is no flicker
- **Custom color grading:** the GIF palette is adjusted on the fly in RGB565 (red and green boosted, blue reduced) to correct the panel's color cast
- **Adjustable frame rate:** a frame-time "metronome" keeps playback at a target speed (6–18 FPS)
- **Centered output:** GIFs smaller than the screen are drawn in the middle

## Hardware

- RP2040 board
- 320×240 SPI TFT display supported by TFT_eSPI

## Libraries

- [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI): display driver and sprites
- [AnimatedGIF](https://github.com/bitbank2/AnimatedGIF): GIF decoding

## Files

- `sketch_jun7a.ino`: main sketch (display setup, color grading, playback loop)
- `gambar_gif.h`: the GIF embedded as a byte array in flash (`PROGMEM`)

## Usage

1. Install TFT_eSPI and AnimatedGIF from the Arduino Library Manager.
2. Set your display pins in TFT_eSPI's `User_Setup.h`.
3. Convert your own GIF to a C array and replace `gambar_gif.h`.
4. Change `targetFrameTime` in `loop()` to set the speed (83 ms ≈ 12 FPS).
