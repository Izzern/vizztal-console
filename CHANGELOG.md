# Vizztach changelog

All notable changes to this skin suite. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

### Changed
- The **Set Variables** button in Settings > Monitor > System is now called
  **Detect Hardware**.
- The ReadMe explains how your hardware is found, and what to do if you install
  without the included layout.

## [2.2.1] - 2026-12-31

### Fixed
- **No more flash when you pick a color or Auto.** The gauges used to turn white with black
  text for a moment, and GPU Usage dropped to 0%. Now they change color in place and
  keep their readings.
- **VRAM follows your color changes** right away, like the other gauges.

## [2.2.0] - 2026-12-31

The first release as **Vizztach**. The suite was called MSIA Dashboard Gauges, and
the changes below are since that version. Needs Rainmeter 5.0 or later (64-bit).

### Added
- **Disk** and **Battery** gauges, in both Gauge and Honeycomb styles. List your
  drives in Settings > Monitor > System (e.g. CDE), then click the gauge or scroll
  on it to step through them. Battery's tooltip gives the time left.
- **VRAM** is its own skin, so it can show beside GPU Usage.
- **Data Source picker** (Settings > Monitor > System): Built-in (nothing to
  install), MSI Afterburner, or HWiNFO (free, no plugin). A reading the source
  can't give shows `--` instead of a misleading 0.
- **Sound Deck**: a volume mixer with the master volume, a row for each app that
  is playing sound, and a dropdown to pick the output device. Click or drag a
  slider, scroll to fine-tune, click an icon to mute.
- **Visualizer** styles: Spectrum, Spectrogram, Wave and Peaks, with bands,
  frequency range, gain, colors and a reflection you can turn off. **Fill** colors
  it and **Background** sets what sits behind it.
- **Background picture picker** for the Visualizer. Step through the pictures in
  `@Resources\Visualizer\Backgrounds` (add your own there), or Browse... to pick one
  from anywhere.
- **AudioAnalyzer and AppVolume come with the suite.** If one isn't installed, click
  the line the Visualizer or Sound Deck shows to install it.
- **New Settings window**: a ring for each skin, a live preview of your colors,
  fonts and layout, color sliders with 12 ready-made colors, and **Show on desktop**
  switches for every meter. It turns to honeycombs with the Honeycomb style, has
  Light and Dark modes, can use your own color, and resizes from its bottom right
  corner.
- **Auto or One color**: the text and the bar can each follow the gauge level or
  stay one color, with separate choices for Monitor and FPS.
- **Restore defaults** for each skin, and **Default** for a single color.
- **New Welcome window**, with a card for each skin that opens its settings.
- **DSEG** clock font, with an LCD look, and a choice of Classic or Meteocons
  weather icons.
- The fonts the skins need ship in `@Resources\Fonts`.

### Changed
- The skin folder is now `Vizztach`. It installs beside MSIA Dashboard Gauges, and
  settings from that version don't carry over.
- Clock weather comes from Open-Meteo: free, with no account or key. The city
  search is new, and the moon phase, moonrise and moonset are worked out on your PC.
- Clock layouts are Analog (drawn hands you can color), Compact and
  Compact + Forecast.
- Skin files no longer end in "MSIA", since they work with every data source.
- Skins find each other whatever the skin folder is called.
- Rainmeter 5.0 TextEdit boxes replace the old InputText plugin.
- Your own settings are kept in `*.user.inc` files, so updating the skins never
  overwrites them.

### Removed
- The Stream Deck skin, which only worked for one game and needed a plugin that
  wasn't included. The Sound Deck replaces it.
- The WiFi Connectivity skin. The Network gauge's tooltip shows the Wi-Fi name and
  signal.
- The Chronometer layout with picture hands, replaced by Analog.
- The TR LCD clock font, which was never included. DSEG takes its place.
- The weather.com key and addresses.

### Fixed
- The forecast showed the same day's picture for all three days.
- Peaks and Spectrogram not showing, and the Visualizer window jumping in size.
- Lua scripts that failed under Rainmeter 5's LuaJIT.
- FPS Frametime no longer logs a division by zero when no game is running.
