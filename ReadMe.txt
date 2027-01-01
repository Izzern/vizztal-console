==================================================================
---------------------------- Vizztach ----------------------------
==================================================================

Author: Izzern

Version 2.2.1

Needs Rainmeter 5.0 or later, on 64-bit Windows 10 (version 1903 or
later) or Windows 11. It will not work on older Rainmeter versions.
Get Rainmeter at https://www.rainmeter.net.

What's new: see CHANGELOG.md.

Vizztach (formerly MSIA Dashboard Gauges) is a simple, easily customized
system monitor. The skins go in a folder named Vizztach. They need very
little setup, and everything is adjusted in the Settings window: click
any skin's icon to open it.

=================================================================
------------------------------ Skins ----------------------------
=================================================================

Monitor gauges (Gauge or Honeycomb style, picked in Settings):
  CPU Usage (%)          CPU Temp (C)
  GPU Usage (%)          GPU Temp (C)
  VRAM (GB)              RAM Usage (%)
  Disk Usage (%)         Battery (%)
  Network (up and down; the tooltip shows Wi-Fi name and signal)
  FPS gauge and FPS overlay

Clock     Analog, Compact and Compact + Forecast, with weather.
Visualizer
          Spectrum, Spectrogram, Wave or Peaks, with your choice of
          colors, reflection and background (a picture, a gradient
          or one color).

The gauges fill up and change color with the value. The usual
thresholds (in % or C) are:
  Low      Mid        High       Max
  <60      60 - 80    80 - 95    >95
Battery runs the other way, since a full battery is the good one:
  >40      20 - 40    10 - 20    <10

Disk shows how full a drive is, with its activity and read and
write speeds in the tooltip. List your drives in Settings >
Monitor > System (e.g. CDE), then click the gauge or scroll on
it to step through them. The icon still opens Settings.
Battery shows -- on a PC without a battery.
Both read Windows directly, so they work with any data source.

To find your CPU, GPU, RAM and network adapters, see Hardware
Detection below.

=================================================================
----------------------- Hardware Detection ----------------------
=================================================================

The gauges need to know your CPU, GPU, RAM and network adapters. The
Welcome skin finds them each time it opens or refreshes, and saves
them. It takes about 10 seconds.

  - Installed with "Apply included layout" ticked: Welcome opens by
    itself, so there is nothing to do.
  - Installed for the first time with it unticked: Welcome doesn't
    open, so nothing is detected yet. Open Rainmeter's Manage window,
    open the Vizztach folder, pick Welcome.ini and click Load.
  - Updating: your hardware is already saved, so you can leave it
    unticked and skip this.
  - Added or changed a part, or a device is missing: click Detect
    Hardware at the bottom of Settings > Monitor > System. In 2.2.1
    and earlier this button is called Set Variables.

=================================================================
----------------------------- Settings --------------------------
=================================================================

Click any skin's icon (CPU, GPU, RAM, FPS, Clock, Visualizer, or the
Sound Deck's gear) to open Settings. The rings on the left (or the
honeycombs, when the Gauge style is Honeycomb) pick the
skin, and each skin has a System and a Style page. The strip at the
top shows your colors, fonts and layout as you change them.

  - Hover any button or box for a tooltip.
  - Colors, on each Style page: click a round swatch, then change it on
    the right. Drag or scroll the Red, Green and Blue sliders, click a
    ready-made color, or type R,G,B (each 0-255) and press Enter.
    Default puts that color back. Gauge text and bars can each be Auto,
    which follows the gauge level, or One color.
  - Show on desktop, at the top of each System page, turns the meters on
    and off. The FPS gauge and the FPS overlay take turns. If every
    meter is off, open Settings from the Rainmeter icon by the clock.
  - Drag the bottom right corner to resize the window.
  - Restore defaults, at the top, puts that skin's settings back. It
    asks first.
  - Window, at the bottom left: the size of the window, Light or Dark,
    and its color. Match each skin gives each page its own color.

Your settings are saved in *.user.inc files next to the shipped
*.defaults.inc files, so updating the skins never overwrites them.

Visualizer pictures: put your own PNG or JPG pictures in
@Resources\Visualizer\Backgrounds (Settings > Visualizer > Style >
Folder opens it), then step to it with the arrows. Browse... picks
a picture from anywhere on your PC.

=================================================================
---------------------------- Sound Deck -------------------------
=================================================================

A volume mixer. It uses the free AppVolume plugin by khanhas
(AppVolume.dll, version 1.2.3, 64-bit), which Rainmeter doesn't come
with, so a copy ships in @Resources\Plugins\64bit. If the plugin isn't
installed yet, the Sound Deck says so under the master volume: click
that line to copy it into Rainmeter's Plugins folder, and the Sound
Deck reloads with your apps. To do it by hand instead, exit Rainmeter,
copy @Resources\Plugins\64bit\AppVolume.dll to
%APPDATA%\Rainmeter\Plugins, and start Rainmeter. The official release
is at https://github.com/khanhas/AppVolumePlugin/releases.

The top row is the master volume of the output
device in use (if AppVolume.dll is missing, the skin says so there), and below it is one row for each app that is playing
sound (up to 6). The gear at the top left opens its Settings: size,
how many app rows, apps to hide, Light or Dark, font and colors.

  - Click or drag a slider to set the volume, or scroll the mouse
    wheel over it to fine-tune.
  - Click an icon to mute or unmute. Muted rows turn grey.
  - Click the device icon at the top right to pick the output
    device from a list.
  - The line under each slider is the live sound level.
  - Changes made with your keyboard or in Windows show up at once.

App icons are read from each program the first time it plays sound
and saved in @Resources\Sound Deck\Cache. Apps whose icon can't be
read get a music note icon. To leave apps out, type their names in
Settings > Sound Deck > System > Hidden Apps, like: discord, steam

=================================================================
-------------------------- Data Sources -------------------------
=================================================================

Pick where the gauges get their readings in Settings > Monitor >
System > Data Source. Each gauge looks the same whichever you pick,
and its tooltip names the source. A reading the source can't give
shows "--".

Built-in     Nothing to install. CPU, RAM, disk, battery, network, Wi-Fi, GPU
             load and VRAM. CPU temp needs the free Core Temp
             app running. No GPU temp, clock, power, fan or FPS.
Afterburner  Everything, including FPS. Needs MSI Afterburner,
             RivaTuner Statistics Server (for FPS) and the 64-bit
             MSIAfterburner plugin (links below).
HWiNFO       Everything, including FPS. FPS comes from RivaTuner
             (RTSS) when it is running, otherwise from HWiNFO's
             own PresentMon reading. Settings shows which one.
             Works with free HWiNFO, no plugin needed:
             1. In HWiNFO's Sensors window, click Configure Sensors
                (the gear) and open the HWiNFO Gadget tab.
             2. Below the list, tick "Enable reporting to Gadget".
             3. Click a reading in the list, then tick "Report value
                in Gadget" below the list. Its Sidebar column changes
                to Yes. Do this for each of these (Ctrl-click selects
                several at once): Total CPU Usage, Core Clocks or Core 0 Clock,
                CPU Package Power, CPU (Tctl/Tdie) or CPU Package,
                GPU Temperature, GPU Core Load, GPU Clock, GPU Power,
                GPU Fan [%], GPU Memory Allocated and Framerate.
             4. Click OK. In HWiNFO's main Settings (right-click its
                icon by the clock), tick "Minimize Sensors instead of
                closing" and click OK. HWiNFO only reports readings
                while its Sensors window is open or minimized, so the
                gauges go blank if that window is really closed.
                On the same page, tick "Show Sensors on Startup" and
                "Minimize Sensors on Startup". Without the first one,
                the gauges stay blank after HWiNFO restarts until you
                open its Sensors window. (If you start HWiNFO with
                "Sensors-only" ticked, it opens them anyway.)
                Optional: "Auto Start" opens HWiNFO with Windows, and
                "Minimize Main Window on Startup" keeps it out of the
                way.
             5. Leave HWiNFO running.
             6. Pick HWiNFO in Data Source, even if it is already
                picked. The readings are found automatically.
             If you tick or turn off sensors later, the gauges catch
             up by themselves in about 20 seconds. If one stays empty,
             pick HWiNFO in Data Source again.
             If you disable a sensor in HWiNFO, or HWiNFO stops, its
             last number stays behind. The gauges show "--" when the
             readings under the same HWiNFO heading haven't moved for
             about 10 seconds. This needs Core Clocks, CPU Package
             Power and GPU Power to be ticked.

If you have more than one GPU, pick it in Settings > Monitor >
System > GPU. For the Network gauge, type your connection's top
speed in Mbps on the same page.

=================================================================
------------------------------ Links ----------------------------
=================================================================

MSI Afterburner:
https://www.msi.com/Landing/afterburner/graphics-cards

MSIAfterburner.dll (Rainmeter plugin):
https://forums.guru3d.com/threads/rainmeter-plugin-for-msi-afterburner.319558/
(Alternate links on page 10 of the forum)

HWiNFO:
https://www.hwinfo.com/

=================================================================
----------------------------- Weather ---------------------------
=================================================================

The Clock's weather comes from Open-Meteo (https://open-meteo.com),
a free service that needs no account or key. Weather data by
Open-Meteo.com, licensed CC BY 4.0. Set your location with
Settings > Clock > Search City, which uses Open-Meteo's place
search. Moon phase, moonrise and moonset are worked out on your PC.

Pick the weather pictures in Settings > Clock > Weather Icons:
Classic (Izzern's own icons) or Meteocons by Bas Milius
(https://github.com/basmilius/weather-icons), licensed under the MIT
License. License text: @Resources\Licenses\Meteocons-MIT.txt.

=================================================================
------------------------ Included Plugins -----------------------
=================================================================

AudioAnalyzer (used by the Visualizer) by rxtd, licensed under the
GNU GPL version 3. License text: @Resources\Licenses\
AudioAnalyzer-GPL-3.0.txt. The bundled AudioAnalyzer.dll
(@Resources\Plugins\64bit) is the unchanged 64-bit build of the
AudioAnalyzer-v2.0.4-release (file version 2.0.3.3). Its source code:
https://github.com/d-uzlov/Rainmeter-Plugins-by-rxtd/tree/AudioAnalyzer-v2.0.4-release
Releases: https://github.com/d-uzlov/Rainmeter-Plugins-by-rxtd/releases

AppVolume (used by the Sound Deck) by khanhas, licensed under the
GNU GPL version 3. License text: @Resources\Licenses\
AppVolume-GPL-3.0.txt. The bundled AppVolume.dll is the unchanged
64-bit build from the official 1.2.3 release. Its source code:
https://github.com/khanhas/AppVolumePlugin/tree/1.2.3
Releases: https://github.com/khanhas/AppVolumePlugin/releases

If the Visualizer or Sound Deck can't find its plugin, it shows a line
you can click to copy the bundled DLL into Rainmeter's Plugins folder
(%APPDATA%\Rainmeter\Plugins). A copy that is already there is never
replaced.

=================================================================
------------------------ Included Fonts -------------------------
=================================================================

Rainmeter loads these from @Resources\Fonts, so nothing to install.

Square Sans Serif 7 (Clock) by Sizenko Alexander, Style-7,
http://www.styleseven.com. Freeware; see SquareSansSerif7-readme.txt.

Roboto (Sound Deck) by The Roboto Project Authors, licensed under
the SIL Open Font License 1.1; see Roboto-OFL.txt.

DSEG7 Classic and DSEG14 Classic (Clock) by keshikan,
https://www.keshikan.net, licensed under the SIL Open Font License 1.1;
see DSEG-OFL.txt.
