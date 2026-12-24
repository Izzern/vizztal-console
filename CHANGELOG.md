# Vizztal Console changelog

All notable changes to this skin suite. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [2.0.3] - 2026-12-24

2.0.1 and 2.0.2 never came out with an installer, so their changes are listed
here too.

### Fixed
- **GPU readings from HWiNFO 8.46 and later** are found. HWiNFO renamed its GPU
  sensors to "dGPU" and "iGPU", which left every GPU gauge at "--" or 0%.
- **Stopped readings** no longer look live. When a group of sensors is disabled
  in HWiNFO, or HWiNFO crashes, its last numbers stay behind. The CPU and GPU
  gauges now show "--" after about 10 seconds, and come back by themselves. They
  also show "--" instead of 0% when HWiNFO doesn't report the reading.
- Turning HWiNFO sensors off or on no longer leaves gauges empty. HWiNFO can
  renumber its readings when that happens, and the gauges now notice and find
  them again within about 20 seconds. They also do this after an update.
- The CPU clock is found when HWiNFO lists it as "Core Clocks".
- With more than one GPU, each one's HWiNFO readings are matched by name.
- CPU usage shows a whole number with HWiNFO.
- **HWiNFO setup steps** now point to the right place, the HWiNFO Gadget tab
  under Configure Sensors, and cover its startup and minimize settings. The
  gauges only get readings while HWiNFO's Sensors window is open or minimized.
- Settings > Monitor > System now says so when HWiNFO is picked but no readings
  were found, instead of leaving the gauges blank without a reason.

## [2.0] - 2026-12-22

Needs Rainmeter 5.0 or later (64-bit).

### Added
- **Disk** and **Battery** gauges, in both Gauge and Honeycomb styles. Disk
  shows how full a drive is, with its activity and read and write speeds in
  the tooltip. List your drives in Settings > Monitor > System (e.g. CDE),
  then click the gauge or scroll on it to step through them. Battery
  shows the charge, switches to a charging icon when plugged in, and its
  tooltip gives the time left. Both work with every data source, and their
  icon colors are on the Monitor Style page.
- **Sound Deck** (was Stream Deck): a volume mixer with the master volume, one
  row for each app that is playing sound, with the app's own icon, and a
  dropdown at the top right to pick the output device. Click or drag a slider
  to set the volume, scroll to fine-tune, click an icon to mute. It follows volume changes made with
  the keyboard or in Windows. Needs the free AppVolume plugin (AppVolume.dll,
  64-bit). A copy comes with the suite: if it isn't installed, click the
  line the Sound Deck shows to install it.
- **AudioAnalyzer comes with the suite** too, for the Visualizer: if it isn't
  installed, click the line at the top left of the Visualizer to install it.
- **Sound Deck settings** (Settings > Sound Deck, or the gear at the top left of
  the skin): size, how many app rows, apps to hide, Light or Dark, font, and
  colors for the sliders, level glow and text, plus background opacity.
- **Data Source picker** (Settings > Monitor > System): Built-in (nothing to
  install), MSI Afterburner, or HWiNFO (free, no plugin). Every gauge works with
  all three, and its tooltip names the one in use.
- **Visualizer** with four styles (Spectrum, Spectrogram, Wave, Peaks), bands,
  frequency range, gain and colors. **Fill** colors it (Solid, Gradient,
  Picture or the Classic rainbow, and the Spectrogram follows the gradient too),
  and **Background** sets what sits behind it (None, Solid Color or Picture).
  The reflection under Spectrum and Peaks can be turned off.
- **Background picture picker** for the Visualizer: a preview with arrows to step
  through `@Resources\Visualizer\Backgrounds` (add your own PNG or JPG pictures
  there), and Browse... to pick a picture from anywhere. Long names are
  shortened in the middle; hover for the full path.
- **Color chips** on every Style page: click a chip for preset colors, or type
  R,G,B. Text colors can be set to **Auto** to follow the gauge level.
- **Restore Default Settings** on the Monitor, FPS, Clock and Visualizer pages.
- Tooltips on every dropdown and setting in the Settings window. Options that
  don't apply to your choices are dimmed, and their tooltip says why.
- The Clock's **Compact** layout (time and date) can be picked again, next to
  **Compact + Forecast**. The Layout tiles are live, small copies of each clock
  in your colors.
- Clock > Style: **Text** (clock font, and the time, seconds and date colors
  and glows; each font has its own hand-tuned Compact
  layout, starting from the original Square Sans Serif 7 one, and
  the date uses the same font) and **Hands** (hour, minute and second hand colors, and the
  outline).
- The Visualizer's Picture fill has its own picture. When the background and
  the fill both use a picture, a Background | Fill switch picks which one the
  picker changes.
- **DSEG** clock font for both Compact layouts, an LCD look with plain zeros in the
  time. Pick it in Settings > Clock > Style > Time Font. It ships with the skins.
- Square Sans Serif 7 (the Clock) and Roboto (Sound Deck) ship in
  `@Resources\Fonts`, so you don't have to install them.
- Changelog.
- **Weather Icons** choice (Settings > Clock > System): Classic or Meteocons.

### Changed
- The suite is now called **Vizztal Console** (it was MSIA Dashboard Gauges),
  and its skin folder is `Vizztal`. The Settings, Restore Defaults and Welcome title pictures show
  the new name.
- Skin files no longer end in "MSIA", since they work with every data source:
  `cpu usage MSIA.ini` is now `cpu usage.ini`, and so on for CPU Temp, GPU Usage,
  GPU Temp, VRAM Process and the FPS gauge and overlay.
- Skins find each other whatever the skin folder is called, so renaming it no
  longer breaks the icons that open Settings.
- **Settings has two pages per skin, System and Style.** The Position page is
  gone: its settings (text offsets, and the FPS overlay's size) are
  now at the bottom of the Style page. Every page uses the same grid, with rows
  40 px apart, so labels and boxes line up from page to page.
- **Clock position:** Offset X/Y on Clock Style moves the Compact clocks' time
  and date.
- **FPS overlay:** the number centers itself in the box and the gear stays at
  the right edge, so Overlay Offset X/Y are gone; Width/Height remain.
- Rainmeter 5.0 TextEdit boxes replace the old InputText plugin.
- Clock weather now comes from Open-Meteo: free, official, no key. The weather
  code and city search are new; the Compact Forecast clock and its drop-down
  look the same, with a dashed sun and moon path. The moon phase, moonrise and
  moonset are worked out on your PC.
- The Settings window has one consistent look: same input boxes, dropdowns,
  banded rows and wording on every page, with readable light and dark modes.
- The Gauges tab is now called **Monitor**, and Settings has a Visualizer tab.
- Data Source and every other choice with options is a dropdown. Open
  dropdowns close when you click away.
- Readings a data source can't give show `--` instead of a misleading 0.
- Tooltips of the items under an open dropdown list or color pop-up stay
  hidden until it closes.
- Monitor and FPS fonts are picked from a list (Segoe UI, Roboto, Arial)
  instead of typed.
- Visualizer Style: Bar Color is now **Main Color**, and Line Color is
  **Peak Line**. Your old background style is turned into the matching Fill and
  Background the first time the Visualizer loads.
- Your own settings are kept in `*.user.inc` files, so updating the skins never
  overwrites them.

### Removed
- The TR LCD clock font, which was never included. A Clock set to it switches to
  **DSEG**, the LCD-style font that ships with the skins.
- The weather.com key and addresses.
- The Stream Deck skin, which only worked for one game and needed a plugin
  that wasn't included. The Sound Deck replaces it.
- The Chronometer layout with picture hands. The drawn-hands version, now
  called **Analog**, takes its place, and a Clock set to either Chronometer
  switches to it.
- The WiFi Connectivity skin. The Network gauge's tooltip shows the Wi-Fi name
  and signal.
- The Set Variables button on the Visualizer page (it only applies to the
  Monitor gauges).

### Fixed
- The forecast showed the same day's picture for all three days.
- Visualizer level maths, and Lua scripts that failed under Rainmeter 5's
  LuaJIT.
- Peaks and Spectrogram not showing; the Visualizer window jumping in size.
- FPS Frametime no longer logs a division by zero when there is no game running.
- Settings tabs are redrawn as one smooth, beveled outline: no more broken
  corners on the Style and Sound Deck tabs, and the Sound Deck tab now shares
  its edge with Visualizer. Every tab label now uses the same font (Arimo Bold).
- Settings pages line up the same way: each section's help text starts right
  after its title, and the Sound Deck Scale row matches the other pages.
