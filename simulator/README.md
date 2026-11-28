# Pixel-accurate LVGL browser simulator

This folder is an isolated preview harness for the dashboard UI. It does not alter the ESP32 firmware or the production display driver.

## What it previews

- The real `dashboard/src/UI/ui_manager.cpp` UI code.
- LVGL 8.3.x at the same 480 × 320 logical resolution configured in firmware.
- The three existing tileview pages: dashboard, race information, and telemetry.
- Mouse/touch interaction so the tileview can be changed between pages.

The simulator deliberately does **not** compile `dashboard/src/main.cpp`: that file owns the ESP32 Wi-Fi, LovyanGFX panel, touch controller, and hardware-specific DMA display path. Instead, `main.cpp` below supplies a desktop/browser display backend while linking the exact UI implementation.

## Build from a phone using GitHub Codespaces

No local PC and no GitHub Actions workflow are required. Codespaces is a separate cloud development service and may have account usage limits or charges depending on your GitHub plan and billing settings. Check the Codespaces allowance shown by GitHub before starting a workspace.

1. Open this repository on GitHub and select the `simulator/pixel-accurate` branch.
2. Open **Code → Codespaces → Create codespace on simulator/pixel-accurate**.
3. In the Codespaces terminal, run:

```bash
bash simulator/build-browser.sh
```

4. When the script finishes, open the forwarded preview URL for port 8000. If the port prompt appears, choose **Open in Browser**.
5. Swipe or drag horizontally across the preview to move through the three tiles. Capture one 480 × 320 screenshot per tile.

## Important accuracy notes

This runs the same LVGL UI source, fonts, widget sizes, alignments, colors, and tileview layout. It is pixel-accurate to LVGL's software renderer at 480 × 320, but it is not a capture of the physical ST7796 panel. Panel-specific color inversion, RGB/BGR order, DMA byte order, and LovyanGFX rotation still need a separate hardware comparison.

The upstream browser port used here targets LVGL 8.3.10, which is the nearest maintained browser-port baseline to the project's PlatformIO constraint `^8.3.9`. If any API or rendering difference appears, we should pin the exact resolved PlatformIO LVGL patch version and adjust the harness accordingly.
